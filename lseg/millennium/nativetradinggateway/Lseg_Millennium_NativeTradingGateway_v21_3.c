// lseg/millennium/nativetradinggateway/Lseg_Millennium_NativeTradingGateway_v21_3.c
/*
 * London Stock Exchange Native Trading Gateway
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
 *   - a length prefix framing what follows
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

/* ---- Message Header: 4 bytes ------------------------------------------------- */

/* Native Trading Gateway Message Header */
typedef struct {
  uint8_t start_of_message;   /* byte 0 */
  uint8_t message_length[2];  /* bytes 1 to 2 */
  uint8_t message_type;       /* byte 3 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  record->start_of_message = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = arbitrary(); }
  record->message_type = arbitrary();
}

/* Message Header to the wire: 4 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  wire[at++] = record->start_of_message;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->message_length[i]; }
  wire[at++] = record->message_type;

  return at;
}

/* Message Header off the wire: 4 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  record->start_of_message = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->message_length[i] = wire[at++]; }
  record->message_type = wire[at++];

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->start_of_message);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 1 + i] == record->message_length[i]); }
  assert(wire[at + 3] == record->message_type);
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  assert(read->start_of_message == written->start_of_message);
  for (size_t i = 0; i < 2; i++) { assert(read->message_length[i] == written->message_length[i]); }
  assert(read->message_type == written->message_type);
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[4];
  uint8_t again[4];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 4);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 4);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 4; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 4);
  assert(encode_message_header(&got, again, 0) == 4);
  for (size_t i = 0; i < 4; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Message: 76 bytes ------------------------------------------------- */

/* Allows the client and server to establish a session. */
typedef struct {
  uint8_t user_name[25];     /* bytes 0 to 24 */
  uint8_t password[25];      /* bytes 25 to 49 */
  uint8_t new_password[25];  /* bytes 50 to 74 */
  uint8_t message_version;   /* byte 75 */
} LogonMessage;

/* any Logon Message at all: every byte one the checker chooses */
static void any_logon_message(LogonMessage *record) {
  for (size_t i = 0; i < 25; i++) { record->user_name[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->password[i] = arbitrary(); }
  for (size_t i = 0; i < 25; i++) { record->new_password[i] = arbitrary(); }
  record->message_version = arbitrary();
}

/* Logon Message to the wire: 76 bytes from at, returning where the next byte goes */
static size_t encode_logon_message(const LogonMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->user_name[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->password[i]; }
  for (size_t i = 0; i < 25; i++) { wire[at++] = record->new_password[i]; }
  wire[at++] = record->message_version;

  return at;
}

/* Logon Message off the wire: 76 bytes from at, returning where the next byte lies */
static size_t decode_logon_message(LogonMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 25; i++) { record->user_name[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->password[i] = wire[at++]; }
  for (size_t i = 0; i < 25; i++) { record->new_password[i] = wire[at++]; }
  record->message_version = wire[at++];

  return at;
}

/* every field of Logon Message lies on the wire at its own offset */
static void lies_logon_message(const LogonMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 0 + i] == record->user_name[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 25 + i] == record->password[i]); }
  for (size_t i = 0; i < 25; i++) { assert(wire[at + 50 + i] == record->new_password[i]); }
  assert(wire[at + 75] == record->message_version);
}

/* what was read of Logon Message is what was written, byte for byte */
static void equal_logon_message(const LogonMessage *read, const LogonMessage *written) {
  for (size_t i = 0; i < 25; i++) { assert(read->user_name[i] == written->user_name[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->password[i] == written->password[i]); }
  for (size_t i = 0; i < 25; i++) { assert(read->new_password[i] == written->new_password[i]); }
  assert(read->message_version == written->message_version);
}

/* Logon Message: written and read back, then read and written back */
static void check_logon_message(void) {
  LogonMessage sent;
  LogonMessage got;
  uint8_t wire[76];
  uint8_t again[76];

  any_logon_message(&sent);
  assert(encode_logon_message(&sent, wire, 0) == 76);
  lies_logon_message(&sent, wire, 0);
  assert(decode_logon_message(&got, wire, 0) == 76);
  equal_logon_message(&got, &sent);

  for (size_t i = 0; i < 76; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_message(&got, wire, 0) == 76);
  assert(encode_logon_message(&got, again, 0) == 76);
  for (size_t i = 0; i < 76; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logon Reply Message: 34 bytes ------------------------------------------- */

/* Allows the server to acknowledge a client's Logon. */
typedef struct {
  uint8_t reject_code[4];                 /* bytes 0 to 3 */
  uint8_t password_expiry_day_count[30];  /* bytes 4 to 33 */
} LogonReplyMessage;

/* any Logon Reply Message at all: every byte one the checker chooses */
static void any_logon_reply_message(LogonReplyMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->password_expiry_day_count[i] = arbitrary(); }
}

/* Logon Reply Message to the wire: 34 bytes from at, returning where the next byte goes */
static size_t encode_logon_reply_message(const LogonReplyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->password_expiry_day_count[i]; }

  return at;
}

/* Logon Reply Message off the wire: 34 bytes from at, returning where the next byte lies */
static size_t decode_logon_reply_message(LogonReplyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->password_expiry_day_count[i] = wire[at++]; }

  return at;
}

/* every field of Logon Reply Message lies on the wire at its own offset */
static void lies_logon_reply_message(const LogonReplyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->reject_code[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 4 + i] == record->password_expiry_day_count[i]); }
}

/* what was read of Logon Reply Message is what was written, byte for byte */
static void equal_logon_reply_message(const LogonReplyMessage *read, const LogonReplyMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->password_expiry_day_count[i] == written->password_expiry_day_count[i]); }
}

/* Logon Reply Message: written and read back, then read and written back */
static void check_logon_reply_message(void) {
  LogonReplyMessage sent;
  LogonReplyMessage got;
  uint8_t wire[34];
  uint8_t again[34];

  any_logon_reply_message(&sent);
  assert(encode_logon_reply_message(&sent, wire, 0) == 34);
  lies_logon_reply_message(&sent, wire, 0);
  assert(decode_logon_reply_message(&got, wire, 0) == 34);
  equal_logon_reply_message(&got, &sent);

  for (size_t i = 0; i < 34; i++) { wire[i] = arbitrary(); }
  assert(decode_logon_reply_message(&got, wire, 0) == 34);
  assert(encode_logon_reply_message(&got, again, 0) == 34);
  for (size_t i = 0; i < 34; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logout Message: 20 bytes ------------------------------------------------ */

/* Allows the client and server to terminate a session. */
typedef struct {
  uint8_t reason[20];  /* bytes 0 to 19 */
} LogoutMessage;

/* any Logout Message at all: every byte one the checker chooses */
static void any_logout_message(LogoutMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->reason[i] = arbitrary(); }
}

/* Logout Message to the wire: 20 bytes from at, returning where the next byte goes */
static size_t encode_logout_message(const LogoutMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->reason[i]; }

  return at;
}

/* Logout Message off the wire: 20 bytes from at, returning where the next byte lies */
static size_t decode_logout_message(LogoutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->reason[i] = wire[at++]; }

  return at;
}

/* every field of Logout Message lies on the wire at its own offset */
static void lies_logout_message(const LogoutMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->reason[i]); }
}

/* what was read of Logout Message is what was written, byte for byte */
static void equal_logout_message(const LogoutMessage *read, const LogoutMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->reason[i] == written->reason[i]); }
}

/* Logout Message: written and read back, then read and written back */
static void check_logout_message(void) {
  LogoutMessage sent;
  LogoutMessage got;
  uint8_t wire[20];
  uint8_t again[20];

  any_logout_message(&sent);
  assert(encode_logout_message(&sent, wire, 0) == 20);
  lies_logout_message(&sent, wire, 0);
  assert(decode_logout_message(&got, wire, 0) == 20);
  equal_logout_message(&got, &sent);

  for (size_t i = 0; i < 20; i++) { wire[i] = arbitrary(); }
  assert(decode_logout_message(&got, wire, 0) == 20);
  assert(encode_logout_message(&got, again, 0) == 20);
  for (size_t i = 0; i < 20; i++) { assert(again[i] == wire[i]); }
}

/* ---- Reject Message: 55 bytes ------------------------------------------------ */

/* Used to reject a message that does not comply with the Native Trading Gateway messaging protocol. */
typedef struct {
  uint8_t reject_code[4];         /* bytes 0 to 3 */
  uint8_t reject_reason[30];      /* bytes 4 to 33 */
  uint8_t rejected_message_type;  /* byte 34 */
  uint8_t client_order_id[20];    /* bytes 35 to 54 */
} RejectMessage;

/* any Reject Message at all: every byte one the checker chooses */
static void any_reject_message(RejectMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 30; i++) { record->reject_reason[i] = arbitrary(); }
  record->rejected_message_type = arbitrary();
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
}

/* Reject Message to the wire: 55 bytes from at, returning where the next byte goes */
static size_t encode_reject_message(const RejectMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  for (size_t i = 0; i < 30; i++) { wire[at++] = record->reject_reason[i]; }
  wire[at++] = record->rejected_message_type;
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }

  return at;
}

/* Reject Message off the wire: 55 bytes from at, returning where the next byte lies */
static size_t decode_reject_message(RejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 30; i++) { record->reject_reason[i] = wire[at++]; }
  record->rejected_message_type = wire[at++];
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }

  return at;
}

/* every field of Reject Message lies on the wire at its own offset */
static void lies_reject_message(const RejectMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->reject_code[i]); }
  for (size_t i = 0; i < 30; i++) { assert(wire[at + 4 + i] == record->reject_reason[i]); }
  assert(wire[at + 34] == record->rejected_message_type);
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 35 + i] == record->client_order_id[i]); }
}

/* what was read of Reject Message is what was written, byte for byte */
static void equal_reject_message(const RejectMessage *read, const RejectMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  for (size_t i = 0; i < 30; i++) { assert(read->reject_reason[i] == written->reject_reason[i]); }
  assert(read->rejected_message_type == written->rejected_message_type);
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
}

/* Reject Message: written and read back, then read and written back */
static void check_reject_message(void) {
  RejectMessage sent;
  RejectMessage got;
  uint8_t wire[55];
  uint8_t again[55];

  any_reject_message(&sent);
  assert(encode_reject_message(&sent, wire, 0) == 55);
  lies_reject_message(&sent, wire, 0);
  assert(decode_reject_message(&got, wire, 0) == 55);
  equal_reject_message(&got, &sent);

  for (size_t i = 0; i < 55; i++) { wire[i] = arbitrary(); }
  assert(decode_reject_message(&got, wire, 0) == 55);
  assert(encode_reject_message(&got, again, 0) == 55);
  for (size_t i = 0; i < 55; i++) { assert(again[i] == wire[i]); }
}

/* ---- System Status Message: 2 bytes ------------------------------------------ */

/* Indicates service non availability of a partition, disseminated on the recovery and realtime channels. */
typedef struct {
  uint8_t app_id;      /* byte 0 */
  uint8_t app_status;  /* byte 1 */
} SystemStatusMessage;

/* any System Status Message at all: every byte one the checker chooses */
static void any_system_status_message(SystemStatusMessage *record) {
  record->app_id = arbitrary();
  record->app_status = arbitrary();
}

/* System Status Message to the wire: 2 bytes from at, returning where the next byte goes */
static size_t encode_system_status_message(const SystemStatusMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->app_id;
  wire[at++] = record->app_status;

  return at;
}

/* System Status Message off the wire: 2 bytes from at, returning where the next byte lies */
static size_t decode_system_status_message(SystemStatusMessage *record, const uint8_t *wire, size_t at) {
  record->app_id = wire[at++];
  record->app_status = wire[at++];

  return at;
}

/* every field of System Status Message lies on the wire at its own offset */
static void lies_system_status_message(const SystemStatusMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->app_id);
  assert(wire[at + 1] == record->app_status);
}

/* what was read of System Status Message is what was written, byte for byte */
static void equal_system_status_message(const SystemStatusMessage *read, const SystemStatusMessage *written) {
  assert(read->app_id == written->app_id);
  assert(read->app_status == written->app_status);
}

