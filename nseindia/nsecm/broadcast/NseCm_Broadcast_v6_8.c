// nseindia/nsecm/broadcast/NseCm_Broadcast_v6_8.c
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

/* ---- Broadcast Journal Vct Message: 258 bytes -------------------------------- */

/* Carries a general message broadcast to the trading terminals */
typedef struct {
  uint8_t branch_number[2];             /* bytes 0 to 1 */
  uint8_t broker_number[5];             /* bytes 2 to 6 */
  uint8_t action_code[3];               /* bytes 7 to 9 */
  uint8_t reserved_4[4];                /* bytes 10 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} BroadcastJournalVctMessage;

/* any Broadcast Journal Vct Message at all: every byte one the checker chooses */
static void any_broadcast_journal_vct_message(BroadcastJournalVctMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->branch_number[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->broker_number[i] = arbitrary(); }
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Broadcast Journal Vct Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_broadcast_journal_vct_message(const BroadcastJournalVctMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->branch_number[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_number[i]; }
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->action_code[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Broadcast Journal Vct Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_broadcast_journal_vct_message(BroadcastJournalVctMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->branch_number[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->broker_number[i] = wire[at++]; }
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Broadcast Journal Vct Message lies on the wire at its own offset */
static void lies_broadcast_journal_vct_message(const BroadcastJournalVctMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->branch_number[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 2 + i] == record->broker_number[i]); }
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 7 + i] == record->action_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Broadcast Journal Vct Message is what was written, byte for byte */
static void equal_broadcast_journal_vct_message(const BroadcastJournalVctMessage *read, const BroadcastJournalVctMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->branch_number[i] == written->branch_number[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->broker_number[i] == written->broker_number[i]); }
  for (size_t i = 0; i < 3; i++) { assert(read->action_code[i] == written->action_code[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Broadcast Journal Vct Message: written and read back, then read and written back */
static void check_broadcast_journal_vct_message(void) {
  BroadcastJournalVctMessage sent;
  BroadcastJournalVctMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_broadcast_journal_vct_message(&sent);
  assert(encode_broadcast_journal_vct_message(&sent, wire, 0) == 258);
  lies_broadcast_journal_vct_message(&sent, wire, 0);
  assert(decode_broadcast_journal_vct_message(&got, wire, 0) == 258);
  equal_broadcast_journal_vct_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_broadcast_journal_vct_message(&got, wire, 0) == 258);
  assert(encode_broadcast_journal_vct_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Sec Info: 12 bytes ------------------------------------------------------ */

/* SEC_INFO */
typedef struct {
  uint8_t symbol[10];  /* bytes 0 to 9 */
  uint8_t series[2];   /* bytes 10 to 11 */
} SecInfo;

/* any Sec Info at all: every byte one the checker chooses */
static void any_sec_info(SecInfo *record) {
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->series[i] = arbitrary(); }
}

/* Sec Info to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_sec_info(const SecInfo *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->symbol[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->series[i]; }

  return at;
}

/* Sec Info off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_sec_info(SecInfo *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { record->symbol[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->series[i] = wire[at++]; }

  return at;
}

/* every field of Sec Info lies on the wire at its own offset */
static void lies_sec_info(const SecInfo *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 0 + i] == record->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->series[i]); }
}

/* what was read of Sec Info is what was written, byte for byte */
static void equal_sec_info(const SecInfo *read, const SecInfo *written) {
  for (size_t i = 0; i < 10; i++) { assert(read->symbol[i] == written->symbol[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->series[i] == written->series[i]); }
}

/* Sec Info: written and read back, then read and written back */
static void check_sec_info(void) {
  SecInfo sent;
  SecInfo got;
  uint8_t wire[12];
  uint8_t again[12];

  any_sec_info(&sent);
  assert(encode_sec_info(&sent, wire, 0) == 12);
  lies_sec_info(&sent, wire, 0);
  assert(decode_sec_info(&got, wire, 0) == 12);
  equal_sec_info(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_sec_info(&got, wire, 0) == 12);
  assert(encode_sec_info(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Participant Master Change Message: 44 bytes ----------------------------- */

/* Sent whenever there is any participant change */
typedef struct {
  uint8_t participant_id[12];               /* bytes 0 to 11 */
  uint8_t participant_name[25];             /* bytes 12 to 36 */
  uint8_t participant_status;               /* byte 37 */
  uint8_t participant_update_date_time[4];  /* bytes 38 to 41 */
  uint8_t delete_flag;                      /* byte 42 */
  uint8_t reserved_1;                       /* byte 43 */
} ParticipantMasterChangeMessage;

/* any Participant Master Change Message at all: every byte one the checker chooses */
static void any_participant_master_change_message(ParticipantMasterChangeMessage *record) {
  for (size_t i = 0; i < 12; i++) { record->participant_id[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->participant_name[i] = arbitrary(); }
  record->participant_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->participant_update_date_time[i] = arbitrary(); }
  record->delete_flag = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Participant Master Change Message to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_participant_master_change_message(const ParticipantMasterChangeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->participant_id[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->participant_name[i]; }
  wire[at++] = record->participant_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->participant_update_date_time[i]; }
  wire[at++] = record->delete_flag;
  wire[at++] = record->reserved_1;

  return at;
}

/* Participant Master Change Message off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_participant_master_change_message(ParticipantMasterChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { record->participant_id[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->participant_name[i] = wire[at++]; }
  record->participant_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->participant_update_date_time[i] = wire[at++]; }
  record->delete_flag = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Participant Master Change Message lies on the wire at its own offset */
static void lies_participant_master_change_message(const ParticipantMasterChangeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 0 + i] == record->participant_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 12 + i] == record->participant_name[i]); }
  assert(wire[at + 37] == record->participant_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->participant_update_date_time[i]); }
  assert(wire[at + 42] == record->delete_flag);
  assert(wire[at + 43] == record->reserved_1);
}

/* what was read of Participant Master Change Message is what was written, byte for byte */
static void equal_participant_master_change_message(const ParticipantMasterChangeMessage *read, const ParticipantMasterChangeMessage *written) {
  for (size_t i = 0; i < 12; i++) { assert(read->participant_id[i] == written->participant_id[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->participant_name[i] == written->participant_name[i]); }
  assert(read->participant_status == written->participant_status);
  for (size_t i = 0; i < 4; i++) { assert(read->participant_update_date_time[i] == written->participant_update_date_time[i]); }
  assert(read->delete_flag == written->delete_flag);
  assert(read->reserved_1 == written->reserved_1);
}

/* Participant Master Change Message: written and read back, then read and written back */
static void check_participant_master_change_message(void) {
  ParticipantMasterChangeMessage sent;
  ParticipantMasterChangeMessage got;
  uint8_t wire[44];
  uint8_t again[44];

  any_participant_master_change_message(&sent);
  assert(encode_participant_master_change_message(&sent, wire, 0) == 44);
  lies_participant_master_change_message(&sent, wire, 0);
  assert(decode_participant_master_change_message(&got, wire, 0) == 44);
  equal_participant_master_change_message(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_participant_master_change_message(&got, wire, 0) == 44);
  assert(encode_participant_master_change_message(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- Turnover Exceeded Message: 37 bytes ------------------------------------- */

/* Sent when a broker turnover is about to exceed or has already exceeded the limit, deactivating the broker */
typedef struct {
  uint8_t broker_code[5];          /* bytes 0 to 4 */
  uint8_t counter_broker_code[5];  /* bytes 5 to 9 */
  uint8_t warning_type[2];         /* bytes 10 to 11 */
  SecInfo sec_info;                /* bytes 12 to 23 */
  uint8_t trade_number[4];         /* bytes 24 to 27 */
  uint8_t trade_price[4];          /* bytes 28 to 31 */
  uint8_t trade_volume[4];         /* bytes 32 to 35 */
  uint8_t final;                   /* byte 36 */
} TurnoverExceededMessage;

/* any Turnover Exceeded Message at all: every byte one the checker chooses */
static void any_turnover_exceeded_message(TurnoverExceededMessage *record) {
  for (size_t i = 0; i < 5; i++) { record->broker_code[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->counter_broker_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->warning_type[i] = arbitrary(); }
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
  record->final = arbitrary();
}

/* Turnover Exceeded Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_turnover_exceeded_message(const TurnoverExceededMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_code[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->counter_broker_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->warning_type[i]; }
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }
  wire[at++] = record->final;

  return at;
}

/* Turnover Exceeded Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_turnover_exceeded_message(TurnoverExceededMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { record->broker_code[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->counter_broker_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->warning_type[i] = wire[at++]; }
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }
  record->final = wire[at++];

  return at;
}

/* every field of Turnover Exceeded Message lies on the wire at its own offset */
static void lies_turnover_exceeded_message(const TurnoverExceededMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 0 + i] == record->broker_code[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 5 + i] == record->counter_broker_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->warning_type[i]); }
  lies_sec_info(&record->sec_info, wire, at + 12);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->trade_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->trade_volume[i]); }
  assert(wire[at + 36] == record->final);
}

/* what was read of Turnover Exceeded Message is what was written, byte for byte */
static void equal_turnover_exceeded_message(const TurnoverExceededMessage *read, const TurnoverExceededMessage *written) {
  for (size_t i = 0; i < 5; i++) { assert(read->broker_code[i] == written->broker_code[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->counter_broker_code[i] == written->counter_broker_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->warning_type[i] == written->warning_type[i]); }
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  assert(read->final == written->final);
}

/* Turnover Exceeded Message: written and read back, then read and written back */
static void check_turnover_exceeded_message(void) {
  TurnoverExceededMessage sent;
  TurnoverExceededMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_turnover_exceeded_message(&sent);
  assert(encode_turnover_exceeded_message(&sent, wire, 0) == 37);
  lies_turnover_exceeded_message(&sent, wire, 0);
  assert(decode_turnover_exceeded_message(&got, wire, 0) == 37);
  equal_turnover_exceeded_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_turnover_exceeded_message(&got, wire, 0) == 37);
  assert(encode_turnover_exceeded_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Broker Reactivated Message: 37 bytes ------------------------------------ */

/* Sent when a broker is reactivated after being deactivated */
typedef struct {
  uint8_t broker_code[5];          /* bytes 0 to 4 */
  uint8_t counter_broker_code[5];  /* bytes 5 to 9 */
  uint8_t warning_type[2];         /* bytes 10 to 11 */
  SecInfo sec_info;                /* bytes 12 to 23 */
  uint8_t trade_number[4];         /* bytes 24 to 27 */
  uint8_t trade_price[4];          /* bytes 28 to 31 */
  uint8_t trade_volume[4];         /* bytes 32 to 35 */
  uint8_t final;                   /* byte 36 */
} BrokerReactivatedMessage;

/* any Broker Reactivated Message at all: every byte one the checker chooses */
static void any_broker_reactivated_message(BrokerReactivatedMessage *record) {
  for (size_t i = 0; i < 5; i++) { record->broker_code[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->counter_broker_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->warning_type[i] = arbitrary(); }
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = arbitrary(); }
  record->final = arbitrary();
}

/* Broker Reactivated Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_broker_reactivated_message(const BrokerReactivatedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->broker_code[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->counter_broker_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->warning_type[i]; }
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_number[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_volume[i]; }
  wire[at++] = record->final;

  return at;
}

/* Broker Reactivated Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_broker_reactivated_message(BrokerReactivatedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { record->broker_code[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->counter_broker_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->warning_type[i] = wire[at++]; }
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 4; i++) { record->trade_number[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->trade_volume[i] = wire[at++]; }
  record->final = wire[at++];

  return at;
}

/* every field of Broker Reactivated Message lies on the wire at its own offset */
static void lies_broker_reactivated_message(const BrokerReactivatedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 0 + i] == record->broker_code[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 5 + i] == record->counter_broker_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->warning_type[i]); }
  lies_sec_info(&record->sec_info, wire, at + 12);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->trade_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->trade_volume[i]); }
  assert(wire[at + 36] == record->final);
}