/* System Status Message: written and read back, then read and written back */
static void check_system_status_message(void) {
  SystemStatusMessage sent;
  SystemStatusMessage got;
  uint8_t wire[2];
  uint8_t again[2];

  any_system_status_message(&sent);
  assert(encode_system_status_message(&sent, wire, 0) == 2);
  lies_system_status_message(&sent, wire, 0);
  assert(decode_system_status_message(&got, wire, 0) == 2);
  equal_system_status_message(&got, &sent);

  for (size_t i = 0; i < 2; i++) { wire[i] = arbitrary(); }
  assert(decode_system_status_message(&got, wire, 0) == 2);
  assert(encode_system_status_message(&got, again, 0) == 2);
  for (size_t i = 0; i < 2; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Order Message: 121 bytes -------------------------------------------- */

/* Allows the client to submit a new order. */
typedef struct {
  uint8_t client_order_id[20];           /* bytes 0 to 19 */
  uint8_t trader_id[11];                 /* bytes 20 to 30 */
  uint8_t account[10];                   /* bytes 31 to 40 */
  uint8_t clearing_account;              /* byte 41 */
  uint8_t instrument_id[4];              /* bytes 42 to 45 */
  uint8_t mi_fid_flags;                  /* byte 46 */
  uint8_t party_role_qualifiers;         /* byte 47 */
  uint8_t order_type;                    /* byte 48 */
  uint8_t tif;                           /* byte 49 */
  uint8_t expire_date_time[4];           /* bytes 50 to 53 */
  uint8_t side;                          /* byte 54 */
  uint8_t order_qty[4];                  /* bytes 55 to 58 */
  uint8_t display_qty[4];                /* bytes 59 to 62 */
  uint8_t limit_price[8];                /* bytes 63 to 70 */
  uint8_t capacity;                      /* byte 71 */
  uint8_t auto_cancel;                   /* byte 72 */
  uint8_t new_order_order_sub_type;      /* byte 73 */
  uint8_t anonymity;                     /* byte 74 */
  uint8_t stop_price[8];                 /* bytes 75 to 82 */
  uint8_t passive_only_order;            /* byte 83 */
  uint8_t client_id[4];                  /* bytes 84 to 87 */
  uint8_t investment_decision_maker[4];  /* bytes 88 to 91 */
  uint8_t group_id;                      /* byte 92 */
  uint8_t minimum_quantity[4];           /* bytes 93 to 96 */
  uint8_t executing_trader[4];           /* bytes 97 to 100 */
  uint8_t offset[4];                     /* bytes 101 to 104 */
  uint8_t new_order_pegged_exec_inst;    /* byte 105 */
  uint8_t owner_type;                    /* byte 106 */
  uint8_t reserved_14[14];               /* bytes 107 to 120 */
} NewOrderMessage;

/* any New Order Message at all: every byte one the checker chooses */
static void any_new_order_message(NewOrderMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->trader_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->account[i] = arbitrary(); }
  record->clearing_account = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->mi_fid_flags = arbitrary();
  record->party_role_qualifiers = arbitrary();
  record->order_type = arbitrary();
  record->tif = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->expire_date_time[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = arbitrary(); }
  record->capacity = arbitrary();
  record->auto_cancel = arbitrary();
  record->new_order_order_sub_type = arbitrary();
  record->anonymity = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->stop_price[i] = arbitrary(); }
  record->passive_only_order = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_maker[i] = arbitrary(); }
  record->group_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executing_trader[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->offset[i] = arbitrary(); }
  record->new_order_pegged_exec_inst = arbitrary();
  record->owner_type = arbitrary();
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = arbitrary(); }
}

/* New Order Message to the wire: 121 bytes from at, returning where the next byte goes */
static size_t encode_new_order_message(const NewOrderMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->trader_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->clearing_account;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->mi_fid_flags;
  wire[at++] = record->party_role_qualifiers;
  wire[at++] = record->order_type;
  wire[at++] = record->tif;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expire_date_time[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_price[i]; }
  wire[at++] = record->capacity;
  wire[at++] = record->auto_cancel;
  wire[at++] = record->new_order_order_sub_type;
  wire[at++] = record->anonymity;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_price[i]; }
  wire[at++] = record->passive_only_order;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->investment_decision_maker[i]; }
  wire[at++] = record->group_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->minimum_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executing_trader[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->offset[i]; }
  wire[at++] = record->new_order_pegged_exec_inst;
  wire[at++] = record->owner_type;
  for (size_t i = 0; i < 14; i++) { wire[at++] = record->reserved_14[i]; }

  return at;
}

/* New Order Message off the wire: 121 bytes from at, returning where the next byte lies */
static size_t decode_new_order_message(NewOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->trader_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->account[i] = wire[at++]; }
  record->clearing_account = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->mi_fid_flags = wire[at++];
  record->party_role_qualifiers = wire[at++];
  record->order_type = wire[at++];
  record->tif = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->expire_date_time[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = wire[at++]; }
  record->capacity = wire[at++];
  record->auto_cancel = wire[at++];
  record->new_order_order_sub_type = wire[at++];
  record->anonymity = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->stop_price[i] = wire[at++]; }
  record->passive_only_order = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_maker[i] = wire[at++]; }
  record->group_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executing_trader[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->offset[i] = wire[at++]; }
  record->new_order_pegged_exec_inst = wire[at++];
  record->owner_type = wire[at++];
  for (size_t i = 0; i < 14; i++) { record->reserved_14[i] = wire[at++]; }

  return at;
}

/* every field of New Order Message lies on the wire at its own offset */
static void lies_new_order_message(const NewOrderMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 20 + i] == record->trader_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 31 + i] == record->account[i]); }
  assert(wire[at + 41] == record->clearing_account);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->instrument_id[i]); }
  assert(wire[at + 46] == record->mi_fid_flags);
  assert(wire[at + 47] == record->party_role_qualifiers);
  assert(wire[at + 48] == record->order_type);
  assert(wire[at + 49] == record->tif);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->expire_date_time[i]); }
  assert(wire[at + 54] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 55 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 59 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 63 + i] == record->limit_price[i]); }
  assert(wire[at + 71] == record->capacity);
  assert(wire[at + 72] == record->auto_cancel);
  assert(wire[at + 73] == record->new_order_order_sub_type);
  assert(wire[at + 74] == record->anonymity);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 75 + i] == record->stop_price[i]); }
  assert(wire[at + 83] == record->passive_only_order);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 84 + i] == record->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 88 + i] == record->investment_decision_maker[i]); }
  assert(wire[at + 92] == record->group_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 93 + i] == record->minimum_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 97 + i] == record->executing_trader[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 101 + i] == record->offset[i]); }
  assert(wire[at + 105] == record->new_order_pegged_exec_inst);
  assert(wire[at + 106] == record->owner_type);
  for (size_t i = 0; i < 14; i++) { assert(wire[at + 107 + i] == record->reserved_14[i]); }
}

/* what was read of New Order Message is what was written, byte for byte */
static void equal_new_order_message(const NewOrderMessage *read, const NewOrderMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->clearing_account == written->clearing_account);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->mi_fid_flags == written->mi_fid_flags);
  assert(read->party_role_qualifiers == written->party_role_qualifiers);
  assert(read->order_type == written->order_type);
  assert(read->tif == written->tif);
  for (size_t i = 0; i < 4; i++) { assert(read->expire_date_time[i] == written->expire_date_time[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_price[i] == written->limit_price[i]); }
  assert(read->capacity == written->capacity);
  assert(read->auto_cancel == written->auto_cancel);
  assert(read->new_order_order_sub_type == written->new_order_order_sub_type);
  assert(read->anonymity == written->anonymity);
  for (size_t i = 0; i < 8; i++) { assert(read->stop_price[i] == written->stop_price[i]); }
  assert(read->passive_only_order == written->passive_only_order);
  for (size_t i = 0; i < 4; i++) { assert(read->client_id[i] == written->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->investment_decision_maker[i] == written->investment_decision_maker[i]); }
  assert(read->group_id == written->group_id);
  for (size_t i = 0; i < 4; i++) { assert(read->minimum_quantity[i] == written->minimum_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executing_trader[i] == written->executing_trader[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->offset[i] == written->offset[i]); }
  assert(read->new_order_pegged_exec_inst == written->new_order_pegged_exec_inst);
  assert(read->owner_type == written->owner_type);
  for (size_t i = 0; i < 14; i++) { assert(read->reserved_14[i] == written->reserved_14[i]); }
}

/* New Order Message: written and read back, then read and written back */
static void check_new_order_message(void) {
  NewOrderMessage sent;
  NewOrderMessage got;
  uint8_t wire[121];
  uint8_t again[121];

  any_new_order_message(&sent);
  assert(encode_new_order_message(&sent, wire, 0) == 121);
  lies_new_order_message(&sent, wire, 0);
  assert(decode_new_order_message(&got, wire, 0) == 121);
  equal_new_order_message(&got, &sent);

  for (size_t i = 0; i < 121; i++) { wire[i] = arbitrary(); }
  assert(decode_new_order_message(&got, wire, 0) == 121);
  assert(encode_new_order_message(&got, again, 0) == 121);
  for (size_t i = 0; i < 121; i++) { assert(again[i] == wire[i]); }
}

/* ---- New Quote Message: 77 bytes --------------------------------------------- */

/* Allows the client to submit and update a quote. */
typedef struct {
  uint8_t client_order_id[20];           /* bytes 0 to 19 */
  uint8_t trader_id[11];                 /* bytes 20 to 30 */
  uint8_t clearing_account;              /* byte 31 */
  uint8_t instrument_id[4];              /* bytes 32 to 35 */
  uint8_t bid_price[8];                  /* bytes 36 to 43 */
  uint8_t bid_size[4];                   /* bytes 44 to 47 */
  uint8_t ask_price[8];                  /* bytes 48 to 55 */
  uint8_t ask_size[4];                   /* bytes 56 to 59 */
  uint8_t capacity;                      /* byte 60 */
  uint8_t auto_cancel;                   /* byte 61 */
  uint8_t client_id[4];                  /* bytes 62 to 65 */
  uint8_t investment_decision_maker[4];  /* bytes 66 to 69 */
  uint8_t executing_trader[4];           /* bytes 70 to 73 */
  uint8_t mi_fid_flags;                  /* byte 74 */
  uint8_t party_role_qualifiers;         /* byte 75 */
  uint8_t new_quote_pegged_exec_inst;    /* byte 76 */
} NewQuoteMessage;

/* any New Quote Message at all: every byte one the checker chooses */
static void any_new_quote_message(NewQuoteMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->trader_id[i] = arbitrary(); }
  record->clearing_account = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = arbitrary(); }
  record->capacity = arbitrary();
  record->auto_cancel = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_maker[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executing_trader[i] = arbitrary(); }
  record->mi_fid_flags = arbitrary();
  record->party_role_qualifiers = arbitrary();
  record->new_quote_pegged_exec_inst = arbitrary();
}

/* New Quote Message to the wire: 77 bytes from at, returning where the next byte goes */
static size_t encode_new_quote_message(const NewQuoteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->trader_id[i]; }
  wire[at++] = record->clearing_account;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_size[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ask_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->ask_size[i]; }
  wire[at++] = record->capacity;
  wire[at++] = record->auto_cancel;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->investment_decision_maker[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executing_trader[i]; }
  wire[at++] = record->mi_fid_flags;
  wire[at++] = record->party_role_qualifiers;
  wire[at++] = record->new_quote_pegged_exec_inst;

  return at;
}

/* New Quote Message off the wire: 77 bytes from at, returning where the next byte lies */
static size_t decode_new_quote_message(NewQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->trader_id[i] = wire[at++]; }
  record->clearing_account = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_size[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->ask_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->ask_size[i] = wire[at++]; }
  record->capacity = wire[at++];
  record->auto_cancel = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_maker[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executing_trader[i] = wire[at++]; }
  record->mi_fid_flags = wire[at++];
  record->party_role_qualifiers = wire[at++];
  record->new_quote_pegged_exec_inst = wire[at++];

  return at;
}

/* every field of New Quote Message lies on the wire at its own offset */
static void lies_new_quote_message(const NewQuoteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 20 + i] == record->trader_id[i]); }
  assert(wire[at + 31] == record->clearing_account);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 44 + i] == record->bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 48 + i] == record->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 56 + i] == record->ask_size[i]); }
  assert(wire[at + 60] == record->capacity);
  assert(wire[at + 61] == record->auto_cancel);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 66 + i] == record->investment_decision_maker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 70 + i] == record->executing_trader[i]); }
  assert(wire[at + 74] == record->mi_fid_flags);
  assert(wire[at + 75] == record->party_role_qualifiers);
  assert(wire[at + 76] == record->new_quote_pegged_exec_inst);
}

/* what was read of New Quote Message is what was written, byte for byte */
static void equal_new_quote_message(const NewQuoteMessage *read, const NewQuoteMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->trader_id[i] == written->trader_id[i]); }
  assert(read->clearing_account == written->clearing_account);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_size[i] == written->bid_size[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->ask_price[i] == written->ask_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->ask_size[i] == written->ask_size[i]); }
  assert(read->capacity == written->capacity);
  assert(read->auto_cancel == written->auto_cancel);
  for (size_t i = 0; i < 4; i++) { assert(read->client_id[i] == written->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->investment_decision_maker[i] == written->investment_decision_maker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executing_trader[i] == written->executing_trader[i]); }
  assert(read->mi_fid_flags == written->mi_fid_flags);
  assert(read->party_role_qualifiers == written->party_role_qualifiers);
  assert(read->new_quote_pegged_exec_inst == written->new_quote_pegged_exec_inst);
}

/* New Quote Message: written and read back, then read and written back */
static void check_new_quote_message(void) {
  NewQuoteMessage sent;
  NewQuoteMessage got;
  uint8_t wire[77];
  uint8_t again[77];

  any_new_quote_message(&sent);
  assert(encode_new_quote_message(&sent, wire, 0) == 77);
  lies_new_quote_message(&sent, wire, 0);
  assert(decode_new_quote_message(&got, wire, 0) == 77);
  equal_new_quote_message(&got, &sent);

  for (size_t i = 0; i < 77; i++) { wire[i] = arbitrary(); }
  assert(decode_new_quote_message(&got, wire, 0) == 77);
  assert(encode_new_quote_message(&got, again, 0) == 77);
  for (size_t i = 0; i < 77; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Replace Request Message: 112 bytes ------------------------- */

/* Allows the client to cancel or replace a live order. */
typedef struct {
  uint8_t client_order_id[20];           /* bytes 0 to 19 */
  uint8_t original_client_order_id[20];  /* bytes 20 to 39 */
  uint8_t order_id[12];                  /* bytes 40 to 51 */
  uint8_t instrument_id[4];              /* bytes 52 to 55 */
  uint8_t group_id;                      /* byte 56 */
  uint8_t reserved_1;                    /* byte 57 */
  uint8_t expire_date_time[4];           /* bytes 58 to 61 */
  uint8_t order_qty[4];                  /* bytes 62 to 65 */
  uint8_t display_qty[4];                /* bytes 66 to 69 */
  uint8_t limit_price[8];                /* bytes 70 to 77 */
  uint8_t account[10];                   /* bytes 78 to 87 */
  uint8_t second_reserved_1;             /* byte 88 */
  uint8_t side;                          /* byte 89 */
  uint8_t stop_price[8];                 /* bytes 90 to 97 */
  uint8_t passive_only_order;            /* byte 98 */
  uint8_t offset[4];                     /* bytes 99 to 102 */
  uint8_t reserved_5[5];                 /* bytes 103 to 107 */
  uint8_t minimum_quantity[4];           /* bytes 108 to 111 */
} OrderCancelReplaceRequestMessage;

/* any Order Cancel Replace Request Message at all: every byte one the checker chooses */
static void any_order_cancel_replace_request_message(OrderCancelReplaceRequestMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->group_id = arbitrary();
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->expire_date_time[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->account[i] = arbitrary(); }
  record->second_reserved_1 = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->stop_price[i] = arbitrary(); }
  record->passive_only_order = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->offset[i] = arbitrary(); }
  for (size_t i = 0; i < 5; i++) { record->reserved_5[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = arbitrary(); }
}

/* Order Cancel Replace Request Message to the wire: 112 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->original_client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->group_id;
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expire_date_time[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_price[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->account[i]; }
  wire[at++] = record->second_reserved_1;
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->stop_price[i]; }
  wire[at++] = record->passive_only_order;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->offset[i]; }
  for (size_t i = 0; i < 5; i++) { wire[at++] = record->reserved_5[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->minimum_quantity[i]; }

  return at;
}

/* Order Cancel Replace Request Message off the wire: 112 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_replace_request_message(OrderCancelReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->group_id = wire[at++];
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->expire_date_time[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->order_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->account[i] = wire[at++]; }
  record->second_reserved_1 = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->stop_price[i] = wire[at++]; }
  record->passive_only_order = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->offset[i] = wire[at++]; }
  for (size_t i = 0; i < 5; i++) { record->reserved_5[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Replace Request Message lies on the wire at its own offset */
static void lies_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 20 + i] == record->original_client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 40 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->instrument_id[i]); }
  assert(wire[at + 56] == record->group_id);
  assert(wire[at + 57] == record->reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 58 + i] == record->expire_date_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 62 + i] == record->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 66 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->limit_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 78 + i] == record->account[i]); }
  assert(wire[at + 88] == record->second_reserved_1);
  assert(wire[at + 89] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 90 + i] == record->stop_price[i]); }
  assert(wire[at + 98] == record->passive_only_order);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 99 + i] == record->offset[i]); }
  for (size_t i = 0; i < 5; i++) { assert(wire[at + 103 + i] == record->reserved_5[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 108 + i] == record->minimum_quantity[i]); }
}

/* what was read of Order Cancel Replace Request Message is what was written, byte for byte */
static void equal_order_cancel_replace_request_message(const OrderCancelReplaceRequestMessage *read, const OrderCancelReplaceRequestMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->original_client_order_id[i] == written->original_client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->group_id == written->group_id);
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 4; i++) { assert(read->expire_date_time[i] == written->expire_date_time[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->order_qty[i] == written->order_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_price[i] == written->limit_price[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->account[i] == written->account[i]); }
  assert(read->second_reserved_1 == written->second_reserved_1);
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->stop_price[i] == written->stop_price[i]); }
  assert(read->passive_only_order == written->passive_only_order);
  for (size_t i = 0; i < 4; i++) { assert(read->offset[i] == written->offset[i]); }
  for (size_t i = 0; i < 5; i++) { assert(read->reserved_5[i] == written->reserved_5[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->minimum_quantity[i] == written->minimum_quantity[i]); }
}

/* Order Cancel Replace Request Message: written and read back, then read and written back */
static void check_order_cancel_replace_request_message(void) {
  OrderCancelReplaceRequestMessage sent;
  OrderCancelReplaceRequestMessage got;
  uint8_t wire[112];
  uint8_t again[112];

  any_order_cancel_replace_request_message(&sent);
  assert(encode_order_cancel_replace_request_message(&sent, wire, 0) == 112);
  lies_order_cancel_replace_request_message(&sent, wire, 0);
  assert(decode_order_cancel_replace_request_message(&got, wire, 0) == 112);
  equal_order_cancel_replace_request_message(&got, &sent);

  for (size_t i = 0; i < 112; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_replace_request_message(&got, wire, 0) == 112);
  assert(encode_order_cancel_replace_request_message(&got, again, 0) == 112);
  for (size_t i = 0; i < 112; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Request Message: 69 bytes ---------------------------------- */

/* Allows the client to cancel a live order. */
typedef struct {
  uint8_t client_order_id[20];           /* bytes 0 to 19 */
  uint8_t original_client_order_id[20];  /* bytes 20 to 39 */
  uint8_t order_id[12];                  /* bytes 40 to 51 */
  uint8_t instrument_id[4];              /* bytes 52 to 55 */
  uint8_t reserved_1;                    /* byte 56 */
  uint8_t second_reserved_1;             /* byte 57 */
  uint8_t side;                          /* byte 58 */
  uint8_t rfq_id[10];                    /* bytes 59 to 68 */
} OrderCancelRequestMessage;

/* any Order Cancel Request Message at all: every byte one the checker chooses */
static void any_order_cancel_request_message(OrderCancelRequestMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  record->second_reserved_1 = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
}

/* Order Cancel Request Message to the wire: 69 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_request_message(const OrderCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->original_client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->reserved_1;
  wire[at++] = record->second_reserved_1;
  wire[at++] = record->side;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }

  return at;
}

/* Order Cancel Request Message off the wire: 69 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_request_message(OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->original_client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  record->second_reserved_1 = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Request Message lies on the wire at its own offset */
static void lies_order_cancel_request_message(const OrderCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 20 + i] == record->original_client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 40 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 52 + i] == record->instrument_id[i]); }
  assert(wire[at + 56] == record->reserved_1);
  assert(wire[at + 57] == record->second_reserved_1);
  assert(wire[at + 58] == record->side);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 59 + i] == record->rfq_id[i]); }
}

/* what was read of Order Cancel Request Message is what was written, byte for byte */
static void equal_order_cancel_request_message(const OrderCancelRequestMessage *read, const OrderCancelRequestMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->original_client_order_id[i] == written->original_client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->reserved_1 == written->reserved_1);
  assert(read->second_reserved_1 == written->second_reserved_1);
  assert(read->side == written->side);
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
}

/* Order Cancel Request Message: written and read back, then read and written back */
static void check_order_cancel_request_message(void) {
  OrderCancelRequestMessage sent;
  OrderCancelRequestMessage got;
  uint8_t wire[69];
  uint8_t again[69];

  any_order_cancel_request_message(&sent);
  assert(encode_order_cancel_request_message(&sent, wire, 0) == 69);
  lies_order_cancel_request_message(&sent, wire, 0);
  assert(decode_order_cancel_request_message(&got, wire, 0) == 69);
  equal_order_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 69; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_request_message(&got, wire, 0) == 69);
  assert(encode_order_cancel_request_message(&got, again, 0) == 69);
  for (size_t i = 0; i < 69; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel Request Message: 42 bytes ----------------------------- */

/* Allows the client to mass cancel live orders, optionally scoped to an instrument or a segment. */
typedef struct {
  uint8_t client_order_id[20];                       /* bytes 0 to 19 */
  uint8_t mass_cancel_request_type;                  /* byte 20 */
  uint8_t instrument_id[4];                          /* bytes 21 to 24 */
  uint8_t reserved_1;                                /* byte 25 */
  uint8_t group_id;                                  /* byte 26 */
  uint8_t segment[4];                                /* bytes 27 to 30 */
  uint8_t order_mass_cancel_request_order_sub_type;  /* byte 31 */
  uint8_t reserved_10[10];                           /* bytes 32 to 41 */
} OrderMassCancelRequestMessage;

/* any Order Mass Cancel Request Message at all: every byte one the checker chooses */
static void any_order_mass_cancel_request_message(OrderMassCancelRequestMessage *record) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  record->mass_cancel_request_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->reserved_1 = arbitrary();
  record->group_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->segment[i] = arbitrary(); }
  record->order_mass_cancel_request_order_sub_type = arbitrary();
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Order Mass Cancel Request Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  wire[at++] = record->mass_cancel_request_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->reserved_1;
  wire[at++] = record->group_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->segment[i]; }
  wire[at++] = record->order_mass_cancel_request_order_sub_type;
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Order Mass Cancel Request Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_request_message(OrderMassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  record->mass_cancel_request_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->reserved_1 = wire[at++];
  record->group_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->segment[i] = wire[at++]; }
  record->order_mass_cancel_request_order_sub_type = wire[at++];
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Order Mass Cancel Request Message lies on the wire at its own offset */
static void lies_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 0 + i] == record->client_order_id[i]); }
  assert(wire[at + 20] == record->mass_cancel_request_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->instrument_id[i]); }
  assert(wire[at + 25] == record->reserved_1);
  assert(wire[at + 26] == record->group_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 27 + i] == record->segment[i]); }
  assert(wire[at + 31] == record->order_mass_cancel_request_order_sub_type);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 32 + i] == record->reserved_10[i]); }
}

/* what was read of Order Mass Cancel Request Message is what was written, byte for byte */
static void equal_order_mass_cancel_request_message(const OrderMassCancelRequestMessage *read, const OrderMassCancelRequestMessage *written) {
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  assert(read->mass_cancel_request_type == written->mass_cancel_request_type);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->reserved_1 == written->reserved_1);
  assert(read->group_id == written->group_id);
  for (size_t i = 0; i < 4; i++) { assert(read->segment[i] == written->segment[i]); }
  assert(read->order_mass_cancel_request_order_sub_type == written->order_mass_cancel_request_order_sub_type);
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Order Mass Cancel Request Message: written and read back, then read and written back */
static void check_order_mass_cancel_request_message(void) {
  OrderMassCancelRequestMessage sent;
  OrderMassCancelRequestMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_order_mass_cancel_request_message(&sent);
  assert(encode_order_mass_cancel_request_message(&sent, wire, 0) == 42);
  lies_order_mass_cancel_request_message(&sent, wire, 0);
  assert(decode_order_mass_cancel_request_message(&got, wire, 0) == 42);
  equal_order_mass_cancel_request_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_request_message(&got, wire, 0) == 42);
  assert(encode_order_mass_cancel_request_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Transact Time: 8 bytes -------------------------------------------------- */

/* Composite */
typedef struct {
  uint8_t seconds[4];      /* bytes 0 to 3 */
  uint8_t nanoseconds[4];  /* bytes 4 to 7 */
} TransactTime;

/* any Transact Time at all: every byte one the checker chooses */
static void any_transact_time(TransactTime *record) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = arbitrary(); }
}