/* what was read of Broker Reactivated Message is what was written, byte for byte */
static void equal_broker_reactivated_message(const BrokerReactivatedMessage *read, const BrokerReactivatedMessage *written) {
  for (size_t i = 0; i < 5; i++) { assert(read->broker_code[i] == written->broker_code[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->counter_broker_code[i] == written->counter_broker_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->warning_type[i] == written->warning_type[i]); }
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_number[i] == written->trade_number[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_price[i] == written->trade_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->trade_volume[i] == written->trade_volume[i]); }
  assert(read->final == written->final);
}

/* Broker Reactivated Message: written and read back, then read and written back */
static void check_broker_reactivated_message(void) {
  BrokerReactivatedMessage sent;
  BrokerReactivatedMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_broker_reactivated_message(&sent);
  assert(encode_broker_reactivated_message(&sent, wire, 0) == 37);
  lies_broker_reactivated_message(&sent, wire, 0);
  assert(decode_broker_reactivated_message(&got, wire, 0) == 37);
  equal_broker_reactivated_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_broker_reactivated_message(&got, wire, 0) == 37);
  assert(encode_broker_reactivated_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- St Auction Inq Info: 36 bytes ------------------------------------------- */

/* ST_AUCTION_INQ_INFO */
typedef struct {
  uint8_t token[4];              /* bytes 0 to 3 */
  uint8_t auction_number[2];     /* bytes 4 to 5 */
  uint8_t auction_status[2];     /* bytes 6 to 7 */
  uint8_t initiator_type[2];     /* bytes 8 to 9 */
  uint8_t total_buy_qty[4];      /* bytes 10 to 13 */
  uint8_t best_buy_price[4];     /* bytes 14 to 17 */
  uint8_t total_sell_qty[4];     /* bytes 18 to 21 */
  uint8_t best_sell_price[4];    /* bytes 22 to 25 */
  uint8_t auction_price[4];      /* bytes 26 to 29 */
  uint8_t auction_qty[4];        /* bytes 30 to 33 */
  uint8_t settlement_period[2];  /* bytes 34 to 35 */
} StAuctionInqInfo;

/* any St Auction Inq Info at all: every byte one the checker chooses */
static void any_st_auction_inq_info(StAuctionInqInfo *record) {
  for (size_t i = 0; i < 4; i++) { record->token[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction_number[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction_status[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->initiator_type[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_buy_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_buy_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->total_sell_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->best_sell_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->auction_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->settlement_period[i] = arbitrary(); }
}

/* St Auction Inq Info to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_st_auction_inq_info(const StAuctionInqInfo *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->token[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction_number[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction_status[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->initiator_type[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_buy_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_buy_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->total_sell_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->best_sell_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->auction_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->settlement_period[i]; }

  return at;
}

/* St Auction Inq Info off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_st_auction_inq_info(StAuctionInqInfo *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->token[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction_number[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction_status[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->initiator_type[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_buy_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_buy_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->total_sell_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->best_sell_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->auction_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->settlement_period[i] = wire[at++]; }

  return at;
}

/* every field of St Auction Inq Info lies on the wire at its own offset */
static void lies_st_auction_inq_info(const StAuctionInqInfo *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->token[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->auction_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction_status[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->initiator_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->total_buy_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->best_buy_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->total_sell_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->best_sell_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->auction_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->auction_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->settlement_period[i]); }
}

/* what was read of St Auction Inq Info is what was written, byte for byte */
static void equal_st_auction_inq_info(const StAuctionInqInfo *read, const StAuctionInqInfo *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->token[i] == written->token[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction_number[i] == written->auction_number[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction_status[i] == written->auction_status[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->initiator_type[i] == written->initiator_type[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_buy_qty[i] == written->total_buy_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_buy_price[i] == written->best_buy_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->total_sell_qty[i] == written->total_sell_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->best_sell_price[i] == written->best_sell_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_price[i] == written->auction_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->auction_qty[i] == written->auction_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->settlement_period[i] == written->settlement_period[i]); }
}

/* St Auction Inq Info: written and read back, then read and written back */
static void check_st_auction_inq_info(void) {
  StAuctionInqInfo sent;
  StAuctionInqInfo got;
  uint8_t wire[36];
  uint8_t again[36];

  any_st_auction_inq_info(&sent);
  assert(encode_st_auction_inq_info(&sent, wire, 0) == 36);
  lies_st_auction_inq_info(&sent, wire, 0);
  assert(decode_st_auction_inq_info(&got, wire, 0) == 36);
  equal_st_auction_inq_info(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_st_auction_inq_info(&got, wire, 0) == 36);
  assert(encode_st_auction_inq_info(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Auction Inquiry Message: 36 bytes --------------------------------------- */

/* Sent whenever there is any auction related activity, including a change in the auction market by order */
typedef struct {
  StAuctionInqInfo st_auction_inq_info;  /* bytes 0 to 35 */
} AuctionInquiryMessage;

/* any Auction Inquiry Message at all: every byte one the checker chooses */
static void any_auction_inquiry_message(AuctionInquiryMessage *record) {
  any_st_auction_inq_info(&record->st_auction_inq_info);
}

/* Auction Inquiry Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_auction_inquiry_message(const AuctionInquiryMessage *record, uint8_t *wire, size_t at) {
  at = encode_st_auction_inq_info(&record->st_auction_inq_info, wire, at);

  return at;
}

/* Auction Inquiry Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_auction_inquiry_message(AuctionInquiryMessage *record, const uint8_t *wire, size_t at) {
  at = decode_st_auction_inq_info(&record->st_auction_inq_info, wire, at);

  return at;
}

/* every field of Auction Inquiry Message lies on the wire at its own offset */
static void lies_auction_inquiry_message(const AuctionInquiryMessage *record, const uint8_t *wire, size_t at) {
  lies_st_auction_inq_info(&record->st_auction_inq_info, wire, at + 0);
}

/* what was read of Auction Inquiry Message is what was written, byte for byte */
static void equal_auction_inquiry_message(const AuctionInquiryMessage *read, const AuctionInquiryMessage *written) {
  equal_st_auction_inq_info(&read->st_auction_inq_info, &written->st_auction_inq_info);
}

/* Auction Inquiry Message: written and read back, then read and written back */
static void check_auction_inquiry_message(void) {
  AuctionInquiryMessage sent;
  AuctionInquiryMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_auction_inquiry_message(&sent);
  assert(encode_auction_inquiry_message(&sent, wire, 0) == 36);
  lies_auction_inquiry_message(&sent, wire, 0);
  assert(decode_auction_inquiry_message(&got, wire, 0) == 36);
  equal_auction_inquiry_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_auction_inquiry_message(&got, wire, 0) == 36);
  assert(encode_auction_inquiry_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Auction Status Change Message: 262 bytes -------------------------------- */

/* Sent when the status of an auction changes */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t auction_number[2];            /* bytes 12 to 13 */
  uint8_t auction_status_char;          /* byte 14 */
  uint8_t action_code[3];               /* bytes 15 to 17 */
  uint8_t broadcast_destination[2];     /* bytes 18 to 19 */
  uint8_t broadcast_message_length[2];  /* bytes 20 to 21 */
  uint8_t broadcast_message[240];       /* bytes 22 to 261 */
} AuctionStatusChangeMessage;

/* any Auction Status Change Message at all: every byte one the checker chooses */
static void any_auction_status_change_message(AuctionStatusChangeMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->auction_number[i] = arbitrary(); }
  record->auction_status_char = arbitrary();
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Auction Status Change Message to the wire: 262 bytes from at, returning where the next byte goes */
static size_t encode_auction_status_change_message(const AuctionStatusChangeMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction_number[i]; }
  wire[at++] = record->auction_status_char;
  for (size_t i = 0; i < 3; i++) { wire[at++] = record->action_code[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Auction Status Change Message off the wire: 262 bytes from at, returning where the next byte lies */
static size_t decode_auction_status_change_message(AuctionStatusChangeMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->auction_number[i] = wire[at++]; }
  record->auction_status_char = wire[at++];
  for (size_t i = 0; i < 3; i++) { record->action_code[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Auction Status Change Message lies on the wire at its own offset */
static void lies_auction_status_change_message(const AuctionStatusChangeMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->auction_number[i]); }
  assert(wire[at + 14] == record->auction_status_char);
  for (size_t i = 0; i < 3; i++) { assert(wire[at + 15 + i] == record->action_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 22 + i] == record->broadcast_message[i]); }
}

/* what was read of Auction Status Change Message is what was written, byte for byte */
static void equal_auction_status_change_message(const AuctionStatusChangeMessage *read, const AuctionStatusChangeMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->auction_number[i] == written->auction_number[i]); }
  assert(read->auction_status_char == written->auction_status_char);
  for (size_t i = 0; i < 3; i++) { assert(read->action_code[i] == written->action_code[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Auction Status Change Message: written and read back, then read and written back */
static void check_auction_status_change_message(void) {
  AuctionStatusChangeMessage sent;
  AuctionStatusChangeMessage got;
  uint8_t wire[262];
  uint8_t again[262];

  any_auction_status_change_message(&sent);
  assert(encode_auction_status_change_message(&sent, wire, 0) == 262);
  lies_auction_status_change_message(&sent, wire, 0);
  assert(decode_auction_status_change_message(&got, wire, 0) == 262);
  equal_auction_status_change_message(&got, &sent);

  for (size_t i = 0; i < 262; i++) { wire[i] = arbitrary(); }
  assert(decode_auction_status_change_message(&got, wire, 0) == 262);
  assert(encode_auction_status_change_message(&got, again, 0) == 262);
  for (size_t i = 0; i < 262; i++) { assert(again[i] == wire[i]); }
}

/* ---- Preopen Shutdown Message: 258 bytes ------------------------------------- */

/* Sent when the market is preopened. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} PreopenShutdownMessage;

/* any Preopen Shutdown Message at all: every byte one the checker chooses */
static void any_preopen_shutdown_message(PreopenShutdownMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Preopen Shutdown Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_preopen_shutdown_message(const PreopenShutdownMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Preopen Shutdown Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_preopen_shutdown_message(PreopenShutdownMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Preopen Shutdown Message lies on the wire at its own offset */
static void lies_preopen_shutdown_message(const PreopenShutdownMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Preopen Shutdown Message is what was written, byte for byte */
static void equal_preopen_shutdown_message(const PreopenShutdownMessage *read, const PreopenShutdownMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Preopen Shutdown Message: written and read back, then read and written back */
static void check_preopen_shutdown_message(void) {
  PreopenShutdownMessage sent;
  PreopenShutdownMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_preopen_shutdown_message(&sent);
  assert(encode_preopen_shutdown_message(&sent, wire, 0) == 258);
  lies_preopen_shutdown_message(&sent, wire, 0);
  assert(decode_preopen_shutdown_message(&got, wire, 0) == 258);
  equal_preopen_shutdown_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_preopen_shutdown_message(&got, wire, 0) == 258);
  assert(encode_preopen_shutdown_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Preopen Market Order Restricted Message: 258 bytes ---------------------- */

/* Sent when market orders restriction starts during the preopen session. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} PreopenMarketOrderRestrictedMessage;

/* any Preopen Market Order Restricted Message at all: every byte one the checker chooses */
static void any_preopen_market_order_restricted_message(PreopenMarketOrderRestrictedMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Preopen Market Order Restricted Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_preopen_market_order_restricted_message(const PreopenMarketOrderRestrictedMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Preopen Market Order Restricted Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_preopen_market_order_restricted_message(PreopenMarketOrderRestrictedMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Preopen Market Order Restricted Message lies on the wire at its own offset */
static void lies_preopen_market_order_restricted_message(const PreopenMarketOrderRestrictedMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Preopen Market Order Restricted Message is what was written, byte for byte */
static void equal_preopen_market_order_restricted_message(const PreopenMarketOrderRestrictedMessage *read, const PreopenMarketOrderRestrictedMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Preopen Market Order Restricted Message: written and read back, then read and written back */
static void check_preopen_market_order_restricted_message(void) {
  PreopenMarketOrderRestrictedMessage sent;
  PreopenMarketOrderRestrictedMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_preopen_market_order_restricted_message(&sent);
  assert(encode_preopen_market_order_restricted_message(&sent, wire, 0) == 258);
  lies_preopen_market_order_restricted_message(&sent, wire, 0);
  assert(decode_preopen_market_order_restricted_message(&got, wire, 0) == 258);
  equal_preopen_market_order_restricted_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_preopen_market_order_restricted_message(&got, wire, 0) == 258);
  assert(encode_preopen_market_order_restricted_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Normal Market Preopen Ended Message: 258 bytes -------------------------- */

/* Sent when the preopen period ends. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} NormalMarketPreopenEndedMessage;

/* any Normal Market Preopen Ended Message at all: every byte one the checker chooses */
static void any_normal_market_preopen_ended_message(NormalMarketPreopenEndedMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Normal Market Preopen Ended Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_normal_market_preopen_ended_message(const NormalMarketPreopenEndedMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Normal Market Preopen Ended Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_normal_market_preopen_ended_message(NormalMarketPreopenEndedMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Normal Market Preopen Ended Message lies on the wire at its own offset */
static void lies_normal_market_preopen_ended_message(const NormalMarketPreopenEndedMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Normal Market Preopen Ended Message is what was written, byte for byte */
static void equal_normal_market_preopen_ended_message(const NormalMarketPreopenEndedMessage *read, const NormalMarketPreopenEndedMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Normal Market Preopen Ended Message: written and read back, then read and written back */
static void check_normal_market_preopen_ended_message(void) {
  NormalMarketPreopenEndedMessage sent;
  NormalMarketPreopenEndedMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_normal_market_preopen_ended_message(&sent);
  assert(encode_normal_market_preopen_ended_message(&sent, wire, 0) == 258);
  lies_normal_market_preopen_ended_message(&sent, wire, 0);
  assert(decode_normal_market_preopen_ended_message(&got, wire, 0) == 258);
  equal_normal_market_preopen_ended_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_normal_market_preopen_ended_message(&got, wire, 0) == 258);
  assert(encode_normal_market_preopen_ended_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Open Message: 258 bytes ------------------------------------------ */

/* Sent when the market is opened. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} MarketOpenMessage;

/* any Market Open Message at all: every byte one the checker chooses */
static void any_market_open_message(MarketOpenMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Market Open Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_market_open_message(const MarketOpenMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Market Open Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_market_open_message(MarketOpenMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Market Open Message lies on the wire at its own offset */
static void lies_market_open_message(const MarketOpenMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Market Open Message is what was written, byte for byte */
static void equal_market_open_message(const MarketOpenMessage *read, const MarketOpenMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Market Open Message: written and read back, then read and written back */
static void check_market_open_message(void) {
  MarketOpenMessage sent;
  MarketOpenMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_market_open_message(&sent);
  assert(encode_market_open_message(&sent, wire, 0) == 258);
  lies_market_open_message(&sent, wire, 0);
  assert(decode_market_open_message(&got, wire, 0) == 258);
  equal_market_open_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_market_open_message(&got, wire, 0) == 258);
  assert(encode_market_open_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cts Close For Cas Message: 258 bytes ------------------------------------ */

/* Sent when the normal market has closed for securities participating in the closing auction session. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} CtsCloseForCasMessage;

/* any Cts Close For Cas Message at all: every byte one the checker chooses */
static void any_cts_close_for_cas_message(CtsCloseForCasMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Cts Close For Cas Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_cts_close_for_cas_message(const CtsCloseForCasMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Cts Close For Cas Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_cts_close_for_cas_message(CtsCloseForCasMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Cts Close For Cas Message lies on the wire at its own offset */
static void lies_cts_close_for_cas_message(const CtsCloseForCasMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Cts Close For Cas Message is what was written, byte for byte */
static void equal_cts_close_for_cas_message(const CtsCloseForCasMessage *read, const CtsCloseForCasMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Cts Close For Cas Message: written and read back, then read and written back */
static void check_cts_close_for_cas_message(void) {
  CtsCloseForCasMessage sent;
  CtsCloseForCasMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_cts_close_for_cas_message(&sent);
  assert(encode_cts_close_for_cas_message(&sent, wire, 0) == 258);
  lies_cts_close_for_cas_message(&sent, wire, 0);
  assert(decode_cts_close_for_cas_message(&got, wire, 0) == 258);
  equal_cts_close_for_cas_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_cts_close_for_cas_message(&got, wire, 0) == 258);
  assert(encode_cts_close_for_cas_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Revised Price Band Completed Message: 258 bytes ------------------------- */

/* Sent when the price band of securities is revised for the Closing Auction Session. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} RevisedPriceBandCompletedMessage;

/* any Revised Price Band Completed Message at all: every byte one the checker chooses */
static void any_revised_price_band_completed_message(RevisedPriceBandCompletedMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Revised Price Band Completed Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_revised_price_band_completed_message(const RevisedPriceBandCompletedMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Revised Price Band Completed Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_revised_price_band_completed_message(RevisedPriceBandCompletedMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Revised Price Band Completed Message lies on the wire at its own offset */
static void lies_revised_price_band_completed_message(const RevisedPriceBandCompletedMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Revised Price Band Completed Message is what was written, byte for byte */
static void equal_revised_price_band_completed_message(const RevisedPriceBandCompletedMessage *read, const RevisedPriceBandCompletedMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Revised Price Band Completed Message: written and read back, then read and written back */
static void check_revised_price_band_completed_message(void) {
  RevisedPriceBandCompletedMessage sent;
  RevisedPriceBandCompletedMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_revised_price_band_completed_message(&sent);
  assert(encode_revised_price_band_completed_message(&sent, wire, 0) == 258);
  lies_revised_price_band_completed_message(&sent, wire, 0);
  assert(decode_revised_price_band_completed_message(&got, wire, 0) == 258);
  equal_revised_price_band_completed_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_revised_price_band_completed_message(&got, wire, 0) == 258);
  assert(encode_revised_price_band_completed_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cas Start Message: 258 bytes -------------------------------------------- */

/* Sent when the closing auction session has started. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} CasStartMessage;

/* any Cas Start Message at all: every byte one the checker chooses */
static void any_cas_start_message(CasStartMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Cas Start Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_cas_start_message(const CasStartMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Cas Start Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_cas_start_message(CasStartMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Cas Start Message lies on the wire at its own offset */
static void lies_cas_start_message(const CasStartMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Cas Start Message is what was written, byte for byte */
static void equal_cas_start_message(const CasStartMessage *read, const CasStartMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Cas Start Message: written and read back, then read and written back */
static void check_cas_start_message(void) {
  CasStartMessage sent;
  CasStartMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_cas_start_message(&sent);
  assert(encode_cas_start_message(&sent, wire, 0) == 258);
  lies_cas_start_message(&sent, wire, 0);
  assert(decode_cas_start_message(&got, wire, 0) == 258);
  equal_cas_start_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_cas_start_message(&got, wire, 0) == 258);
  assert(encode_cas_start_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Order Restricted Message: 258 bytes ------------------------------ */

/* Sent when market orders restriction starts during the closing auction session. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} MarketOrderRestrictedMessage;

/* any Market Order Restricted Message at all: every byte one the checker chooses */
static void any_market_order_restricted_message(MarketOrderRestrictedMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Market Order Restricted Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_market_order_restricted_message(const MarketOrderRestrictedMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Market Order Restricted Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_market_order_restricted_message(MarketOrderRestrictedMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Market Order Restricted Message lies on the wire at its own offset */
static void lies_market_order_restricted_message(const MarketOrderRestrictedMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Market Order Restricted Message is what was written, byte for byte */
static void equal_market_order_restricted_message(const MarketOrderRestrictedMessage *read, const MarketOrderRestrictedMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Market Order Restricted Message: written and read back, then read and written back */
static void check_market_order_restricted_message(void) {
  MarketOrderRestrictedMessage sent;
  MarketOrderRestrictedMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_market_order_restricted_message(&sent);
  assert(encode_market_order_restricted_message(&sent, wire, 0) == 258);
  lies_market_order_restricted_message(&sent, wire, 0);
  assert(decode_market_order_restricted_message(&got, wire, 0) == 258);
  equal_market_order_restricted_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_market_order_restricted_message(&got, wire, 0) == 258);
  assert(encode_market_order_restricted_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Cas End Message: 258 bytes ---------------------------------------------- */

/* Sent when the closing auction session has ended. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} CasEndMessage;

/* any Cas End Message at all: every byte one the checker chooses */
static void any_cas_end_message(CasEndMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Cas End Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_cas_end_message(const CasEndMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Cas End Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_cas_end_message(CasEndMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Cas End Message lies on the wire at its own offset */
static void lies_cas_end_message(const CasEndMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Cas End Message is what was written, byte for byte */
static void equal_cas_end_message(const CasEndMessage *read, const CasEndMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Cas End Message: written and read back, then read and written back */
static void check_cas_end_message(void) {
  CasEndMessage sent;
  CasEndMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_cas_end_message(&sent);
  assert(encode_cas_end_message(&sent, wire, 0) == 258);
  lies_cas_end_message(&sent, wire, 0);
  assert(decode_cas_end_message(&got, wire, 0) == 258);
  equal_cas_end_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_cas_end_message(&got, wire, 0) == 258);
  assert(encode_cas_end_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market Close Message: 258 bytes ----------------------------------------- */

/* Sent when the market is closed. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} MarketCloseMessage;

/* any Market Close Message at all: every byte one the checker chooses */
static void any_market_close_message(MarketCloseMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Market Close Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_market_close_message(const MarketCloseMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Market Close Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_market_close_message(MarketCloseMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Market Close Message lies on the wire at its own offset */
static void lies_market_close_message(const MarketCloseMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Market Close Message is what was written, byte for byte */
static void equal_market_close_message(const MarketCloseMessage *read, const MarketCloseMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Market Close Message: written and read back, then read and written back */
static void check_market_close_message(void) {
  MarketCloseMessage sent;
  MarketCloseMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_market_close_message(&sent);
  assert(encode_market_close_message(&sent, wire, 0) == 258);
  lies_market_close_message(&sent, wire, 0);
  assert(decode_market_close_message(&got, wire, 0) == 258);
  equal_market_close_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_market_close_message(&got, wire, 0) == 258);
  assert(encode_market_close_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Closing Start Message: 258 bytes ---------------------------------------- */

/* Sent when the closing session is opened. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} ClosingStartMessage;

/* any Closing Start Message at all: every byte one the checker chooses */
static void any_closing_start_message(ClosingStartMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Closing Start Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_closing_start_message(const ClosingStartMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Closing Start Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_closing_start_message(ClosingStartMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Closing Start Message lies on the wire at its own offset */
static void lies_closing_start_message(const ClosingStartMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Closing Start Message is what was written, byte for byte */
static void equal_closing_start_message(const ClosingStartMessage *read, const ClosingStartMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Closing Start Message: written and read back, then read and written back */
static void check_closing_start_message(void) {
  ClosingStartMessage sent;
  ClosingStartMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_closing_start_message(&sent);
  assert(encode_closing_start_message(&sent, wire, 0) == 258);
  lies_closing_start_message(&sent, wire, 0);
  assert(decode_closing_start_message(&got, wire, 0) == 258);
  equal_closing_start_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_closing_start_message(&got, wire, 0) == 258);
  assert(encode_closing_start_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Closing End Message: 258 bytes ------------------------------------------ */

/* Sent when the closing session is closed. */
typedef struct {
  SecInfo sec_info;                     /* bytes 0 to 11 */
  uint8_t market_type[2];               /* bytes 12 to 13 */
  uint8_t broadcast_destination[2];     /* bytes 14 to 15 */
  uint8_t broadcast_message_length[2];  /* bytes 16 to 17 */
  uint8_t broadcast_message[240];       /* bytes 18 to 257 */
} ClosingEndMessage;

/* any Closing End Message at all: every byte one the checker chooses */
static void any_closing_end_message(ClosingEndMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = arbitrary(); }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = arbitrary(); }
}

/* Closing End Message to the wire: 258 bytes from at, returning where the next byte goes */
static size_t encode_closing_end_message(const ClosingEndMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_destination[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->broadcast_message_length[i]; }
  for (size_t i = 0; i < 240; i++) { wire[at++] = record->broadcast_message[i]; }

  return at;
}

/* Closing End Message off the wire: 258 bytes from at, returning where the next byte lies */
static size_t decode_closing_end_message(ClosingEndMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_destination[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->broadcast_message_length[i] = wire[at++]; }
  for (size_t i = 0; i < 240; i++) { record->broadcast_message[i] = wire[at++]; }

  return at;
}

/* every field of Closing End Message lies on the wire at its own offset */
static void lies_closing_end_message(const ClosingEndMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(wire[at + 18 + i] == record->broadcast_message[i]); }
}

/* what was read of Closing End Message is what was written, byte for byte */
static void equal_closing_end_message(const ClosingEndMessage *read, const ClosingEndMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_destination[i] == written->broadcast_destination[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->broadcast_message_length[i] == written->broadcast_message_length[i]); }
  for (size_t i = 0; i < 240; i++) { assert(read->broadcast_message[i] == written->broadcast_message[i]); }
}

/* Closing End Message: written and read back, then read and written back */
static void check_closing_end_message(void) {
  ClosingEndMessage sent;
  ClosingEndMessage got;
  uint8_t wire[258];
  uint8_t again[258];

  any_closing_end_message(&sent);
  assert(encode_closing_end_message(&sent, wire, 0) == 258);
  lies_closing_end_message(&sent, wire, 0);
  assert(decode_closing_end_message(&got, wire, 0) == 258);
  equal_closing_end_message(&got, &sent);

  for (size_t i = 0; i < 258; i++) { wire[i] = arbitrary(); }
  assert(decode_closing_end_message(&got, wire, 0) == 258);
  assert(encode_closing_end_message(&got, again, 0) == 258);
  for (size_t i = 0; i < 258; i++) { assert(again[i] == wire[i]); }
}

/* ---- Symbol Status Change Action Message: 18 bytes --------------------------- */

/* Carries a security level trading or market status change */
typedef struct {
  SecInfo sec_info;              /* bytes 0 to 11 */
  uint8_t market_type[2];        /* bytes 12 to 13 */
  uint8_t reserved_2[2];         /* bytes 14 to 15 */
  uint8_t action_code_short[2];  /* bytes 16 to 17 */
} SymbolStatusChangeActionMessage;

/* any Symbol Status Change Action Message at all: every byte one the checker chooses */
static void any_symbol_status_change_action_message(SymbolStatusChangeActionMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->action_code_short[i] = arbitrary(); }
}

/* Symbol Status Change Action Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_symbol_status_change_action_message(const SymbolStatusChangeActionMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->market_type[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->action_code_short[i]; }

  return at;
}

/* Symbol Status Change Action Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_symbol_status_change_action_message(SymbolStatusChangeActionMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->market_type[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->action_code_short[i] = wire[at++]; }

  return at;
}

/* every field of Symbol Status Change Action Message lies on the wire at its own offset */
static void lies_symbol_status_change_action_message(const SymbolStatusChangeActionMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 14 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->action_code_short[i]); }
}

/* what was read of Symbol Status Change Action Message is what was written, byte for byte */
static void equal_symbol_status_change_action_message(const SymbolStatusChangeActionMessage *read, const SymbolStatusChangeActionMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->market_type[i] == written->market_type[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->action_code_short[i] == written->action_code_short[i]); }
}

/* Symbol Status Change Action Message: written and read back, then read and written back */
static void check_symbol_status_change_action_message(void) {
  SymbolStatusChangeActionMessage sent;
  SymbolStatusChangeActionMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_symbol_status_change_action_message(&sent);
  assert(encode_symbol_status_change_action_message(&sent, wire, 0) == 18);
  lies_symbol_status_change_action_message(&sent, wire, 0);
  assert(decode_symbol_status_change_action_message(&got, wire, 0) == 18);
  equal_symbol_status_change_action_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_symbol_status_change_action_message(&got, wire, 0) == 18);
  assert(encode_symbol_status_change_action_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Open Price Message: 18 bytes ----------------------------------- */

/* Carries the open price of a security when the market opens. The document states this transaction code is not sent by the exchange */
typedef struct {
  SecInfo sec_info;          /* bytes 0 to 11 */
  uint8_t token_short[2];    /* bytes 12 to 13 */
  uint8_t opening_price[4];  /* bytes 14 to 17 */
} SecurityOpenPriceMessage;

/* any Security Open Price Message at all: every byte one the checker chooses */
static void any_security_open_price_message(SecurityOpenPriceMessage *record) {
  any_sec_info(&record->sec_info);
  for (size_t i = 0; i < 2; i++) { record->token_short[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->opening_price[i] = arbitrary(); }
}

/* Security Open Price Message to the wire: 18 bytes from at, returning where the next byte goes */
static size_t encode_security_open_price_message(const SecurityOpenPriceMessage *record, uint8_t *wire, size_t at) {
  at = encode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->token_short[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->opening_price[i]; }

  return at;
}

/* Security Open Price Message off the wire: 18 bytes from at, returning where the next byte lies */
static size_t decode_security_open_price_message(SecurityOpenPriceMessage *record, const uint8_t *wire, size_t at) {
  at = decode_sec_info(&record->sec_info, wire, at);
  for (size_t i = 0; i < 2; i++) { record->token_short[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->opening_price[i] = wire[at++]; }

  return at;
}

/* every field of Security Open Price Message lies on the wire at its own offset */
static void lies_security_open_price_message(const SecurityOpenPriceMessage *record, const uint8_t *wire, size_t at) {
  lies_sec_info(&record->sec_info, wire, at + 0);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 12 + i] == record->token_short[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->opening_price[i]); }
}

/* what was read of Security Open Price Message is what was written, byte for byte */
static void equal_security_open_price_message(const SecurityOpenPriceMessage *read, const SecurityOpenPriceMessage *written) {
  equal_sec_info(&read->sec_info, &written->sec_info);
  for (size_t i = 0; i < 2; i++) { assert(read->token_short[i] == written->token_short[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->opening_price[i] == written->opening_price[i]); }
}

/* Security Open Price Message: written and read back, then read and written back */
static void check_security_open_price_message(void) {
  SecurityOpenPriceMessage sent;
  SecurityOpenPriceMessage got;
  uint8_t wire[18];
  uint8_t again[18];

  any_security_open_price_message(&sent);
  assert(encode_security_open_price_message(&sent, wire, 0) == 18);
  lies_security_open_price_message(&sent, wire, 0);
  assert(decode_security_open_price_message(&got, wire, 0) == 18);
  equal_security_open_price_message(&got, &sent);

  for (size_t i = 0; i < 18; i++) { wire[i] = arbitrary(); }
  assert(decode_security_open_price_message(&got, wire, 0) == 18);
  assert(encode_security_open_price_message(&got, again, 0) == 18);
  for (size_t i = 0; i < 18; i++) { assert(again[i] == wire[i]); }
}

/* ---- Security Eligible Indicators: 2 bytes ----------------------------------- */

/* SECURITY ELIGIBLE INDICATORS */
typedef struct {
  uint8_t security_eligible_indicator;  /* byte 0 */
  uint8_t reserved_1;                   /* byte 1 */
} SecurityEligibleIndicators;

/* any Security Eligible Indicators at all: every byte one the checker chooses */
static void any_security_eligible_indicators(SecurityEligibleIndicators *record) {
  record->security_eligible_indicator = arbitrary();
  record->reserved_1 = arbitrary();
}

/* Security Eligible Indicators to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_security_eligible_indicators(const SecurityEligibleIndicators *record, uint8_t *wire, size_t at) {
  wire[at++] = record->security_eligible_indicator;
  wire[at++] = record->reserved_1;

  return at;
}

/* Security Eligible Indicators off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_security_eligible_indicators(SecurityEligibleIndicators *record, const uint8_t *wire, size_t at) {
  record->security_eligible_indicator = wire[at++];
  record->reserved_1 = wire[at++];

  return at;
}

/* every field of Security Eligible Indicators lies on the wire at its own offset */
static void lies_security_eligible_indicators(const SecurityEligibleIndicators *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->security_eligible_indicator);
  assert(wire[at + 1] == record->reserved_1);
}

/* what was read of Security Eligible Indicators is what was written, byte for byte */
static void equal_security_eligible_indicators(const SecurityEligibleIndicators *read, const SecurityEligibleIndicators *written) {
  assert(read->security_eligible_indicator == written->security_eligible_indicator);
  assert(read->reserved_1 == written->reserved_1);
}

/* Security Eligible Indicators: written and read back, then read and written back */
static void check_security_eligible_indicators(void) {
  SecurityEligibleIndicators sent;
  SecurityEligibleIndicators got;
  uint8_t wire[2];
  uint8_t again[2];

  any_security_eligible_indicators(&sent);
  assert(encode_security_eligible_indicators(&sent, wire, 0) == 2);
  lies_security_eligible_indicators(&sent, wire, 0);
  assert(decode_security_eligible_indicators(&got, wire, 0) == 2);
  equal_security_eligible_indicators(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_security_eligible_indicators(&got, wire, 0) == 2);
  assert(encode_security_eligible_indicators(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Information Broadcast Message: 54 bytes -------------------------- */

/* Sent when any global operating parameter or the status of a market is changed */
typedef struct {
  uint8_t normal[2];                                        /* bytes 0 to 1 */
  uint8_t oddlot[2];                                        /* bytes 2 to 3 */
  uint8_t spot[2];                                          /* bytes 4 to 5 */
  uint8_t auction[2];                                       /* bytes 6 to 7 */
  uint8_t call_auction_1[2];                                /* bytes 8 to 9 */
  uint8_t call_auction_2[2];                                /* bytes 10 to 11 */
  uint8_t market_index[4];                                  /* bytes 12 to 15 */
  uint8_t default_settlement_period[2];                     /* bytes 16 to 17 */
  uint8_t second_default_settlement_period[2];              /* bytes 18 to 19 */
  uint8_t third_default_settlement_period[2];               /* bytes 20 to 21 */
  uint8_t competitor_period[2];                             /* bytes 22 to 23 */
  uint8_t solicitor_period[2];                              /* bytes 24 to 25 */
  uint8_t warning_percent[2];                               /* bytes 26 to 27 */
  uint8_t volume_freeze_percent[2];                         /* bytes 28 to 29 */
  uint8_t reserved_2[2];                                    /* bytes 30 to 31 */
  uint8_t terminal_idle_time[2];                            /* bytes 32 to 33 */
  uint8_t board_lot_quantity[4];                            /* bytes 34 to 37 */
  uint8_t tick_size[4];                                     /* bytes 38 to 41 */
  uint8_t maximum_gtc_days[2];                              /* bytes 42 to 43 */
  SecurityEligibleIndicators security_eligible_indicators;  /* bytes 44 to 45 */
  uint8_t disclosed_quantity_percent_allowed[2];            /* bytes 46 to 47 */
  uint8_t reserved_6[6];                                    /* bytes 48 to 53 */
} SystemInformationBroadcastMessage;

/* any System Information Broadcast Message at all: every byte one the checker chooses */
static void any_system_information_broadcast_message(SystemInformationBroadcastMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->call_auction_1[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->call_auction_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_index[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->second_default_settlement_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->third_default_settlement_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->competitor_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->solicitor_period[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->warning_percent[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->volume_freeze_percent[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->terminal_idle_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->board_lot_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->tick_size[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->maximum_gtc_days[i] = arbitrary(); }
  any_security_eligible_indicators(&record->security_eligible_indicators);
  for (size_t i = 0; i < 2; i++) { record->disclosed_quantity_percent_allowed[i] = arbitrary(); }
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = arbitrary(); }
}

/* System Information Broadcast Message to the wire: 54 bytes from at, returning where the next byte goes */
static size_t encode_system_information_broadcast_message(const SystemInformationBroadcastMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->normal[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->oddlot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->spot[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->auction[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->call_auction_1[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->call_auction_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_index[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->default_settlement_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->second_default_settlement_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->third_default_settlement_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->competitor_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->solicitor_period[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->warning_percent[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->volume_freeze_percent[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->terminal_idle_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->board_lot_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->tick_size[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->maximum_gtc_days[i]; }
  at = encode_security_eligible_indicators(&record->security_eligible_indicators, wire, at);
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->disclosed_quantity_percent_allowed[i]; }
  for (size_t i = 0; i < 6; i++) { wire[at++] = record->reserved_6[i]; }

  return at;
}

/* System Information Broadcast Message off the wire: 54 bytes from at, returning where the next byte lies */
static size_t decode_system_information_broadcast_message(SystemInformationBroadcastMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->normal[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->oddlot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->spot[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->auction[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->call_auction_1[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->call_auction_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_index[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->default_settlement_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->second_default_settlement_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->third_default_settlement_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->competitor_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->solicitor_period[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->warning_percent[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->volume_freeze_percent[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->terminal_idle_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->board_lot_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->tick_size[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->maximum_gtc_days[i] = wire[at++]; }
  at = decode_security_eligible_indicators(&record->security_eligible_indicators, wire, at);
  for (size_t i = 0; i < 2; i++) { record->disclosed_quantity_percent_allowed[i] = wire[at++]; }
  for (size_t i = 0; i < 6; i++) { record->reserved_6[i] = wire[at++]; }

  return at;
}

/* every field of System Information Broadcast Message lies on the wire at its own offset */
static void lies_system_information_broadcast_message(const SystemInformationBroadcastMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 4 + i] == record->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 6 + i] == record->auction[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->call_auction_1[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->call_auction_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->market_index[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 16 + i] == record->default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 18 + i] == record->second_default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->third_default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 22 + i] == record->competitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 24 + i] == record->solicitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 26 + i] == record->warning_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 28 + i] == record->volume_freeze_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 30 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 32 + i] == record->terminal_idle_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->board_lot_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 38 + i] == record->tick_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 42 + i] == record->maximum_gtc_days[i]); }
  lies_security_eligible_indicators(&record->security_eligible_indicators, wire, at + 44);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 46 + i] == record->disclosed_quantity_percent_allowed[i]); }
  for (size_t i = 0; i < 6; i++) { assert(wire[at + 48 + i] == record->reserved_6[i]); }
}

/* what was read of System Information Broadcast Message is what was written, byte for byte */
static void equal_system_information_broadcast_message(const SystemInformationBroadcastMessage *read, const SystemInformationBroadcastMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->normal[i] == written->normal[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->oddlot[i] == written->oddlot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->spot[i] == written->spot[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->auction[i] == written->auction[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->call_auction_1[i] == written->call_auction_1[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->call_auction_2[i] == written->call_auction_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_index[i] == written->market_index[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->default_settlement_period[i] == written->default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->second_default_settlement_period[i] == written->second_default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->third_default_settlement_period[i] == written->third_default_settlement_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->competitor_period[i] == written->competitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->solicitor_period[i] == written->solicitor_period[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->warning_percent[i] == written->warning_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->volume_freeze_percent[i] == written->volume_freeze_percent[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->terminal_idle_time[i] == written->terminal_idle_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->board_lot_quantity[i] == written->board_lot_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->tick_size[i] == written->tick_size[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->maximum_gtc_days[i] == written->maximum_gtc_days[i]); }
  equal_security_eligible_indicators(&read->security_eligible_indicators, &written->security_eligible_indicators);
  for (size_t i = 0; i < 2; i++) { assert(read->disclosed_quantity_percent_allowed[i] == written->disclosed_quantity_percent_allowed[i]); }
  for (size_t i = 0; i < 6; i++) { assert(read->reserved_6[i] == written->reserved_6[i]); }
}

/* System Information Broadcast Message: written and read back, then read and written back */
static void check_system_information_broadcast_message(void) {
  SystemInformationBroadcastMessage sent;
  SystemInformationBroadcastMessage got;
  uint8_t wire[54];
  uint8_t again[54];

  any_system_information_broadcast_message(&sent);
  assert(encode_system_information_broadcast_message(&sent, wire, 0) == 54);
  lies_system_information_broadcast_message(&sent, wire, 0);
  assert(decode_system_information_broadcast_message(&got, wire, 0) == 54);
  equal_system_information_broadcast_message(&got, &sent);

  for (size_t i = 0; i < 54; i++) { wire[i] = arbitrary(); }
  assert(decode_system_information_broadcast_message(&got, wire, 0) == 54);
  assert(encode_system_information_broadcast_message(&got, again, 0) == 54);
  for (size_t i = 0; i < 54; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_bcast_header();
  check_broadcast_journal_vct_message();
  check_sec_info();
  check_participant_master_change_message();
  check_turnover_exceeded_message();
  check_broker_reactivated_message();
  check_st_auction_inq_info();
  check_auction_inquiry_message();
  check_auction_status_change_message();
  check_preopen_shutdown_message();
  check_preopen_market_order_restricted_message();
  check_normal_market_preopen_ended_message();
  check_market_open_message();
  check_cts_close_for_cas_message();
  check_revised_price_band_completed_message();
  check_cas_start_message();
  check_market_order_restricted_message();
  check_cas_end_message();
  check_market_close_message();
  check_closing_start_message();
  check_closing_end_message();
  check_symbol_status_change_action_message();
  check_security_open_price_message();
  check_security_eligible_indicators();
  check_system_information_broadcast_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