/* Transact Time to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_transact_time(const TransactTime *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->seconds[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->nanoseconds[i]; }

  return at;
}

/* Transact Time off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_transact_time(TransactTime *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->seconds[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->nanoseconds[i] = wire[at++]; }

  return at;
}

/* every field of Transact Time lies on the wire at its own offset */
static void lies_transact_time(const TransactTime *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->nanoseconds[i]); }
}

/* what was read of Transact Time is what was written, byte for byte */
static void equal_transact_time(const TransactTime *read, const TransactTime *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->seconds[i] == written->seconds[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->nanoseconds[i] == written->nanoseconds[i]); }
}

/* Transact Time: written and read back, then read and written back */
static void check_transact_time(void) {
  TransactTime sent;
  TransactTime got;
  uint8_t wire[8];
  uint8_t again[8];

  any_transact_time(&sent);
  assert(encode_transact_time(&sent, wire, 0) == 8);
  lies_transact_time(&sent, wire, 0);
  assert(decode_transact_time(&got, wire, 0) == 8);
  equal_transact_time(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_transact_time(&got, wire, 0) == 8);
  assert(encode_transact_time(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Execution Report Message: 151 bytes ------------------------------------- */

/* Indicates order accepted, rejected, executed, expired, cancelled, cancel/replaced, restated or suspended, or a trade cancel. */
typedef struct {
  uint8_t app_id;                             /* byte 0 */
  uint8_t sequence_no[4];                     /* bytes 1 to 4 */
  uint8_t execution_id[12];                   /* bytes 5 to 16 */
  uint8_t client_order_id[20];                /* bytes 17 to 36 */
  uint8_t order_id[12];                       /* bytes 37 to 48 */
  uint8_t exec_type;                          /* byte 49 */
  uint8_t execution_report_ref_id[12];        /* bytes 50 to 61 */
  uint8_t execution_report_order_status;      /* byte 62 */
  uint8_t order_reject_code[4];               /* bytes 63 to 66 */
  uint8_t executed_price[8];                  /* bytes 67 to 74 */
  uint8_t executed_qty[4];                    /* bytes 75 to 78 */
  uint8_t leaves_qty[4];                      /* bytes 79 to 82 */
  uint8_t waiver_flags_post_trade_flags;      /* byte 83 */
  uint8_t display_qty[4];                     /* bytes 84 to 87 */
  uint8_t instrument_id[4];                   /* bytes 88 to 91 */
  uint8_t restatement_reason;                 /* byte 92 */
  uint8_t execution_report_pegged_exec_inst;  /* byte 93 */
  uint8_t side;                               /* byte 94 */
  uint8_t owner_type;                         /* byte 95 */
  uint8_t reserved_7[7];                      /* bytes 96 to 102 */
  uint8_t counterparty[11];                   /* bytes 103 to 113 */
  uint8_t trade_liquidity_indicator;          /* byte 114 */
  uint8_t trade_match_id[8];                  /* bytes 115 to 122 */
  TransactTime transact_time;                 /* bytes 123 to 130 */
  uint8_t last_market;                        /* byte 131 */
  uint8_t type_of_trade;                      /* byte 132 */
  uint8_t capacity;                           /* byte 133 */
  uint8_t reserved_1;                         /* byte 134 */
  uint8_t public_order_id[12];                /* bytes 135 to 146 */
  uint8_t minimum_quantity[4];                /* bytes 147 to 150 */
} ExecutionReportMessage;

/* any Execution Report Message at all: every byte one the checker chooses */
static void any_execution_report_message(ExecutionReportMessage *record) {
  record->app_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_no[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->execution_id[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = arbitrary(); }
  record->exec_type = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->execution_report_ref_id[i] = arbitrary(); }
  record->execution_report_order_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->executed_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executed_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = arbitrary(); }
  record->waiver_flags_post_trade_flags = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->restatement_reason = arbitrary();
  record->execution_report_pegged_exec_inst = arbitrary();
  record->side = arbitrary();
  record->owner_type = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->counterparty[i] = arbitrary(); }
  record->trade_liquidity_indicator = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trade_match_id[i] = arbitrary(); }
  any_transact_time(&record->transact_time);
  record->last_market = arbitrary();
  record->type_of_trade = arbitrary();
  record->capacity = arbitrary();
  record->reserved_1 = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->public_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = arbitrary(); }
}

/* Execution Report Message to the wire: 151 bytes from at, returning where the next byte goes */
static size_t encode_execution_report_message(const ExecutionReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->app_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_no[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->execution_id[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->exec_type;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->execution_report_ref_id[i]; }
  wire[at++] = record->execution_report_order_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_reject_code[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_qty[i]; }
  wire[at++] = record->waiver_flags_post_trade_flags;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->restatement_reason;
  wire[at++] = record->execution_report_pegged_exec_inst;
  wire[at++] = record->side;
  wire[at++] = record->owner_type;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->reserved_7[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->counterparty[i]; }
  wire[at++] = record->trade_liquidity_indicator;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_match_id[i]; }
  at = encode_transact_time(&record->transact_time, wire, at);
  wire[at++] = record->last_market;
  wire[at++] = record->type_of_trade;
  wire[at++] = record->capacity;
  wire[at++] = record->reserved_1;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->public_order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->minimum_quantity[i]; }

  return at;
}

/* Execution Report Message off the wire: 151 bytes from at, returning where the next byte lies */
static size_t decode_execution_report_message(ExecutionReportMessage *record, const uint8_t *wire, size_t at) {
  record->app_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_no[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->execution_id[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = wire[at++]; }
  record->exec_type = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->execution_report_ref_id[i] = wire[at++]; }
  record->execution_report_order_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->executed_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executed_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->leaves_qty[i] = wire[at++]; }
  record->waiver_flags_post_trade_flags = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->display_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->restatement_reason = wire[at++];
  record->execution_report_pegged_exec_inst = wire[at++];
  record->side = wire[at++];
  record->owner_type = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->counterparty[i] = wire[at++]; }
  record->trade_liquidity_indicator = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trade_match_id[i] = wire[at++]; }
  at = decode_transact_time(&record->transact_time, wire, at);
  record->last_market = wire[at++];
  record->type_of_trade = wire[at++];
  record->capacity = wire[at++];
  record->reserved_1 = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->public_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->minimum_quantity[i] = wire[at++]; }

  return at;
}

/* every field of Execution Report Message lies on the wire at its own offset */
static void lies_execution_report_message(const ExecutionReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->app_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_no[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 5 + i] == record->execution_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 17 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 37 + i] == record->order_id[i]); }
  assert(wire[at + 49] == record->exec_type);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 50 + i] == record->execution_report_ref_id[i]); }
  assert(wire[at + 62] == record->execution_report_order_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 63 + i] == record->order_reject_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 67 + i] == record->executed_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 75 + i] == record->executed_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 79 + i] == record->leaves_qty[i]); }
  assert(wire[at + 83] == record->waiver_flags_post_trade_flags);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 84 + i] == record->display_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 88 + i] == record->instrument_id[i]); }
  assert(wire[at + 92] == record->restatement_reason);
  assert(wire[at + 93] == record->execution_report_pegged_exec_inst);
  assert(wire[at + 94] == record->side);
  assert(wire[at + 95] == record->owner_type);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 96 + i] == record->reserved_7[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 103 + i] == record->counterparty[i]); }
  assert(wire[at + 114] == record->trade_liquidity_indicator);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 115 + i] == record->trade_match_id[i]); }
  lies_transact_time(&record->transact_time, wire, at + 123);
  assert(wire[at + 131] == record->last_market);
  assert(wire[at + 132] == record->type_of_trade);
  assert(wire[at + 133] == record->capacity);
  assert(wire[at + 134] == record->reserved_1);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 135 + i] == record->public_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 147 + i] == record->minimum_quantity[i]); }
}

/* what was read of Execution Report Message is what was written, byte for byte */
static void equal_execution_report_message(const ExecutionReportMessage *read, const ExecutionReportMessage *written) {
  assert(read->app_id == written->app_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_no[i] == written->sequence_no[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->exec_type == written->exec_type);
  for (size_t i = 0; i < 12; i++) { assert(read->execution_report_ref_id[i] == written->execution_report_ref_id[i]); }
  assert(read->execution_report_order_status == written->execution_report_order_status);
  for (size_t i = 0; i < 4; i++) { assert(read->order_reject_code[i] == written->order_reject_code[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->executed_price[i] == written->executed_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executed_qty[i] == written->executed_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_qty[i] == written->leaves_qty[i]); }
  assert(read->waiver_flags_post_trade_flags == written->waiver_flags_post_trade_flags);
  for (size_t i = 0; i < 4; i++) { assert(read->display_qty[i] == written->display_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->restatement_reason == written->restatement_reason);
  assert(read->execution_report_pegged_exec_inst == written->execution_report_pegged_exec_inst);
  assert(read->side == written->side);
  assert(read->owner_type == written->owner_type);
  for (size_t i = 0; i < 7; i++) { assert(read->reserved_7[i] == written->reserved_7[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->counterparty[i] == written->counterparty[i]); }
  assert(read->trade_liquidity_indicator == written->trade_liquidity_indicator);
  for (size_t i = 0; i < 8; i++) { assert(read->trade_match_id[i] == written->trade_match_id[i]); }
  equal_transact_time(&read->transact_time, &written->transact_time);
  assert(read->last_market == written->last_market);
  assert(read->type_of_trade == written->type_of_trade);
  assert(read->capacity == written->capacity);
  assert(read->reserved_1 == written->reserved_1);
  for (size_t i = 0; i < 12; i++) { assert(read->public_order_id[i] == written->public_order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->minimum_quantity[i] == written->minimum_quantity[i]); }
}

/* Execution Report Message: written and read back, then read and written back */
static void check_execution_report_message(void) {
  ExecutionReportMessage sent;
  ExecutionReportMessage got;
  uint8_t wire[151];
  uint8_t again[151];

  any_execution_report_message(&sent);
  assert(encode_execution_report_message(&sent, wire, 0) == 151);
  lies_execution_report_message(&sent, wire, 0);
  assert(decode_execution_report_message(&got, wire, 0) == 151);
  equal_execution_report_message(&got, &sent);

  for (size_t i = 0; i < 151; i++) { wire[i] = arbitrary(); }
  assert(decode_execution_report_message(&got, wire, 0) == 151);
  assert(encode_execution_report_message(&got, again, 0) == 151);
  for (size_t i = 0; i < 151; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Reject Message: 59 bytes ----------------------------------- */

/* Indicates that an order cancel request or order cancel/replace request has been rejected. */
typedef struct {
  uint8_t app_id;                   /* byte 0 */
  uint8_t sequence_no[4];           /* bytes 1 to 4 */
  uint8_t client_order_id[20];      /* bytes 5 to 24 */
  uint8_t order_id[12];             /* bytes 25 to 36 */
  uint8_t cancel_reject_reason[4];  /* bytes 37 to 40 */
  TransactTime transact_time;       /* bytes 41 to 48 */
  uint8_t rfq_id[10];               /* bytes 49 to 58 */
} OrderCancelRejectMessage;

/* any Order Cancel Reject Message at all: every byte one the checker chooses */
static void any_order_cancel_reject_message(OrderCancelRejectMessage *record) {
  record->app_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_no[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->cancel_reject_reason[i] = arbitrary(); }
  any_transact_time(&record->transact_time);
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
}

/* Order Cancel Reject Message to the wire: 59 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_reject_message(const OrderCancelRejectMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->app_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_no[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->cancel_reject_reason[i]; }
  at = encode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }

  return at;
}

/* Order Cancel Reject Message off the wire: 59 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_reject_message(OrderCancelRejectMessage *record, const uint8_t *wire, size_t at) {
  record->app_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_no[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->cancel_reject_reason[i] = wire[at++]; }
  at = decode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Reject Message lies on the wire at its own offset */
static void lies_order_cancel_reject_message(const OrderCancelRejectMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->app_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_no[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 5 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 25 + i] == record->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->cancel_reject_reason[i]); }
  lies_transact_time(&record->transact_time, wire, at + 41);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 49 + i] == record->rfq_id[i]); }
}

/* what was read of Order Cancel Reject Message is what was written, byte for byte */
static void equal_order_cancel_reject_message(const OrderCancelRejectMessage *read, const OrderCancelRejectMessage *written) {
  assert(read->app_id == written->app_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_no[i] == written->sequence_no[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id[i] == written->order_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->cancel_reject_reason[i] == written->cancel_reject_reason[i]); }
  equal_transact_time(&read->transact_time, &written->transact_time);
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
}

/* Order Cancel Reject Message: written and read back, then read and written back */
static void check_order_cancel_reject_message(void) {
  OrderCancelRejectMessage sent;
  OrderCancelRejectMessage got;
  uint8_t wire[59];
  uint8_t again[59];

  any_order_cancel_reject_message(&sent);
  assert(encode_order_cancel_reject_message(&sent, wire, 0) == 59);
  lies_order_cancel_reject_message(&sent, wire, 0);
  assert(decode_order_cancel_reject_message(&got, wire, 0) == 59);
  equal_order_cancel_reject_message(&got, &sent);

  for (size_t i = 0; i < 59; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_reject_message(&got, wire, 0) == 59);
  assert(encode_order_cancel_reject_message(&got, again, 0) == 59);
  for (size_t i = 0; i < 59; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Mass Cancel Report Message: 52 bytes ------------------------------ */

/* Indicates that a mass order cancel request was accepted or rejected. */
typedef struct {
  uint8_t app_id;                        /* byte 0 */
  uint8_t sequence_no[4];                /* bytes 1 to 4 */
  uint8_t client_order_id[20];           /* bytes 5 to 24 */
  uint8_t mass_cancel_response;          /* byte 25 */
  uint8_t mass_cancel_reject_reason[4];  /* bytes 26 to 29 */
  uint8_t reserved_4[4];                 /* bytes 30 to 33 */
  TransactTime transact_time;            /* bytes 34 to 41 */
  uint8_t reserved_10[10];               /* bytes 42 to 51 */
} OrderMassCancelReportMessage;

/* any Order Mass Cancel Report Message at all: every byte one the checker chooses */
static void any_order_mass_cancel_report_message(OrderMassCancelReportMessage *record) {
  record->app_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_no[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  record->mass_cancel_response = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->mass_cancel_reject_reason[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = arbitrary(); }
  any_transact_time(&record->transact_time);
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Order Mass Cancel Report Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_order_mass_cancel_report_message(const OrderMassCancelReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->app_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_no[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  wire[at++] = record->mass_cancel_response;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->mass_cancel_reject_reason[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reserved_4[i]; }
  at = encode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Order Mass Cancel Report Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_order_mass_cancel_report_message(OrderMassCancelReportMessage *record, const uint8_t *wire, size_t at) {
  record->app_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_no[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  record->mass_cancel_response = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->mass_cancel_reject_reason[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reserved_4[i] = wire[at++]; }
  at = decode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Order Mass Cancel Report Message lies on the wire at its own offset */
static void lies_order_mass_cancel_report_message(const OrderMassCancelReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->app_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_no[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 5 + i] == record->client_order_id[i]); }
  assert(wire[at + 25] == record->mass_cancel_response);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->mass_cancel_reject_reason[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->reserved_4[i]); }
  lies_transact_time(&record->transact_time, wire, at + 34);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 42 + i] == record->reserved_10[i]); }
}

/* what was read of Order Mass Cancel Report Message is what was written, byte for byte */
static void equal_order_mass_cancel_report_message(const OrderMassCancelReportMessage *read, const OrderMassCancelReportMessage *written) {
  assert(read->app_id == written->app_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_no[i] == written->sequence_no[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  assert(read->mass_cancel_response == written->mass_cancel_response);
  for (size_t i = 0; i < 4; i++) { assert(read->mass_cancel_reject_reason[i] == written->mass_cancel_reject_reason[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reserved_4[i] == written->reserved_4[i]); }
  equal_transact_time(&read->transact_time, &written->transact_time);
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Order Mass Cancel Report Message: written and read back, then read and written back */
static void check_order_mass_cancel_report_message(void) {
  OrderMassCancelReportMessage sent;
  OrderMassCancelReportMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_order_mass_cancel_report_message(&sent);
  assert(encode_order_mass_cancel_report_message(&sent, wire, 0) == 52);
  lies_order_mass_cancel_report_message(&sent, wire, 0);
  assert(decode_order_mass_cancel_report_message(&got, wire, 0) == 52);
  equal_order_mass_cancel_report_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_order_mass_cancel_report_message(&got, wire, 0) == 52);
  assert(encode_order_mass_cancel_report_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Request Message: 180 bytes ---------------------------------------- */

/* Carries a Request For Quote. Sent by the Requester to submit an RFQ, and by the server to deliver it to the Market Maker. */
typedef struct {
  uint8_t partition_id;                  /* byte 0 */
  uint8_t sequence_number[4];            /* bytes 1 to 4 */
  uint8_t quote_req_id[10];              /* bytes 5 to 14 */
  uint8_t order_book;                    /* byte 15 */
  uint8_t private_quote;                 /* byte 16 */
  uint8_t instrument_id[4];              /* bytes 17 to 20 */
  uint8_t side;                          /* byte 21 */
  uint8_t order_quantity[4];             /* bytes 22 to 25 */
  uint8_t expire_time[4];                /* bytes 26 to 29 */
  uint8_t market_makers[60];             /* bytes 30 to 89 */
  uint8_t contra_trader[11];             /* bytes 90 to 100 */
  uint8_t contra_firm[11];               /* bytes 101 to 111 */
  uint8_t rfq_id[10];                    /* bytes 112 to 121 */
  uint8_t client_id[4];                  /* bytes 122 to 125 */
  uint8_t investment_decision_maker[4];  /* bytes 126 to 129 */
  uint8_t executing_trader[4];           /* bytes 130 to 133 */
  uint8_t mi_fid_flags;                  /* byte 134 */
  uint8_t party_role_qualifiers;         /* byte 135 */
  uint8_t quote_request_type;            /* byte 136 */
  uint8_t price[8];                      /* bytes 137 to 144 */
  uint8_t rfq_execution_delay;           /* byte 145 */
  uint8_t rfq_min_quotes;                /* byte 146 */
  uint8_t account_type;                  /* byte 147 */
  uint8_t order_capacity;                /* byte 148 */
  uint8_t rfq_disclose_side;             /* byte 149 */
  uint8_t expire_time_milliseconds[4];   /* bytes 150 to 153 */
  uint8_t auto_rfq_exec_strategy;        /* byte 154 */
  uint8_t num_of_competitors;            /* byte 155 */
  uint8_t market_maker_rank;             /* byte 156 */
  uint8_t reserved_23[23];               /* bytes 157 to 179 */
} QuoteRequestMessage;

/* any Quote Request Message at all: every byte one the checker chooses */
static void any_quote_request_message(QuoteRequestMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->quote_req_id[i] = arbitrary(); }
  record->order_book = arbitrary();
  record->private_quote = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expire_time[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->market_makers[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->contra_trader[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->contra_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_maker[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executing_trader[i] = arbitrary(); }
  record->mi_fid_flags = arbitrary();
  record->party_role_qualifiers = arbitrary();
  record->quote_request_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->rfq_execution_delay = arbitrary();
  record->rfq_min_quotes = arbitrary();
  record->account_type = arbitrary();
  record->order_capacity = arbitrary();
  record->rfq_disclose_side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->expire_time_milliseconds[i] = arbitrary(); }
  record->auto_rfq_exec_strategy = arbitrary();
  record->num_of_competitors = arbitrary();
  record->market_maker_rank = arbitrary();
  for (size_t i = 0; i < 23; i++) { record->reserved_23[i] = arbitrary(); }
}

/* Quote Request Message to the wire: 180 bytes from at, returning where the next byte goes */
static size_t encode_quote_request_message(const QuoteRequestMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->quote_req_id[i]; }
  wire[at++] = record->order_book;
  wire[at++] = record->private_quote;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expire_time[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->market_makers[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->contra_trader[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->contra_firm[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->investment_decision_maker[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executing_trader[i]; }
  wire[at++] = record->mi_fid_flags;
  wire[at++] = record->party_role_qualifiers;
  wire[at++] = record->quote_request_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->rfq_execution_delay;
  wire[at++] = record->rfq_min_quotes;
  wire[at++] = record->account_type;
  wire[at++] = record->order_capacity;
  wire[at++] = record->rfq_disclose_side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expire_time_milliseconds[i]; }
  wire[at++] = record->auto_rfq_exec_strategy;
  wire[at++] = record->num_of_competitors;
  wire[at++] = record->market_maker_rank;
  for (size_t i = 0; i < 23; i++) { wire[at++] = record->reserved_23[i]; }

  return at;
}

/* Quote Request Message off the wire: 180 bytes from at, returning where the next byte lies */
static size_t decode_quote_request_message(QuoteRequestMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->quote_req_id[i] = wire[at++]; }
  record->order_book = wire[at++];
  record->private_quote = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expire_time[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->market_makers[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->contra_trader[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->contra_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_maker[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executing_trader[i] = wire[at++]; }
  record->mi_fid_flags = wire[at++];
  record->party_role_qualifiers = wire[at++];
  record->quote_request_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->rfq_execution_delay = wire[at++];
  record->rfq_min_quotes = wire[at++];
  record->account_type = wire[at++];
  record->order_capacity = wire[at++];
  record->rfq_disclose_side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->expire_time_milliseconds[i] = wire[at++]; }
  record->auto_rfq_exec_strategy = wire[at++];
  record->num_of_competitors = wire[at++];
  record->market_maker_rank = wire[at++];
  for (size_t i = 0; i < 23; i++) { record->reserved_23[i] = wire[at++]; }

  return at;
}

/* every field of Quote Request Message lies on the wire at its own offset */
static void lies_quote_request_message(const QuoteRequestMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 5 + i] == record->quote_req_id[i]); }
  assert(wire[at + 15] == record->order_book);
  assert(wire[at + 16] == record->private_quote);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->instrument_id[i]); }
  assert(wire[at + 21] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 22 + i] == record->order_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->expire_time[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 30 + i] == record->market_makers[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 90 + i] == record->contra_trader[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 101 + i] == record->contra_firm[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 112 + i] == record->rfq_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 122 + i] == record->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 126 + i] == record->investment_decision_maker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 130 + i] == record->executing_trader[i]); }
  assert(wire[at + 134] == record->mi_fid_flags);
  assert(wire[at + 135] == record->party_role_qualifiers);
  assert(wire[at + 136] == record->quote_request_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 137 + i] == record->price[i]); }
  assert(wire[at + 145] == record->rfq_execution_delay);
  assert(wire[at + 146] == record->rfq_min_quotes);
  assert(wire[at + 147] == record->account_type);
  assert(wire[at + 148] == record->order_capacity);
  assert(wire[at + 149] == record->rfq_disclose_side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 150 + i] == record->expire_time_milliseconds[i]); }
  assert(wire[at + 154] == record->auto_rfq_exec_strategy);
  assert(wire[at + 155] == record->num_of_competitors);
  assert(wire[at + 156] == record->market_maker_rank);
  for (size_t i = 0; i < 23; i++) { assert(wire[at + 157 + i] == record->reserved_23[i]); }
}

/* what was read of Quote Request Message is what was written, byte for byte */
static void equal_quote_request_message(const QuoteRequestMessage *read, const QuoteRequestMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->quote_req_id[i] == written->quote_req_id[i]); }
  assert(read->order_book == written->order_book);
  assert(read->private_quote == written->private_quote);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_quantity[i] == written->order_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->market_makers[i] == written->market_makers[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->contra_trader[i] == written->contra_trader[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->contra_firm[i] == written->contra_firm[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->client_id[i] == written->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->investment_decision_maker[i] == written->investment_decision_maker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executing_trader[i] == written->executing_trader[i]); }
  assert(read->mi_fid_flags == written->mi_fid_flags);
  assert(read->party_role_qualifiers == written->party_role_qualifiers);
  assert(read->quote_request_type == written->quote_request_type);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->rfq_execution_delay == written->rfq_execution_delay);
  assert(read->rfq_min_quotes == written->rfq_min_quotes);
  assert(read->account_type == written->account_type);
  assert(read->order_capacity == written->order_capacity);
  assert(read->rfq_disclose_side == written->rfq_disclose_side);
  for (size_t i = 0; i < 4; i++) { assert(read->expire_time_milliseconds[i] == written->expire_time_milliseconds[i]); }
  assert(read->auto_rfq_exec_strategy == written->auto_rfq_exec_strategy);
  assert(read->num_of_competitors == written->num_of_competitors);
  assert(read->market_maker_rank == written->market_maker_rank);
  for (size_t i = 0; i < 23; i++) { assert(read->reserved_23[i] == written->reserved_23[i]); }
}

/* Quote Request Message: written and read back, then read and written back */
static void check_quote_request_message(void) {
  QuoteRequestMessage sent;
  QuoteRequestMessage got;
  uint8_t wire[180];
  uint8_t again[180];

  any_quote_request_message(&sent);
  assert(encode_quote_request_message(&sent, wire, 0) == 180);
  lies_quote_request_message(&sent, wire, 0);
  assert(decode_quote_request_message(&got, wire, 0) == 180);
  equal_quote_request_message(&got, &sent);

  for (size_t i = 0; i < 180; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_request_message(&got, wire, 0) == 180);
  assert(encode_quote_request_message(&got, again, 0) == 180);
  for (size_t i = 0; i < 180; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Status Report Message: 143 bytes ---------------------------------- */

/* Allows the server to communicate the status of the RFQ to the Requester. */
typedef struct {
  uint8_t partition_id;                 /* byte 0 */
  uint8_t sequence_number[4];           /* bytes 1 to 4 */
  uint8_t quote_msg_id[20];             /* bytes 5 to 24 */
  uint8_t quote_req_id[10];             /* bytes 25 to 34 */
  uint8_t quote_status;                 /* byte 35 */
  uint8_t reject_code[4];               /* bytes 36 to 39 */
  uint8_t order_book;                   /* byte 40 */
  uint8_t market_makers[60];            /* bytes 41 to 100 */
  uint8_t rfq_id[10];                   /* bytes 101 to 110 */
  uint8_t expire_time[4];               /* bytes 111 to 114 */
  uint8_t bid_id[12];                   /* bytes 115 to 126 */
  uint8_t offer_id[12];                 /* bytes 127 to 138 */
  uint8_t expire_time_milliseconds[4];  /* bytes 139 to 142 */
} QuoteStatusReportMessage;

/* any Quote Status Report Message at all: every byte one the checker chooses */
static void any_quote_status_report_message(QuoteStatusReportMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quote_msg_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->quote_req_id[i] = arbitrary(); }
  record->quote_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  record->order_book = arbitrary();
  for (size_t i = 0; i < 60; i++) { record->market_makers[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expire_time[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->bid_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->offer_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->expire_time_milliseconds[i] = arbitrary(); }
}

/* Quote Status Report Message to the wire: 143 bytes from at, returning where the next byte goes */
static size_t encode_quote_status_report_message(const QuoteStatusReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quote_msg_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->quote_req_id[i]; }
  wire[at++] = record->quote_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  wire[at++] = record->order_book;
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->market_makers[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expire_time[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->bid_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->offer_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expire_time_milliseconds[i]; }

  return at;
}

/* Quote Status Report Message off the wire: 143 bytes from at, returning where the next byte lies */
static size_t decode_quote_status_report_message(QuoteStatusReportMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quote_msg_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->quote_req_id[i] = wire[at++]; }
  record->quote_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  record->order_book = wire[at++];
  for (size_t i = 0; i < 60; i++) { record->market_makers[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expire_time[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->bid_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->offer_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->expire_time_milliseconds[i] = wire[at++]; }

  return at;
}

/* every field of Quote Status Report Message lies on the wire at its own offset */
static void lies_quote_status_report_message(const QuoteStatusReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 5 + i] == record->quote_msg_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 25 + i] == record->quote_req_id[i]); }
  assert(wire[at + 35] == record->quote_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->reject_code[i]); }
  assert(wire[at + 40] == record->order_book);
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 41 + i] == record->market_makers[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 101 + i] == record->rfq_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 111 + i] == record->expire_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 115 + i] == record->bid_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 127 + i] == record->offer_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 139 + i] == record->expire_time_milliseconds[i]); }
}

/* what was read of Quote Status Report Message is what was written, byte for byte */
static void equal_quote_status_report_message(const QuoteStatusReportMessage *read, const QuoteStatusReportMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quote_msg_id[i] == written->quote_msg_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->quote_req_id[i] == written->quote_req_id[i]); }
  assert(read->quote_status == written->quote_status);
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  assert(read->order_book == written->order_book);
  for (size_t i = 0; i < 60; i++) { assert(read->market_makers[i] == written->market_makers[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->bid_id[i] == written->bid_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->offer_id[i] == written->offer_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->expire_time_milliseconds[i] == written->expire_time_milliseconds[i]); }
}

/* Quote Status Report Message: written and read back, then read and written back */
static void check_quote_status_report_message(void) {
  QuoteStatusReportMessage sent;
  QuoteStatusReportMessage got;
  uint8_t wire[143];
  uint8_t again[143];

  any_quote_status_report_message(&sent);
  assert(encode_quote_status_report_message(&sent, wire, 0) == 143);
  lies_quote_status_report_message(&sent, wire, 0);
  assert(decode_quote_status_report_message(&got, wire, 0) == 143);
  equal_quote_status_report_message(&got, &sent);

  for (size_t i = 0; i < 143; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_status_report_message(&got, wire, 0) == 143);
  assert(encode_quote_status_report_message(&got, again, 0) == 143);
  for (size_t i = 0; i < 143; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Request Reject Message: 110 bytes --------------------------------- */

/* Rejects an RFQ. Sent by the Market Maker to reject, and by the server to reject or to relay a Market Maker rejection. */
typedef struct {
  uint8_t partition_id;        /* byte 0 */
  uint8_t sequence_number[4];  /* bytes 1 to 4 */
  uint8_t quote_req_id[10];    /* bytes 5 to 14 */
  uint8_t reject_code[4];      /* bytes 15 to 18 */
  uint8_t order_book;          /* byte 19 */
  uint8_t instrument_id[4];    /* bytes 20 to 23 */
  uint8_t side;                /* byte 24 */
  uint8_t order_quantity[4];   /* bytes 25 to 28 */
  uint8_t market_makers[60];   /* bytes 29 to 88 */
  uint8_t contra_trader[11];   /* bytes 89 to 99 */
  uint8_t rfq_id[10];          /* bytes 100 to 109 */
} QuoteRequestRejectMessage;

/* any Quote Request Reject Message at all: every byte one the checker chooses */
static void any_quote_request_reject_message(QuoteRequestRejectMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->quote_req_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  record->order_book = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 60; i++) { record->market_makers[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->contra_trader[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
}

/* Quote Request Reject Message to the wire: 110 bytes from at, returning where the next byte goes */
static size_t encode_quote_request_reject_message(const QuoteRequestRejectMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->quote_req_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  wire[at++] = record->order_book;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_quantity[i]; }
  for (size_t i = 0; i < 60; i++) { wire[at++] = record->market_makers[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->contra_trader[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }

  return at;
}

/* Quote Request Reject Message off the wire: 110 bytes from at, returning where the next byte lies */
static size_t decode_quote_request_reject_message(QuoteRequestRejectMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->quote_req_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  record->order_book = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 60; i++) { record->market_makers[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->contra_trader[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }

  return at;
}

/* every field of Quote Request Reject Message lies on the wire at its own offset */
static void lies_quote_request_reject_message(const QuoteRequestRejectMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 5 + i] == record->quote_req_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 15 + i] == record->reject_code[i]); }
  assert(wire[at + 19] == record->order_book);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 20 + i] == record->instrument_id[i]); }
  assert(wire[at + 24] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->order_quantity[i]); }
  for (size_t i = 0; i < 60; i++) { assert(wire[at + 29 + i] == record->market_makers[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 89 + i] == record->contra_trader[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 100 + i] == record->rfq_id[i]); }
}

/* what was read of Quote Request Reject Message is what was written, byte for byte */
static void equal_quote_request_reject_message(const QuoteRequestRejectMessage *read, const QuoteRequestRejectMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->quote_req_id[i] == written->quote_req_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  assert(read->order_book == written->order_book);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_quantity[i] == written->order_quantity[i]); }
  for (size_t i = 0; i < 60; i++) { assert(read->market_makers[i] == written->market_makers[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->contra_trader[i] == written->contra_trader[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
}

/* Quote Request Reject Message: written and read back, then read and written back */
static void check_quote_request_reject_message(void) {
  QuoteRequestRejectMessage sent;
  QuoteRequestRejectMessage got;
  uint8_t wire[110];
  uint8_t again[110];

  any_quote_request_reject_message(&sent);
  assert(encode_quote_request_reject_message(&sent, wire, 0) == 110);
  lies_quote_request_reject_message(&sent, wire, 0);
  assert(decode_quote_request_reject_message(&got, wire, 0) == 110);
  equal_quote_request_reject_message(&got, &sent);

  for (size_t i = 0; i < 110; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_request_reject_message(&got, wire, 0) == 110);
  assert(encode_quote_request_reject_message(&got, again, 0) == 110);
  for (size_t i = 0; i < 110; i++) { assert(again[i] == wire[i]); }
}

/* ---- Rfq Quote Message: 142 bytes -------------------------------------------- */

/* Carries an RFQ Quote. Sent by the Market Maker to accept an RFQ, and by the server to deliver the quote to the Requester. */
typedef struct {
  uint8_t partition_id;                  /* byte 0 */
  uint8_t sequence_number[4];            /* bytes 1 to 4 */
  uint8_t quote_msg_id[20];              /* bytes 5 to 24 */
  uint8_t rfq_id[10];                    /* bytes 25 to 34 */
  uint8_t instrument_id[4];              /* bytes 35 to 38 */
  uint8_t bid_price[8];                  /* bytes 39 to 46 */
  uint8_t bid_quantity[4];               /* bytes 47 to 50 */
  uint8_t offer_price[8];                /* bytes 51 to 58 */
  uint8_t offer_quantity[4];             /* bytes 59 to 62 */
  uint8_t auto_cancel;                   /* byte 63 */
  uint8_t market_maker[11];              /* bytes 64 to 74 */
  uint8_t market_maker_firm[11];         /* bytes 75 to 85 */
  uint8_t bid_id[12];                    /* bytes 86 to 97 */
  uint8_t offer_id[12];                  /* bytes 98 to 109 */
  uint8_t capacity;                      /* byte 110 */
  uint8_t clearing_account;              /* byte 111 */
  uint8_t client_id[4];                  /* bytes 112 to 115 */
  uint8_t investment_decision_maker[4];  /* bytes 116 to 119 */
  uint8_t executing_trader[4];           /* bytes 120 to 123 */
  uint8_t mi_fid_flags;                  /* byte 124 */
  uint8_t party_role_qualifiers;         /* byte 125 */
  uint8_t reserved_16[16];               /* bytes 126 to 141 */
} RfqQuoteMessage;

/* any Rfq Quote Message at all: every byte one the checker chooses */
static void any_rfq_quote_message(RfqQuoteMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quote_msg_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->bid_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->offer_price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->offer_quantity[i] = arbitrary(); }
  record->auto_cancel = arbitrary();
  for (size_t i = 0; i < 11; i++) { record->market_maker[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->market_maker_firm[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->bid_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->offer_id[i] = arbitrary(); }
  record->capacity = arbitrary();
  record->clearing_account = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_maker[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->executing_trader[i] = arbitrary(); }
  record->mi_fid_flags = arbitrary();
  record->party_role_qualifiers = arbitrary();
  for (size_t i = 0; i < 16; i++) { record->reserved_16[i] = arbitrary(); }
}

/* Rfq Quote Message to the wire: 142 bytes from at, returning where the next byte goes */
static size_t encode_rfq_quote_message(const RfqQuoteMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quote_msg_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bid_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->bid_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->offer_price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->offer_quantity[i]; }
  wire[at++] = record->auto_cancel;
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->market_maker[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->market_maker_firm[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->bid_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->offer_id[i]; }
  wire[at++] = record->capacity;
  wire[at++] = record->clearing_account;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->investment_decision_maker[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executing_trader[i]; }
  wire[at++] = record->mi_fid_flags;
  wire[at++] = record->party_role_qualifiers;
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->reserved_16[i]; }

  return at;
}

/* Rfq Quote Message off the wire: 142 bytes from at, returning where the next byte lies */
static size_t decode_rfq_quote_message(RfqQuoteMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quote_msg_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bid_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->bid_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->offer_price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->offer_quantity[i] = wire[at++]; }
  record->auto_cancel = wire[at++];
  for (size_t i = 0; i < 11; i++) { record->market_maker[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->market_maker_firm[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->bid_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->offer_id[i] = wire[at++]; }
  record->capacity = wire[at++];
  record->clearing_account = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->client_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->investment_decision_maker[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->executing_trader[i] = wire[at++]; }
  record->mi_fid_flags = wire[at++];
  record->party_role_qualifiers = wire[at++];
  for (size_t i = 0; i < 16; i++) { record->reserved_16[i] = wire[at++]; }

  return at;
}

/* every field of Rfq Quote Message lies on the wire at its own offset */
static void lies_rfq_quote_message(const RfqQuoteMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 5 + i] == record->quote_msg_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 25 + i] == record->rfq_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 39 + i] == record->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 47 + i] == record->bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 51 + i] == record->offer_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 59 + i] == record->offer_quantity[i]); }
  assert(wire[at + 63] == record->auto_cancel);
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 64 + i] == record->market_maker[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 75 + i] == record->market_maker_firm[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 86 + i] == record->bid_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 98 + i] == record->offer_id[i]); }
  assert(wire[at + 110] == record->capacity);
  assert(wire[at + 111] == record->clearing_account);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 112 + i] == record->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 116 + i] == record->investment_decision_maker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 120 + i] == record->executing_trader[i]); }
  assert(wire[at + 124] == record->mi_fid_flags);
  assert(wire[at + 125] == record->party_role_qualifiers);
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 126 + i] == record->reserved_16[i]); }
}

/* what was read of Rfq Quote Message is what was written, byte for byte */
static void equal_rfq_quote_message(const RfqQuoteMessage *read, const RfqQuoteMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quote_msg_id[i] == written->quote_msg_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bid_price[i] == written->bid_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->bid_quantity[i] == written->bid_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->offer_price[i] == written->offer_price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->offer_quantity[i] == written->offer_quantity[i]); }
  assert(read->auto_cancel == written->auto_cancel);
  for (size_t i = 0; i < 11; i++) { assert(read->market_maker[i] == written->market_maker[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->market_maker_firm[i] == written->market_maker_firm[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->bid_id[i] == written->bid_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->offer_id[i] == written->offer_id[i]); }
  assert(read->capacity == written->capacity);
  assert(read->clearing_account == written->clearing_account);
  for (size_t i = 0; i < 4; i++) { assert(read->client_id[i] == written->client_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->investment_decision_maker[i] == written->investment_decision_maker[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->executing_trader[i] == written->executing_trader[i]); }
  assert(read->mi_fid_flags == written->mi_fid_flags);
  assert(read->party_role_qualifiers == written->party_role_qualifiers);
  for (size_t i = 0; i < 16; i++) { assert(read->reserved_16[i] == written->reserved_16[i]); }
}

/* Rfq Quote Message: written and read back, then read and written back */
static void check_rfq_quote_message(void) {
  RfqQuoteMessage sent;
  RfqQuoteMessage got;
  uint8_t wire[142];
  uint8_t again[142];

  any_rfq_quote_message(&sent);
  assert(encode_rfq_quote_message(&sent, wire, 0) == 142);
  lies_rfq_quote_message(&sent, wire, 0);
  assert(decode_rfq_quote_message(&got, wire, 0) == 142);
  equal_rfq_quote_message(&got, &sent);

  for (size_t i = 0; i < 142; i++) { wire[i] = arbitrary(); }
  assert(decode_rfq_quote_message(&got, wire, 0) == 142);
  assert(encode_rfq_quote_message(&got, again, 0) == 142);
  for (size_t i = 0; i < 142; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Ack Message: 65 bytes --------------------------------------------- */

/* Allows the server to acknowledge a new or modified RFQ Quote to the Market Maker. */
typedef struct {
  uint8_t partition_id;        /* byte 0 */
  uint8_t sequence_number[4];  /* bytes 1 to 4 */
  uint8_t quote_msg_id[20];    /* bytes 5 to 24 */
  uint8_t rfq_id[10];          /* bytes 25 to 34 */
  uint8_t bid_id[12];          /* bytes 35 to 46 */
  uint8_t offer_id[12];        /* bytes 47 to 58 */
  uint8_t quote_ack_status;    /* byte 59 */
  uint8_t reject_code[4];      /* bytes 60 to 63 */
  uint8_t order_book;          /* byte 64 */
} QuoteAckMessage;

/* any Quote Ack Message at all: every byte one the checker chooses */
static void any_quote_ack_message(QuoteAckMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quote_msg_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->bid_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->offer_id[i] = arbitrary(); }
  record->quote_ack_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  record->order_book = arbitrary();
}

/* Quote Ack Message to the wire: 65 bytes from at, returning where the next byte goes */
static size_t encode_quote_ack_message(const QuoteAckMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quote_msg_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->bid_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->offer_id[i]; }
  wire[at++] = record->quote_ack_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  wire[at++] = record->order_book;

  return at;
}

/* Quote Ack Message off the wire: 65 bytes from at, returning where the next byte lies */
static size_t decode_quote_ack_message(QuoteAckMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quote_msg_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->bid_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->offer_id[i] = wire[at++]; }
  record->quote_ack_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  record->order_book = wire[at++];

  return at;
}

/* every field of Quote Ack Message lies on the wire at its own offset */
static void lies_quote_ack_message(const QuoteAckMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 5 + i] == record->quote_msg_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 25 + i] == record->rfq_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 35 + i] == record->bid_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 47 + i] == record->offer_id[i]); }
  assert(wire[at + 59] == record->quote_ack_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 60 + i] == record->reject_code[i]); }
  assert(wire[at + 64] == record->order_book);
}

/* what was read of Quote Ack Message is what was written, byte for byte */
static void equal_quote_ack_message(const QuoteAckMessage *read, const QuoteAckMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quote_msg_id[i] == written->quote_msg_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->bid_id[i] == written->bid_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->offer_id[i] == written->offer_id[i]); }
  assert(read->quote_ack_status == written->quote_ack_status);
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  assert(read->order_book == written->order_book);
}

/* Quote Ack Message: written and read back, then read and written back */
static void check_quote_ack_message(void) {
  QuoteAckMessage sent;
  QuoteAckMessage got;
  uint8_t wire[65];
  uint8_t again[65];

  any_quote_ack_message(&sent);
  assert(encode_quote_ack_message(&sent, wire, 0) == 65);
  lies_quote_ack_message(&sent, wire, 0);
  assert(decode_quote_ack_message(&got, wire, 0) == 65);
  equal_quote_ack_message(&got, &sent);

  for (size_t i = 0; i < 65; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_ack_message(&got, wire, 0) == 65);
  assert(encode_quote_ack_message(&got, again, 0) == 65);
  for (size_t i = 0; i < 65; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Response Message: 88 bytes ---------------------------------------- */

/* Carries an RFQ response. Sent by the Requester to execute or cancel an RFQ Quote, and by the server to report quote and RFQ status. */
typedef struct {
  uint8_t partition_id;        /* byte 0 */
  uint8_t sequence_number[4];  /* bytes 1 to 4 */
  uint8_t quote_msg_id[20];    /* bytes 5 to 24 */
  uint8_t rfq_id[10];          /* bytes 25 to 34 */
  uint8_t quote_resp_type;     /* byte 35 */
  uint8_t instrument_id[4];    /* bytes 36 to 39 */
  uint8_t side;                /* byte 40 */
  uint8_t order_quantity[4];   /* bytes 41 to 44 */
  uint8_t limit_price[8];      /* bytes 45 to 52 */
  uint8_t order_book;          /* byte 53 */
  uint8_t bid_id[12];          /* bytes 54 to 65 */
  uint8_t offer_id[12];        /* bytes 66 to 77 */
  uint8_t capacity;            /* byte 78 */
  uint8_t clearing_account;    /* byte 79 */
  uint8_t reserved_8[8];       /* bytes 80 to 87 */
} QuoteResponseMessage;

/* any Quote Response Message at all: every byte one the checker chooses */
static void any_quote_response_message(QuoteResponseMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->quote_msg_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
  record->quote_resp_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = arbitrary(); }
  record->order_book = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->bid_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->offer_id[i] = arbitrary(); }
  record->capacity = arbitrary();
  record->clearing_account = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
}

/* Quote Response Message to the wire: 88 bytes from at, returning where the next byte goes */
static size_t encode_quote_response_message(const QuoteResponseMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->quote_msg_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }
  wire[at++] = record->quote_resp_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->limit_price[i]; }
  wire[at++] = record->order_book;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->bid_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->offer_id[i]; }
  wire[at++] = record->capacity;
  wire[at++] = record->clearing_account;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }

  return at;
}

/* Quote Response Message off the wire: 88 bytes from at, returning where the next byte lies */
static size_t decode_quote_response_message(QuoteResponseMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->quote_msg_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }
  record->quote_resp_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->order_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->limit_price[i] = wire[at++]; }
  record->order_book = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->bid_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->offer_id[i] = wire[at++]; }
  record->capacity = wire[at++];
  record->clearing_account = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Quote Response Message lies on the wire at its own offset */
static void lies_quote_response_message(const QuoteResponseMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 5 + i] == record->quote_msg_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 25 + i] == record->rfq_id[i]); }
  assert(wire[at + 35] == record->quote_resp_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->instrument_id[i]); }
  assert(wire[at + 40] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 41 + i] == record->order_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 45 + i] == record->limit_price[i]); }
  assert(wire[at + 53] == record->order_book);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 54 + i] == record->bid_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 66 + i] == record->offer_id[i]); }
  assert(wire[at + 78] == record->capacity);
  assert(wire[at + 79] == record->clearing_account);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 80 + i] == record->reserved_8[i]); }
}

/* what was read of Quote Response Message is what was written, byte for byte */
static void equal_quote_response_message(const QuoteResponseMessage *read, const QuoteResponseMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->quote_msg_id[i] == written->quote_msg_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
  assert(read->quote_resp_type == written->quote_resp_type);
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->order_quantity[i] == written->order_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->limit_price[i] == written->limit_price[i]); }
  assert(read->order_book == written->order_book);
  for (size_t i = 0; i < 12; i++) { assert(read->bid_id[i] == written->bid_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->offer_id[i] == written->offer_id[i]); }
  assert(read->capacity == written->capacity);
  assert(read->clearing_account == written->clearing_account);
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
}

/* Quote Response Message: written and read back, then read and written back */
static void check_quote_response_message(void) {
  QuoteResponseMessage sent;
  QuoteResponseMessage got;
  uint8_t wire[88];
  uint8_t again[88];

  any_quote_response_message(&sent);
  assert(encode_quote_response_message(&sent, wire, 0) == 88);
  lies_quote_response_message(&sent, wire, 0);
  assert(decode_quote_response_message(&got, wire, 0) == 88);
  equal_quote_response_message(&got, &sent);

  for (size_t i = 0; i < 88; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_response_message(&got, wire, 0) == 88);
  assert(encode_quote_response_message(&got, again, 0) == 88);
  for (size_t i = 0; i < 88; i++) { assert(again[i] == wire[i]); }
}

/* ---- Rfq Execution Report Message: 153 bytes --------------------------------- */

/* Allows the system to notify the Requester and the Market Maker about a trade or the status of the quote. */
typedef struct {
  uint8_t partition_id;                       /* byte 0 */
  uint8_t sequence_number[4];                 /* bytes 1 to 4 */
  uint8_t execution_id[12];                   /* bytes 5 to 16 */
  uint8_t rfq_id[10];                         /* bytes 17 to 26 */
  uint8_t order_id[12];                       /* bytes 27 to 38 */
  uint8_t execution_type;                     /* byte 39 */
  uint8_t trade_match_id[8];                  /* bytes 40 to 47 */
  uint8_t side;                               /* byte 48 */
  uint8_t executed_quantity[4];               /* bytes 49 to 52 */
  uint8_t executed_price[8];                  /* bytes 53 to 60 */
  TransactTime transact_time;                 /* bytes 61 to 68 */
  uint8_t reserved_8[8];                      /* bytes 69 to 76 */
  uint8_t second_reserved_8[8];               /* bytes 77 to 84 */
  uint8_t rfq_execution_report_order_status;  /* byte 85 */
  uint8_t leaves_quantity[4];                 /* bytes 86 to 89 */
  uint8_t instrument_id[4];                   /* bytes 90 to 93 */
  uint8_t third_reserved_8[8];                /* bytes 94 to 101 */
  uint8_t fourth_reserved_8[8];               /* bytes 102 to 109 */
  uint8_t contra_firm[11];                    /* bytes 110 to 120 */
  uint8_t capacity;                           /* byte 121 */
  uint8_t clearing_account;                   /* byte 122 */
  uint8_t waiver_flags;                       /* byte 123 */
  uint8_t execution_report_ref_id[12];        /* bytes 124 to 135 */
  uint8_t contra_order_book;                  /* byte 136 */
  uint8_t avg_px[8];                          /* bytes 137 to 144 */
  uint8_t last_market;                        /* byte 145 */
  uint8_t reserved_7[7];                      /* bytes 146 to 152 */
} RfqExecutionReportMessage;

/* any Rfq Execution Report Message at all: every byte one the checker chooses */
static void any_rfq_execution_report_message(RfqExecutionReportMessage *record) {
  record->partition_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->execution_id[i] = arbitrary(); }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = arbitrary(); }
  record->execution_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trade_match_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->executed_price[i] = arbitrary(); }
  any_transact_time(&record->transact_time);
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = arbitrary(); }
  record->rfq_execution_report_order_status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->leaves_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 11; i++) { record->contra_firm[i] = arbitrary(); }
  record->capacity = arbitrary();
  record->clearing_account = arbitrary();
  record->waiver_flags = arbitrary();
  for (size_t i = 0; i < 12; i++) { record->execution_report_ref_id[i] = arbitrary(); }
  record->contra_order_book = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->avg_px[i] = arbitrary(); }
  record->last_market = arbitrary();
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = arbitrary(); }
}

/* Rfq Execution Report Message to the wire: 153 bytes from at, returning where the next byte goes */
static size_t encode_rfq_execution_report_message(const RfqExecutionReportMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->partition_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_number[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->execution_id[i]; }
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->rfq_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id[i]; }
  wire[at++] = record->execution_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_match_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->executed_quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->executed_price[i]; }
  at = encode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->second_reserved_8[i]; }
  wire[at++] = record->rfq_execution_report_order_status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->leaves_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->instrument_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->third_reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->fourth_reserved_8[i]; }
  for (size_t i = 0; i < 11; i++) { wire[at++] = record->contra_firm[i]; }
  wire[at++] = record->capacity;
  wire[at++] = record->clearing_account;
  wire[at++] = record->waiver_flags;
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->execution_report_ref_id[i]; }
  wire[at++] = record->contra_order_book;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->avg_px[i]; }
  wire[at++] = record->last_market;
  for (size_t i = 0; i < 7; i++) { wire[at++] = record->reserved_7[i]; }

  return at;
}

/* Rfq Execution Report Message off the wire: 153 bytes from at, returning where the next byte lies */
static size_t decode_rfq_execution_report_message(RfqExecutionReportMessage *record, const uint8_t *wire, size_t at) {
  record->partition_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_number[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->execution_id[i] = wire[at++]; }
  for (size_t i = 0; i < 10; i++) { record->rfq_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = wire[at++]; }
  record->execution_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trade_match_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->executed_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->executed_price[i] = wire[at++]; }
  at = decode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->second_reserved_8[i] = wire[at++]; }
  record->rfq_execution_report_order_status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->leaves_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->instrument_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->third_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->fourth_reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 11; i++) { record->contra_firm[i] = wire[at++]; }
  record->capacity = wire[at++];
  record->clearing_account = wire[at++];
  record->waiver_flags = wire[at++];
  for (size_t i = 0; i < 12; i++) { record->execution_report_ref_id[i] = wire[at++]; }
  record->contra_order_book = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->avg_px[i] = wire[at++]; }
  record->last_market = wire[at++];
  for (size_t i = 0; i < 7; i++) { record->reserved_7[i] = wire[at++]; }

  return at;
}

/* every field of Rfq Execution Report Message lies on the wire at its own offset */
static void lies_rfq_execution_report_message(const RfqExecutionReportMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 5 + i] == record->execution_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 17 + i] == record->rfq_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 27 + i] == record->order_id[i]); }
  assert(wire[at + 39] == record->execution_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 40 + i] == record->trade_match_id[i]); }
  assert(wire[at + 48] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 49 + i] == record->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->executed_price[i]); }
  lies_transact_time(&record->transact_time, wire, at + 61);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 69 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 77 + i] == record->second_reserved_8[i]); }
  assert(wire[at + 85] == record->rfq_execution_report_order_status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 86 + i] == record->leaves_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 90 + i] == record->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 94 + i] == record->third_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 102 + i] == record->fourth_reserved_8[i]); }
  for (size_t i = 0; i < 11; i++) { assert(wire[at + 110 + i] == record->contra_firm[i]); }
  assert(wire[at + 121] == record->capacity);
  assert(wire[at + 122] == record->clearing_account);
  assert(wire[at + 123] == record->waiver_flags);
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 124 + i] == record->execution_report_ref_id[i]); }
  assert(wire[at + 136] == record->contra_order_book);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 137 + i] == record->avg_px[i]); }
  assert(wire[at + 145] == record->last_market);
  for (size_t i = 0; i < 7; i++) { assert(wire[at + 146 + i] == record->reserved_7[i]); }
}

/* what was read of Rfq Execution Report Message is what was written, byte for byte */
static void equal_rfq_execution_report_message(const RfqExecutionReportMessage *read, const RfqExecutionReportMessage *written) {
  assert(read->partition_id == written->partition_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_number[i] == written->sequence_number[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->execution_id[i] == written->execution_id[i]); }
  for (size_t i = 0; i < 10; i++) { assert(read->rfq_id[i] == written->rfq_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id[i] == written->order_id[i]); }
  assert(read->execution_type == written->execution_type);
  for (size_t i = 0; i < 8; i++) { assert(read->trade_match_id[i] == written->trade_match_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->executed_quantity[i] == written->executed_quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->executed_price[i] == written->executed_price[i]); }
  equal_transact_time(&read->transact_time, &written->transact_time);
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->second_reserved_8[i] == written->second_reserved_8[i]); }
  assert(read->rfq_execution_report_order_status == written->rfq_execution_report_order_status);
  for (size_t i = 0; i < 4; i++) { assert(read->leaves_quantity[i] == written->leaves_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->instrument_id[i] == written->instrument_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->third_reserved_8[i] == written->third_reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->fourth_reserved_8[i] == written->fourth_reserved_8[i]); }
  for (size_t i = 0; i < 11; i++) { assert(read->contra_firm[i] == written->contra_firm[i]); }
  assert(read->capacity == written->capacity);
  assert(read->clearing_account == written->clearing_account);
  assert(read->waiver_flags == written->waiver_flags);
  for (size_t i = 0; i < 12; i++) { assert(read->execution_report_ref_id[i] == written->execution_report_ref_id[i]); }
  assert(read->contra_order_book == written->contra_order_book);
  for (size_t i = 0; i < 8; i++) { assert(read->avg_px[i] == written->avg_px[i]); }
  assert(read->last_market == written->last_market);
  for (size_t i = 0; i < 7; i++) { assert(read->reserved_7[i] == written->reserved_7[i]); }
}

/* Rfq Execution Report Message: written and read back, then read and written back */
static void check_rfq_execution_report_message(void) {
  RfqExecutionReportMessage sent;
  RfqExecutionReportMessage got;
  uint8_t wire[153];
  uint8_t again[153];

  any_rfq_execution_report_message(&sent);
  assert(encode_rfq_execution_report_message(&sent, wire, 0) == 153);
  lies_rfq_execution_report_message(&sent, wire, 0);
  assert(decode_rfq_execution_report_message(&got, wire, 0) == 153);
  equal_rfq_execution_report_message(&got, &sent);

  for (size_t i = 0; i < 153; i++) { wire[i] = arbitrary(); }
  assert(decode_rfq_execution_report_message(&got, wire, 0) == 153);
  assert(encode_rfq_execution_report_message(&got, again, 0) == 153);
  for (size_t i = 0; i < 153; i++) { assert(again[i] == wire[i]); }
}

/* ---- Business Reject Message: 59 bytes --------------------------------------- */

/* Indicates that an application message could not be processed. */
typedef struct {
  uint8_t app_id;               /* byte 0 */
  uint8_t sequence_no[4];       /* bytes 1 to 4 */
  uint8_t reject_code[4];       /* bytes 5 to 8 */
  uint8_t client_order_id[20];  /* bytes 9 to 28 */
  uint8_t order_id[12];         /* bytes 29 to 40 */
  TransactTime transact_time;   /* bytes 41 to 48 */
  uint8_t reserved_10[10];      /* bytes 49 to 58 */
} BusinessRejectMessage;

/* any Business Reject Message at all: every byte one the checker chooses */
static void any_business_reject_message(BusinessRejectMessage *record) {
  record->app_id = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->sequence_no[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = arbitrary(); }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = arbitrary(); }
  any_transact_time(&record->transact_time);
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = arbitrary(); }
}

/* Business Reject Message to the wire: 59 bytes from at, returning where the next byte goes */
static size_t encode_business_reject_message(const BusinessRejectMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->app_id;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_no[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->reject_code[i]; }
  for (size_t i = 0; i < 20; i++) { wire[at++] = record->client_order_id[i]; }
  for (size_t i = 0; i < 12; i++) { wire[at++] = record->order_id[i]; }
  at = encode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 10; i++) { wire[at++] = record->reserved_10[i]; }

  return at;
}

/* Business Reject Message off the wire: 59 bytes from at, returning where the next byte lies */
static size_t decode_business_reject_message(BusinessRejectMessage *record, const uint8_t *wire, size_t at) {
  record->app_id = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->sequence_no[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->reject_code[i] = wire[at++]; }
  for (size_t i = 0; i < 20; i++) { record->client_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 12; i++) { record->order_id[i] = wire[at++]; }
  at = decode_transact_time(&record->transact_time, wire, at);
  for (size_t i = 0; i < 10; i++) { record->reserved_10[i] = wire[at++]; }

  return at;
}

/* every field of Business Reject Message lies on the wire at its own offset */
static void lies_business_reject_message(const BusinessRejectMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->app_id);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->sequence_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->reject_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(wire[at + 9 + i] == record->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(wire[at + 29 + i] == record->order_id[i]); }
  lies_transact_time(&record->transact_time, wire, at + 41);
  for (size_t i = 0; i < 10; i++) { assert(wire[at + 49 + i] == record->reserved_10[i]); }
}

/* what was read of Business Reject Message is what was written, byte for byte */
static void equal_business_reject_message(const BusinessRejectMessage *read, const BusinessRejectMessage *written) {
  assert(read->app_id == written->app_id);
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_no[i] == written->sequence_no[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->reject_code[i] == written->reject_code[i]); }
  for (size_t i = 0; i < 20; i++) { assert(read->client_order_id[i] == written->client_order_id[i]); }
  for (size_t i = 0; i < 12; i++) { assert(read->order_id[i] == written->order_id[i]); }
  equal_transact_time(&read->transact_time, &written->transact_time);
  for (size_t i = 0; i < 10; i++) { assert(read->reserved_10[i] == written->reserved_10[i]); }
}

/* Business Reject Message: written and read back, then read and written back */
static void check_business_reject_message(void) {
  BusinessRejectMessage sent;
  BusinessRejectMessage got;
  uint8_t wire[59];
  uint8_t again[59];

  any_business_reject_message(&sent);
  assert(encode_business_reject_message(&sent, wire, 0) == 59);
  lies_business_reject_message(&sent, wire, 0);
  assert(decode_business_reject_message(&got, wire, 0) == 59);
  equal_business_reject_message(&got, &sent);

  for (size_t i = 0; i < 59; i++) { wire[i] = arbitrary(); }
  assert(decode_business_reject_message(&got, wire, 0) == 59);
  assert(encode_business_reject_message(&got, again, 0) == 59);
  for (size_t i = 0; i < 59; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_message_header();
  check_logon_message();
  check_logon_reply_message();
  check_logout_message();
  check_reject_message();
  check_system_status_message();
  check_new_order_message();
  check_new_quote_message();
  check_order_cancel_replace_request_message();
  check_order_cancel_request_message();
  check_order_mass_cancel_request_message();
  check_transact_time();
  check_execution_report_message();
  check_order_cancel_reject_message();
  check_order_mass_cancel_report_message();
  check_quote_request_message();
  check_quote_status_report_message();
  check_quote_request_reject_message();
  check_rfq_quote_message();
  check_quote_ack_message();
  check_quote_response_message();
  check_rfq_execution_report_message();
  check_business_reject_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
