// asianext/asianextderivatives/tradingprotocol/AsiaNextDerivatives_TradingProtocol_v1_2.c
/*
 * AsiaNext Aquis Trading Protocol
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

/* ---- Message Header: 11 bytes ------------------------------------------------ */

/* AsiaNext Atp message header */
typedef struct {
  uint8_t msg_length[2];  /* bytes 0 to 1 */
  uint8_t msg_type;       /* byte 2 */
  uint8_t msg_seq_no[8];  /* bytes 3 to 10 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->msg_length[i] = arbitrary(); }
  record->msg_type = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->msg_seq_no[i] = arbitrary(); }
}

/* Message Header to the wire: 11 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_length[i]; }
  wire[at++] = record->msg_type;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->msg_seq_no[i]; }

  return at;
}

/* Message Header off the wire: 11 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->msg_length[i] = wire[at++]; }
  record->msg_type = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->msg_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->msg_length[i]); }
  assert(wire[at + 2] == record->msg_type);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 3 + i] == record->msg_seq_no[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->msg_length[i] == written->msg_length[i]); }
  assert(read->msg_type == written->msg_type);
  for (size_t i = 0; i < 8; i++) { assert(read->msg_seq_no[i] == written->msg_seq_no[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[11];
  uint8_t again[11];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 11);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 11);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 11; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 11);
  assert(encode_message_header(&got, again, 0) == 11);
  for (size_t i = 0; i < 11; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Message: 44 bytes ------------------------------------------------- */

/* The Login message is sent by the trading Member as the initial message used to establish a trading session. It is also used to re-establish a session after a break. */
typedef struct {
  uint8_t protocol_version[2];    /* bytes 0 to 1 */
  uint8_t sender_id[16];          /* bytes 2 to 17 */
  uint8_t password[16];           /* bytes 18 to 33 */
  uint8_t inactivity_timeout[2];  /* bytes 34 to 35 */
  uint8_t atp_seq_no[8];          /* bytes 36 to 43 */
} LoginMessage;

/* any Login Message at all: every byte one the checker chooses */
static void any_login_message(LoginMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->protocol_version[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->password[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->inactivity_timeout[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->atp_seq_no[i] = arbitrary(); }
}

/* Login Message to the wire: 44 bytes from at, returning where the next byte goes */
static size_t encode_login_message(const LoginMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->protocol_version[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->password[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->inactivity_timeout[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->atp_seq_no[i]; }

  return at;
}

/* Login Message off the wire: 44 bytes from at, returning where the next byte lies */
static size_t decode_login_message(LoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->protocol_version[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->password[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->inactivity_timeout[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->atp_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Login Message lies on the wire at its own offset */
static void lies_login_message(const LoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->protocol_version[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 2 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 18 + i] == record->password[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->inactivity_timeout[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 36 + i] == record->atp_seq_no[i]); }
}

/* what was read of Login Message is what was written, byte for byte */
static void equal_login_message(const LoginMessage *read, const LoginMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->protocol_version[i] == written->protocol_version[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->password[i] == written->password[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->inactivity_timeout[i] == written->inactivity_timeout[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->atp_seq_no[i] == written->atp_seq_no[i]); }
}

/* Login Message: written and read back, then read and written back */
static void check_login_message(void) {
  LoginMessage sent;
  LoginMessage got;
  uint8_t wire[44];
  uint8_t again[44];

  any_login_message(&sent);
  assert(encode_login_message(&sent, wire, 0) == 44);
  lies_login_message(&sent, wire, 0);
  assert(decode_login_message(&got, wire, 0) == 44);
  equal_login_message(&got, &sent);

  for (size_t i = 0; i < 44; i++) { wire[i] = arbitrary(); }
  assert(decode_login_message(&got, wire, 0) == 44);
  assert(encode_login_message(&got, again, 0) == 44);
  for (size_t i = 0; i < 44; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Response Message: 9 bytes ----------------------------------------- */

/* The Login Response message is sent by AsiaNext to acknowledge a Login request, and either accept or reject it. */
typedef struct {
  uint8_t result_code;       /* byte 0 */
  uint8_t client_seq_no[8];  /* bytes 1 to 8 */
} LoginResponseMessage;

/* any Login Response Message at all: every byte one the checker chooses */
static void any_login_response_message(LoginResponseMessage *record) {
  record->result_code = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->client_seq_no[i] = arbitrary(); }
}

/* Login Response Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_login_response_message(const LoginResponseMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->result_code;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->client_seq_no[i]; }

  return at;
}

/* Login Response Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_login_response_message(LoginResponseMessage *record, const uint8_t *wire, size_t at) {
  record->result_code = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->client_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Login Response Message lies on the wire at its own offset */
static void lies_login_response_message(const LoginResponseMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->result_code);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->client_seq_no[i]); }
}

/* what was read of Login Response Message is what was written, byte for byte */
static void equal_login_response_message(const LoginResponseMessage *read, const LoginResponseMessage *written) {
  assert(read->result_code == written->result_code);
  for (size_t i = 0; i < 8; i++) { assert(read->client_seq_no[i] == written->client_seq_no[i]); }
}

/* Login Response Message: written and read back, then read and written back */
static void check_login_response_message(void) {
  LoginResponseMessage sent;
  LoginResponseMessage got;
  uint8_t wire[9];
  uint8_t again[9];

  any_login_response_message(&sent);
  assert(encode_login_response_message(&sent, wire, 0) == 9);
  lies_login_response_message(&sent, wire, 0);
  assert(decode_login_response_message(&got, wire, 0) == 9);
  equal_login_response_message(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_login_response_message(&got, wire, 0) == 9);
  assert(encode_login_response_message(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logout Message: 33 bytes ------------------------------------------------ */

/* The Logout message is usually sent as a response to the Logout Request. However it may also be sent by AsiaNext in case of a low sequence number or other protocol violation, or for other reasons. */
typedef struct {
  uint8_t logout_reason_code;  /* byte 0 */
  uint8_t reason_text[32];     /* bytes 1 to 32 */
} LogoutMessage;

/* any Logout Message at all: every byte one the checker chooses */
static void any_logout_message(LogoutMessage *record) {
  record->logout_reason_code = arbitrary();
  for (size_t i = 0; i < 32; i++) { record->reason_text[i] = arbitrary(); }
}

/* Logout Message to the wire: 33 bytes from at, returning where the next byte goes */
static size_t encode_logout_message(const LogoutMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->logout_reason_code;
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->reason_text[i]; }

  return at;
}

/* Logout Message off the wire: 33 bytes from at, returning where the next byte lies */
static size_t decode_logout_message(LogoutMessage *record, const uint8_t *wire, size_t at) {
  record->logout_reason_code = wire[at++];
  for (size_t i = 0; i < 32; i++) { record->reason_text[i] = wire[at++]; }

  return at;
}

/* every field of Logout Message lies on the wire at its own offset */
static void lies_logout_message(const LogoutMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->logout_reason_code);
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 1 + i] == record->reason_text[i]); }
}

/* what was read of Logout Message is what was written, byte for byte */
static void equal_logout_message(const LogoutMessage *read, const LogoutMessage *written) {
  assert(read->logout_reason_code == written->logout_reason_code);
  for (size_t i = 0; i < 32; i++) { assert(read->reason_text[i] == written->reason_text[i]); }
}

/* Logout Message: written and read back, then read and written back */
static void check_logout_message(void) {
  LogoutMessage sent;
  LogoutMessage got;
  uint8_t wire[33];
  uint8_t again[33];

  any_logout_message(&sent);
  assert(encode_logout_message(&sent, wire, 0) == 33);
  lies_logout_message(&sent, wire, 0);
  assert(decode_logout_message(&got, wire, 0) == 33);
  equal_logout_message(&got, &sent);

  for (size_t i = 0; i < 33; i++) { wire[i] = arbitrary(); }
  assert(decode_logout_message(&got, wire, 0) == 33);
  assert(encode_logout_message(&got, again, 0) == 33);
  for (size_t i = 0; i < 33; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Add Message: 46 bytes --------------------------------------------- */

/* The Order Add message is sent by the trading Member to enter an order for a particular security. */
typedef struct {
  uint8_t security_id_long[4];  /* bytes 0 to 3 */
  uint8_t order_type;           /* byte 4 */
  uint8_t time_in_force;        /* byte 5 */
  uint8_t side;                 /* byte 6 */
  uint8_t quantity[4];          /* bytes 7 to 10 */
  uint8_t price[8];             /* bytes 11 to 18 */
  uint8_t order_capacity;       /* byte 19 */
  uint8_t account[2];           /* bytes 20 to 21 */
  uint8_t user_tag[8];          /* bytes 22 to 29 */
  uint8_t flags;                /* byte 30 */
  uint8_t table_select_1;       /* byte 31 */
  uint8_t short_code_1[4];      /* bytes 32 to 35 */
  uint8_t table_select_2;       /* byte 36 */
  uint8_t short_code_2[4];      /* bytes 37 to 40 */
  uint8_t table_select_3;       /* byte 41 */
  uint8_t short_code_3[4];      /* bytes 42 to 45 */
} OrderAddMessage;

/* any Order Add Message at all: every byte one the checker chooses */
static void any_order_add_message(OrderAddMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = arbitrary(); }
  record->order_type = arbitrary();
  record->time_in_force = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->order_capacity = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->flags = arbitrary();
  record->table_select_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = arbitrary(); }
  record->table_select_2 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = arbitrary(); }
  record->table_select_3 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = arbitrary(); }
}

/* Order Add Message to the wire: 46 bytes from at, returning where the next byte goes */
static size_t encode_order_add_message(const OrderAddMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id_long[i]; }
  wire[at++] = record->order_type;
  wire[at++] = record->time_in_force;
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->order_capacity;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->flags;
  wire[at++] = record->table_select_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_1[i]; }
  wire[at++] = record->table_select_2;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_2[i]; }
  wire[at++] = record->table_select_3;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_3[i]; }

  return at;
}

/* Order Add Message off the wire: 46 bytes from at, returning where the next byte lies */
static size_t decode_order_add_message(OrderAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = wire[at++]; }
  record->order_type = wire[at++];
  record->time_in_force = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->order_capacity = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->flags = wire[at++];
  record->table_select_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = wire[at++]; }
  record->table_select_2 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = wire[at++]; }
  record->table_select_3 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = wire[at++]; }

  return at;
}

/* every field of Order Add Message lies on the wire at its own offset */
static void lies_order_add_message(const OrderAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id_long[i]); }
  assert(wire[at + 4] == record->order_type);
  assert(wire[at + 5] == record->time_in_force);
  assert(wire[at + 6] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 7 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 11 + i] == record->price[i]); }
  assert(wire[at + 19] == record->order_capacity);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->account[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->user_tag[i]); }
  assert(wire[at + 30] == record->flags);
  assert(wire[at + 31] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->short_code_1[i]); }
  assert(wire[at + 36] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->short_code_2[i]); }
  assert(wire[at + 41] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->short_code_3[i]); }
}

/* what was read of Order Add Message is what was written, byte for byte */
static void equal_order_add_message(const OrderAddMessage *read, const OrderAddMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id_long[i] == written->security_id_long[i]); }
  assert(read->order_type == written->order_type);
  assert(read->time_in_force == written->time_in_force);
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->order_capacity == written->order_capacity);
  for (size_t i = 0; i < 2; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->flags == written->flags);
  assert(read->table_select_1 == written->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_1[i] == written->short_code_1[i]); }
  assert(read->table_select_2 == written->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_2[i] == written->short_code_2[i]); }
  assert(read->table_select_3 == written->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_3[i] == written->short_code_3[i]); }
}

/* Order Add Message: written and read back, then read and written back */
static void check_order_add_message(void) {
  OrderAddMessage sent;
  OrderAddMessage got;
  uint8_t wire[46];
  uint8_t again[46];

  any_order_add_message(&sent);
  assert(encode_order_add_message(&sent, wire, 0) == 46);
  lies_order_add_message(&sent, wire, 0);
  assert(decode_order_add_message(&got, wire, 0) == 46);
  equal_order_add_message(&got, &sent);

  for (size_t i = 0; i < 46; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add_message(&got, wire, 0) == 46);
  assert(encode_order_add_message(&got, again, 0) == 46);
  for (size_t i = 0; i < 46; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Add Extended Message: 71 bytes ------------------------------------ */

/* The Order Add Extended message is sent by the trading Member to enter an order for a particular security with additional attributes. */
typedef struct {
  uint8_t security_id_long[4];   /* bytes 0 to 3 */
  uint8_t order_type;            /* byte 4 */
  uint8_t time_in_force;         /* byte 5 */
  uint8_t side;                  /* byte 6 */
  uint8_t quantity[4];           /* bytes 7 to 10 */
  uint8_t price[8];              /* bytes 11 to 18 */
  uint8_t order_capacity;        /* byte 19 */
  uint8_t account[2];            /* bytes 20 to 21 */
  uint8_t user_tag[8];           /* bytes 22 to 29 */
  uint8_t flags;                 /* byte 30 */
  uint8_t table_select_1;        /* byte 31 */
  uint8_t short_code_1[4];       /* bytes 32 to 35 */
  uint8_t table_select_2;        /* byte 36 */
  uint8_t short_code_2[4];       /* bytes 37 to 40 */
  uint8_t table_select_3;        /* byte 41 */
  uint8_t short_code_3[4];       /* bytes 42 to 45 */
  uint8_t display_quantity[4];   /* bytes 46 to 49 */
  uint8_t min_qty[4];            /* bytes 50 to 53 */
  uint8_t extended_order_flags;  /* byte 54 */
  uint8_t expire_time[8];        /* bytes 55 to 62 */
  uint8_t rfq_session_id[8];     /* bytes 63 to 70 */
} OrderAddExtendedMessage;

/* any Order Add Extended Message at all: every byte one the checker chooses */
static void any_order_add_extended_message(OrderAddExtendedMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = arbitrary(); }
  record->order_type = arbitrary();
  record->time_in_force = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->order_capacity = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->account[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->flags = arbitrary();
  record->table_select_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = arbitrary(); }
  record->table_select_2 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = arbitrary(); }
  record->table_select_3 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  record->extended_order_flags = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->rfq_session_id[i] = arbitrary(); }
}

/* Order Add Extended Message to the wire: 71 bytes from at, returning where the next byte goes */
static size_t encode_order_add_extended_message(const OrderAddExtendedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id_long[i]; }
  wire[at++] = record->order_type;
  wire[at++] = record->time_in_force;
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->order_capacity;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->account[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->flags;
  wire[at++] = record->table_select_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_1[i]; }
  wire[at++] = record->table_select_2;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_2[i]; }
  wire[at++] = record->table_select_3;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_3[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  wire[at++] = record->extended_order_flags;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_time[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->rfq_session_id[i]; }

  return at;
}

/* Order Add Extended Message off the wire: 71 bytes from at, returning where the next byte lies */
static size_t decode_order_add_extended_message(OrderAddExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = wire[at++]; }
  record->order_type = wire[at++];
  record->time_in_force = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->order_capacity = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->account[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->flags = wire[at++];
  record->table_select_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = wire[at++]; }
  record->table_select_2 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = wire[at++]; }
  record->table_select_3 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  record->extended_order_flags = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->rfq_session_id[i] = wire[at++]; }

  return at;
}

/* every field of Order Add Extended Message lies on the wire at its own offset */
static void lies_order_add_extended_message(const OrderAddExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id_long[i]); }
  assert(wire[at + 4] == record->order_type);
  assert(wire[at + 5] == record->time_in_force);
  assert(wire[at + 6] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 7 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 11 + i] == record->price[i]); }
  assert(wire[at + 19] == record->order_capacity);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 20 + i] == record->account[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 22 + i] == record->user_tag[i]); }
  assert(wire[at + 30] == record->flags);
  assert(wire[at + 31] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 32 + i] == record->short_code_1[i]); }
  assert(wire[at + 36] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 37 + i] == record->short_code_2[i]); }
  assert(wire[at + 41] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 42 + i] == record->short_code_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 46 + i] == record->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 50 + i] == record->min_qty[i]); }
  assert(wire[at + 54] == record->extended_order_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 55 + i] == record->expire_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 63 + i] == record->rfq_session_id[i]); }
}

/* what was read of Order Add Extended Message is what was written, byte for byte */
static void equal_order_add_extended_message(const OrderAddExtendedMessage *read, const OrderAddExtendedMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id_long[i] == written->security_id_long[i]); }
  assert(read->order_type == written->order_type);
  assert(read->time_in_force == written->time_in_force);
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->order_capacity == written->order_capacity);
  for (size_t i = 0; i < 2; i++) { assert(read->account[i] == written->account[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->flags == written->flags);
  assert(read->table_select_1 == written->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_1[i] == written->short_code_1[i]); }
  assert(read->table_select_2 == written->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_2[i] == written->short_code_2[i]); }
  assert(read->table_select_3 == written->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_3[i] == written->short_code_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_quantity[i] == written->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  assert(read->extended_order_flags == written->extended_order_flags);
  for (size_t i = 0; i < 8; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->rfq_session_id[i] == written->rfq_session_id[i]); }
}

/* Order Add Extended Message: written and read back, then read and written back */
static void check_order_add_extended_message(void) {
  OrderAddExtendedMessage sent;
  OrderAddExtendedMessage got;
  uint8_t wire[71];
  uint8_t again[71];

  any_order_add_extended_message(&sent);
  assert(encode_order_add_extended_message(&sent, wire, 0) == 71);
  lies_order_add_extended_message(&sent, wire, 0);
  assert(decode_order_add_extended_message(&got, wire, 0) == 71);
  equal_order_add_extended_message(&got, &sent);

  for (size_t i = 0; i < 71; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add_extended_message(&got, wire, 0) == 71);
  assert(encode_order_add_extended_message(&got, again, 0) == 71);
  for (size_t i = 0; i < 71; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Message: 32 bytes ------------------------------------------ */

/* The Order Cancel message is sent when a user wishes to cancel an open order. */
typedef struct {
  uint8_t order_ref[8];     /* bytes 0 to 7 */
  uint8_t user_tag[8];      /* bytes 8 to 15 */
  uint8_t flags;            /* byte 16 */
  uint8_t table_select_1;   /* byte 17 */
  uint8_t short_code_1[4];  /* bytes 18 to 21 */
  uint8_t table_select_2;   /* byte 22 */
  uint8_t short_code_2[4];  /* bytes 23 to 26 */
  uint8_t table_select_3;   /* byte 27 */
  uint8_t short_code_3[4];  /* bytes 28 to 31 */
} OrderCancelMessage;

/* any Order Cancel Message at all: every byte one the checker chooses */
static void any_order_cancel_message(OrderCancelMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->flags = arbitrary();
  record->table_select_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = arbitrary(); }
  record->table_select_2 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = arbitrary(); }
  record->table_select_3 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = arbitrary(); }
}

/* Order Cancel Message to the wire: 32 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_message(const OrderCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->flags;
  wire[at++] = record->table_select_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_1[i]; }
  wire[at++] = record->table_select_2;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_2[i]; }
  wire[at++] = record->table_select_3;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_3[i]; }

  return at;
}

/* Order Cancel Message off the wire: 32 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_message(OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->flags = wire[at++];
  record->table_select_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = wire[at++]; }
  record->table_select_2 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = wire[at++]; }
  record->table_select_3 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = wire[at++]; }

  return at;
}

/* every field of Order Cancel Message lies on the wire at its own offset */
static void lies_order_cancel_message(const OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->user_tag[i]); }
  assert(wire[at + 16] == record->flags);
  assert(wire[at + 17] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 18 + i] == record->short_code_1[i]); }
  assert(wire[at + 22] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 23 + i] == record->short_code_2[i]); }
  assert(wire[at + 27] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 28 + i] == record->short_code_3[i]); }
}

/* what was read of Order Cancel Message is what was written, byte for byte */
static void equal_order_cancel_message(const OrderCancelMessage *read, const OrderCancelMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->flags == written->flags);
  assert(read->table_select_1 == written->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_1[i] == written->short_code_1[i]); }
  assert(read->table_select_2 == written->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_2[i] == written->short_code_2[i]); }
  assert(read->table_select_3 == written->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_3[i] == written->short_code_3[i]); }
}

/* Order Cancel Message: written and read back, then read and written back */
static void check_order_cancel_message(void) {
  OrderCancelMessage sent;
  OrderCancelMessage got;
  uint8_t wire[32];
  uint8_t again[32];

  any_order_cancel_message(&sent);
  assert(encode_order_cancel_message(&sent, wire, 0) == 32);
  lies_order_cancel_message(&sent, wire, 0);
  assert(decode_order_cancel_message(&got, wire, 0) == 32);
  equal_order_cancel_message(&got, &sent);

  for (size_t i = 0; i < 32; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_message(&got, wire, 0) == 32);
  assert(encode_order_cancel_message(&got, again, 0) == 32);
  for (size_t i = 0; i < 32; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modify Message: 45 bytes ------------------------------------------ */

/* The Order Modify message is sent when a user wishes to modify an open order. Order quantity and/or limit price may be modified. */
typedef struct {
  uint8_t order_ref[8];     /* bytes 0 to 7 */
  uint8_t price[8];         /* bytes 8 to 15 */
  uint8_t quantity[4];      /* bytes 16 to 19 */
  uint8_t user_tag[8];      /* bytes 20 to 27 */
  uint8_t flags;            /* byte 28 */
  uint8_t table_select_1;   /* byte 29 */
  uint8_t short_code_1[4];  /* bytes 30 to 33 */
  uint8_t table_select_2;   /* byte 34 */
  uint8_t short_code_2[4];  /* bytes 35 to 38 */
  uint8_t table_select_3;   /* byte 39 */
  uint8_t short_code_3[4];  /* bytes 40 to 43 */
  uint8_t order_capacity;   /* byte 44 */
} OrderModifyMessage;

/* any Order Modify Message at all: every byte one the checker chooses */
static void any_order_modify_message(OrderModifyMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->flags = arbitrary();
  record->table_select_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = arbitrary(); }
  record->table_select_2 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = arbitrary(); }
  record->table_select_3 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = arbitrary(); }
  record->order_capacity = arbitrary();
}

/* Order Modify Message to the wire: 45 bytes from at, returning where the next byte goes */
static size_t encode_order_modify_message(const OrderModifyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->flags;
  wire[at++] = record->table_select_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_1[i]; }
  wire[at++] = record->table_select_2;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_2[i]; }
  wire[at++] = record->table_select_3;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_3[i]; }
  wire[at++] = record->order_capacity;

  return at;
}

/* Order Modify Message off the wire: 45 bytes from at, returning where the next byte lies */
static size_t decode_order_modify_message(OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->flags = wire[at++];
  record->table_select_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = wire[at++]; }
  record->table_select_2 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = wire[at++]; }
  record->table_select_3 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = wire[at++]; }
  record->order_capacity = wire[at++];

  return at;
}

/* every field of Order Modify Message lies on the wire at its own offset */
static void lies_order_modify_message(const OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->user_tag[i]); }
  assert(wire[at + 28] == record->flags);
  assert(wire[at + 29] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->short_code_1[i]); }
  assert(wire[at + 34] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->short_code_2[i]); }
  assert(wire[at + 39] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->short_code_3[i]); }
  assert(wire[at + 44] == record->order_capacity);
}

/* what was read of Order Modify Message is what was written, byte for byte */
static void equal_order_modify_message(const OrderModifyMessage *read, const OrderModifyMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->flags == written->flags);
  assert(read->table_select_1 == written->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_1[i] == written->short_code_1[i]); }
  assert(read->table_select_2 == written->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_2[i] == written->short_code_2[i]); }
  assert(read->table_select_3 == written->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_3[i] == written->short_code_3[i]); }
  assert(read->order_capacity == written->order_capacity);
}

/* Order Modify Message: written and read back, then read and written back */
static void check_order_modify_message(void) {
  OrderModifyMessage sent;
  OrderModifyMessage got;
  uint8_t wire[45];
  uint8_t again[45];

  any_order_modify_message(&sent);
  assert(encode_order_modify_message(&sent, wire, 0) == 45);
  lies_order_modify_message(&sent, wire, 0);
  assert(decode_order_modify_message(&got, wire, 0) == 45);
  equal_order_modify_message(&got, &sent);

  for (size_t i = 0; i < 45; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify_message(&got, wire, 0) == 45);
  assert(encode_order_modify_message(&got, again, 0) == 45);
  for (size_t i = 0; i < 45; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modify Extended Message: 61 bytes --------------------------------- */

/* The Order Modify Extended message is sent when a user wants to modify an open Order Add Extended. */
typedef struct {
  uint8_t order_ref[8];         /* bytes 0 to 7 */
  uint8_t price[8];             /* bytes 8 to 15 */
  uint8_t quantity[4];          /* bytes 16 to 19 */
  uint8_t user_tag[8];          /* bytes 20 to 27 */
  uint8_t flags;                /* byte 28 */
  uint8_t table_select_1;       /* byte 29 */
  uint8_t short_code_1[4];      /* bytes 30 to 33 */
  uint8_t table_select_2;       /* byte 34 */
  uint8_t short_code_2[4];      /* bytes 35 to 38 */
  uint8_t table_select_3;       /* byte 39 */
  uint8_t short_code_3[4];      /* bytes 40 to 43 */
  uint8_t order_capacity;       /* byte 44 */
  uint8_t display_quantity[4];  /* bytes 45 to 48 */
  uint8_t min_qty[4];           /* bytes 49 to 52 */
  uint8_t expire_time[8];       /* bytes 53 to 60 */
} OrderModifyExtendedMessage;

/* any Order Modify Extended Message at all: every byte one the checker chooses */
static void any_order_modify_extended_message(OrderModifyExtendedMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->flags = arbitrary();
  record->table_select_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = arbitrary(); }
  record->table_select_2 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = arbitrary(); }
  record->table_select_3 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = arbitrary(); }
  record->order_capacity = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = arbitrary(); }
}

/* Order Modify Extended Message to the wire: 61 bytes from at, returning where the next byte goes */
static size_t encode_order_modify_extended_message(const OrderModifyExtendedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->flags;
  wire[at++] = record->table_select_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_1[i]; }
  wire[at++] = record->table_select_2;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_2[i]; }
  wire[at++] = record->table_select_3;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_3[i]; }
  wire[at++] = record->order_capacity;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->expire_time[i]; }

  return at;
}

/* Order Modify Extended Message off the wire: 61 bytes from at, returning where the next byte lies */
static size_t decode_order_modify_extended_message(OrderModifyExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->flags = wire[at++];
  record->table_select_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = wire[at++]; }
  record->table_select_2 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = wire[at++]; }
  record->table_select_3 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = wire[at++]; }
  record->order_capacity = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->display_quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->expire_time[i] = wire[at++]; }

  return at;
}

/* every field of Order Modify Extended Message lies on the wire at its own offset */
static void lies_order_modify_extended_message(const OrderModifyExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->user_tag[i]); }
  assert(wire[at + 28] == record->flags);
  assert(wire[at + 29] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 30 + i] == record->short_code_1[i]); }
  assert(wire[at + 34] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 35 + i] == record->short_code_2[i]); }
  assert(wire[at + 39] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 40 + i] == record->short_code_3[i]); }
  assert(wire[at + 44] == record->order_capacity);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 45 + i] == record->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 49 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 53 + i] == record->expire_time[i]); }
}

/* what was read of Order Modify Extended Message is what was written, byte for byte */
static void equal_order_modify_extended_message(const OrderModifyExtendedMessage *read, const OrderModifyExtendedMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->flags == written->flags);
  assert(read->table_select_1 == written->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_1[i] == written->short_code_1[i]); }
  assert(read->table_select_2 == written->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_2[i] == written->short_code_2[i]); }
  assert(read->table_select_3 == written->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_3[i] == written->short_code_3[i]); }
  assert(read->order_capacity == written->order_capacity);
  for (size_t i = 0; i < 4; i++) { assert(read->display_quantity[i] == written->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->expire_time[i] == written->expire_time[i]); }
}

/* Order Modify Extended Message: written and read back, then read and written back */
static void check_order_modify_extended_message(void) {
  OrderModifyExtendedMessage sent;
  OrderModifyExtendedMessage got;
  uint8_t wire[61];
  uint8_t again[61];

  any_order_modify_extended_message(&sent);
  assert(encode_order_modify_extended_message(&sent, wire, 0) == 61);
  lies_order_modify_extended_message(&sent, wire, 0);
  assert(decode_order_modify_extended_message(&got, wire, 0) == 61);
  equal_order_modify_extended_message(&got, &sent);

  for (size_t i = 0; i < 61; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify_extended_message(&got, wire, 0) == 61);
  assert(encode_order_modify_extended_message(&got, again, 0) == 61);
  for (size_t i = 0; i < 61; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Request Message: 37 bytes ----------------------------------------- */

/* The Quote Request Message is sent to commence RFQ session. */
typedef struct {
  uint8_t security_id_long[4];     /* bytes 0 to 3 */
  uint8_t quantity[4];             /* bytes 4 to 7 */
  uint8_t side;                    /* byte 8 */
  uint8_t user_tag[8];             /* bytes 9 to 16 */
  uint8_t market_maker_code_1[4];  /* bytes 17 to 20 */
  uint8_t market_maker_code_2[4];  /* bytes 21 to 24 */
  uint8_t market_maker_code_3[4];  /* bytes 25 to 28 */
  uint8_t market_maker_code_4[4];  /* bytes 29 to 32 */
  uint8_t market_maker_code_5[4];  /* bytes 33 to 36 */
} QuoteRequestMessage;

/* any Quote Request Message at all: every byte one the checker chooses */
static void any_quote_request_message(QuoteRequestMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_1[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_2[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_3[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_4[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_5[i] = arbitrary(); }
}

/* Quote Request Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_quote_request_message(const QuoteRequestMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_maker_code_1[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_maker_code_2[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_maker_code_3[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_maker_code_4[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->market_maker_code_5[i]; }

  return at;
}

/* Quote Request Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_quote_request_message(QuoteRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_1[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_2[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_3[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_4[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->market_maker_code_5[i] = wire[at++]; }

  return at;
}

/* every field of Quote Request Message lies on the wire at its own offset */
static void lies_quote_request_message(const QuoteRequestMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->security_id_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quantity[i]); }
  assert(wire[at + 8] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->user_tag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->market_maker_code_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 21 + i] == record->market_maker_code_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->market_maker_code_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->market_maker_code_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 33 + i] == record->market_maker_code_5[i]); }
}

/* what was read of Quote Request Message is what was written, byte for byte */
static void equal_quote_request_message(const QuoteRequestMessage *read, const QuoteRequestMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->security_id_long[i] == written->security_id_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_maker_code_1[i] == written->market_maker_code_1[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_maker_code_2[i] == written->market_maker_code_2[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_maker_code_3[i] == written->market_maker_code_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_maker_code_4[i] == written->market_maker_code_4[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->market_maker_code_5[i] == written->market_maker_code_5[i]); }
}

/* Quote Request Message: written and read back, then read and written back */
static void check_quote_request_message(void) {
  QuoteRequestMessage sent;
  QuoteRequestMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_quote_request_message(&sent);
  assert(encode_quote_request_message(&sent, wire, 0) == 37);
  lies_quote_request_message(&sent, wire, 0);
  assert(decode_quote_request_message(&got, wire, 0) == 37);
  equal_quote_request_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_request_message(&got, wire, 0) == 37);
  assert(encode_quote_request_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Request Notification Message: 35 bytes ---------------------------- */

/* The Quote Request Notification is sent back to requestor to acknowledge the Quote Request. It is also sent to Market Maker to share the Quote Request. */
typedef struct {
  uint8_t rfq_session_id[8];     /* bytes 0 to 7 */
  uint8_t security_id_long[4];   /* bytes 8 to 11 */
  uint8_t quantity[4];           /* bytes 12 to 15 */
  uint8_t side;                  /* byte 16 */
  uint8_t quote_request_status;  /* byte 17 */
  uint8_t status_details;        /* byte 18 */
  uint8_t msg_ref[8];            /* bytes 19 to 26 */
  uint8_t user_tag[8];           /* bytes 27 to 34 */
} QuoteRequestNotificationMessage;

/* any Quote Request Notification Message at all: every byte one the checker chooses */
static void any_quote_request_notification_message(QuoteRequestNotificationMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->rfq_session_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  record->side = arbitrary();
  record->quote_request_status = arbitrary();
  record->status_details = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->msg_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
}

/* Quote Request Notification Message to the wire: 35 bytes from at, returning where the next byte goes */
static size_t encode_quote_request_notification_message(const QuoteRequestNotificationMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->rfq_session_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id_long[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  wire[at++] = record->side;
  wire[at++] = record->quote_request_status;
  wire[at++] = record->status_details;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->msg_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }

  return at;
}

/* Quote Request Notification Message off the wire: 35 bytes from at, returning where the next byte lies */
static size_t decode_quote_request_notification_message(QuoteRequestNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->rfq_session_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  record->side = wire[at++];
  record->quote_request_status = wire[at++];
  record->status_details = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->msg_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }

  return at;
}

/* every field of Quote Request Notification Message lies on the wire at its own offset */
static void lies_quote_request_notification_message(const QuoteRequestNotificationMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->rfq_session_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->security_id_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->quantity[i]); }
  assert(wire[at + 16] == record->side);
  assert(wire[at + 17] == record->quote_request_status);
  assert(wire[at + 18] == record->status_details);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->msg_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 27 + i] == record->user_tag[i]); }
}

/* what was read of Quote Request Notification Message is what was written, byte for byte */
static void equal_quote_request_notification_message(const QuoteRequestNotificationMessage *read, const QuoteRequestNotificationMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->rfq_session_id[i] == written->rfq_session_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id_long[i] == written->security_id_long[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  assert(read->side == written->side);
  assert(read->quote_request_status == written->quote_request_status);
  assert(read->status_details == written->status_details);
  for (size_t i = 0; i < 8; i++) { assert(read->msg_ref[i] == written->msg_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
}

/* Quote Request Notification Message: written and read back, then read and written back */
static void check_quote_request_notification_message(void) {
  QuoteRequestNotificationMessage sent;
  QuoteRequestNotificationMessage got;
  uint8_t wire[35];
  uint8_t again[35];

  any_quote_request_notification_message(&sent);
  assert(encode_quote_request_notification_message(&sent, wire, 0) == 35);
  lies_quote_request_notification_message(&sent, wire, 0);
  assert(decode_quote_request_notification_message(&got, wire, 0) == 35);
  equal_quote_request_notification_message(&got, &sent);

  for (size_t i = 0; i < 35; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_request_notification_message(&got, wire, 0) == 35);
  assert(encode_quote_request_notification_message(&got, again, 0) == 35);
  for (size_t i = 0; i < 35; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Add Message: 31 bytes --------------------------------------------- */

/* The Quote Add Message is used to disseminate quotes sent by Market Makers to the RFQ session requestor. */
typedef struct {
  uint8_t aqx_order_id[8];       /* bytes 0 to 7 */
  uint8_t security_id_short[2];  /* bytes 8 to 9 */
  uint8_t side;                  /* byte 10 */
  uint8_t quantity[4];           /* bytes 11 to 14 */
  uint8_t price[8];              /* bytes 15 to 22 */
  uint8_t rfq_session_id[8];     /* bytes 23 to 30 */
} QuoteAddMessage;

/* any Quote Add Message at all: every byte one the checker chooses */
static void any_quote_add_message(QuoteAddMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->aqx_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->rfq_session_id[i] = arbitrary(); }
}

/* Quote Add Message to the wire: 31 bytes from at, returning where the next byte goes */
static size_t encode_quote_add_message(const QuoteAddMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->aqx_order_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id_short[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->rfq_session_id[i]; }

  return at;
}

/* Quote Add Message off the wire: 31 bytes from at, returning where the next byte lies */
static size_t decode_quote_add_message(QuoteAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->aqx_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->rfq_session_id[i] = wire[at++]; }

  return at;
}

/* every field of Quote Add Message lies on the wire at its own offset */
static void lies_quote_add_message(const QuoteAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->aqx_order_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->security_id_short[i]); }
  assert(wire[at + 10] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 11 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 15 + i] == record->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 23 + i] == record->rfq_session_id[i]); }
}

/* what was read of Quote Add Message is what was written, byte for byte */
static void equal_quote_add_message(const QuoteAddMessage *read, const QuoteAddMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->aqx_order_id[i] == written->aqx_order_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->security_id_short[i] == written->security_id_short[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->rfq_session_id[i] == written->rfq_session_id[i]); }
}

/* Quote Add Message: written and read back, then read and written back */
static void check_quote_add_message(void) {
  QuoteAddMessage sent;
  QuoteAddMessage got;
  uint8_t wire[31];
  uint8_t again[31];

  any_quote_add_message(&sent);
  assert(encode_quote_add_message(&sent, wire, 0) == 31);
  lies_quote_add_message(&sent, wire, 0);
  assert(decode_quote_add_message(&got, wire, 0) == 31);
  equal_quote_add_message(&got, &sent);

  for (size_t i = 0; i < 31; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_add_message(&got, wire, 0) == 31);
  assert(encode_quote_add_message(&got, again, 0) == 31);
  for (size_t i = 0; i < 31; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Modify Message: 22 bytes ------------------------------------------ */

/* Quote Modify Message is used to disseminate any quote modification submitted by the market makers to the RFQ session requestor. */
typedef struct {
  uint8_t aqx_order_id[8];       /* bytes 0 to 7 */
  uint8_t security_id_short[2];  /* bytes 8 to 9 */
  uint8_t quantity[4];           /* bytes 10 to 13 */
  uint8_t price[8];              /* bytes 14 to 21 */
} QuoteModifyMessage;

/* any Quote Modify Message at all: every byte one the checker chooses */
static void any_quote_modify_message(QuoteModifyMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->aqx_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
}

/* Quote Modify Message to the wire: 22 bytes from at, returning where the next byte goes */
static size_t encode_quote_modify_message(const QuoteModifyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->aqx_order_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id_short[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }

  return at;
}

/* Quote Modify Message off the wire: 22 bytes from at, returning where the next byte lies */
static size_t decode_quote_modify_message(QuoteModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->aqx_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }

  return at;
}

/* every field of Quote Modify Message lies on the wire at its own offset */
static void lies_quote_modify_message(const QuoteModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->aqx_order_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->security_id_short[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 10 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 14 + i] == record->price[i]); }
}

/* what was read of Quote Modify Message is what was written, byte for byte */
static void equal_quote_modify_message(const QuoteModifyMessage *read, const QuoteModifyMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->aqx_order_id[i] == written->aqx_order_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->security_id_short[i] == written->security_id_short[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
}

/* Quote Modify Message: written and read back, then read and written back */
static void check_quote_modify_message(void) {
  QuoteModifyMessage sent;
  QuoteModifyMessage got;
  uint8_t wire[22];
  uint8_t again[22];

  any_quote_modify_message(&sent);
  assert(encode_quote_modify_message(&sent, wire, 0) == 22);
  lies_quote_modify_message(&sent, wire, 0);
  assert(decode_quote_modify_message(&got, wire, 0) == 22);
  equal_quote_modify_message(&got, &sent);

  for (size_t i = 0; i < 22; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_modify_message(&got, wire, 0) == 22);
  assert(encode_quote_modify_message(&got, again, 0) == 22);
  for (size_t i = 0; i < 22; i++) { assert(again[i] == wire[i]); }
}

/* ---- Quote Cancel Message: 10 bytes ------------------------------------------ */

/* Quote Cancel Message is used to disseminate any quote cancelation messages submitted by the market makers to the RFQ session requestor. */
typedef struct {
  uint8_t aqx_order_id[8];       /* bytes 0 to 7 */
  uint8_t security_id_short[2];  /* bytes 8 to 9 */
} QuoteCancelMessage;

/* any Quote Cancel Message at all: every byte one the checker chooses */
static void any_quote_cancel_message(QuoteCancelMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->aqx_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = arbitrary(); }
}

/* Quote Cancel Message to the wire: 10 bytes from at, returning where the next byte goes */
static size_t encode_quote_cancel_message(const QuoteCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->aqx_order_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id_short[i]; }

  return at;
}

/* Quote Cancel Message off the wire: 10 bytes from at, returning where the next byte lies */
static size_t decode_quote_cancel_message(QuoteCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->aqx_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = wire[at++]; }

  return at;
}

/* every field of Quote Cancel Message lies on the wire at its own offset */
static void lies_quote_cancel_message(const QuoteCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->aqx_order_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->security_id_short[i]); }
}

/* what was read of Quote Cancel Message is what was written, byte for byte */
static void equal_quote_cancel_message(const QuoteCancelMessage *read, const QuoteCancelMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->aqx_order_id[i] == written->aqx_order_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->security_id_short[i] == written->security_id_short[i]); }
}

/* Quote Cancel Message: written and read back, then read and written back */
static void check_quote_cancel_message(void) {
  QuoteCancelMessage sent;
  QuoteCancelMessage got;
  uint8_t wire[10];
  uint8_t again[10];

  any_quote_cancel_message(&sent);
  assert(encode_quote_cancel_message(&sent, wire, 0) == 10);
  lies_quote_cancel_message(&sent, wire, 0);
  assert(decode_quote_cancel_message(&got, wire, 0) == 10);
  equal_quote_cancel_message(&got, &sent);

  for (size_t i = 0; i < 10; i++) { wire[i] = arbitrary(); }
  assert(decode_quote_cancel_message(&got, wire, 0) == 10);
  assert(encode_quote_cancel_message(&got, again, 0) == 10);
  for (size_t i = 0; i < 10; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 52 bytes ------------------------------------------------- */

/* The Trade message is published by AsiaNext when an order executes. */
typedef struct {
  uint8_t order_ref[8];         /* bytes 0 to 7 */
  uint8_t quantity[4];          /* bytes 8 to 11 */
  uint8_t price[8];             /* bytes 12 to 19 */
  uint8_t side;                 /* byte 20 */
  uint8_t trade_ref[8];         /* bytes 21 to 28 */
  uint8_t ccp_code;             /* byte 29 */
  uint8_t liq_indicator;        /* byte 30 */
  uint8_t security_id_long[4];  /* bytes 31 to 34 */
  uint8_t timestamp[8];         /* bytes 35 to 42 */
  uint8_t user_tag[8];          /* bytes 43 to 50 */
  uint8_t trade_flags;          /* byte 51 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trade_ref[i] = arbitrary(); }
  record->ccp_code = arbitrary();
  record->liq_indicator = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->trade_flags = arbitrary();
}

/* Trade Message to the wire: 52 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_ref[i]; }
  wire[at++] = record->ccp_code;
  wire[at++] = record->liq_indicator;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id_long[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->trade_flags;

  return at;
}

/* Trade Message off the wire: 52 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trade_ref[i] = wire[at++]; }
  record->ccp_code = wire[at++];
  record->liq_indicator = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->trade_flags = wire[at++];

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->price[i]); }
  assert(wire[at + 20] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->trade_ref[i]); }
  assert(wire[at + 29] == record->ccp_code);
  assert(wire[at + 30] == record->liq_indicator);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->security_id_long[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 35 + i] == record->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 43 + i] == record->user_tag[i]); }
  assert(wire[at + 51] == record->trade_flags);
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  assert(read->ccp_code == written->ccp_code);
  assert(read->liq_indicator == written->liq_indicator);
  for (size_t i = 0; i < 4; i++) { assert(read->security_id_long[i] == written->security_id_long[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->trade_flags == written->trade_flags);
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[52];
  uint8_t again[52];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 52);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 52);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 52; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 52);
  assert(encode_trade_message(&got, again, 0) == 52);
  for (size_t i = 0; i < 52; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Bust Message: 37 bytes -------------------------------------------- */

/* If a trade is invalidated, a Trade Bust message is sent to notify the trading Member. */
typedef struct {
  uint8_t order_ref[8];  /* bytes 0 to 7 */
  uint8_t quantity[4];   /* bytes 8 to 11 */
  uint8_t price[8];      /* bytes 12 to 19 */
  uint8_t side;          /* byte 20 */
  uint8_t trade_ref[8];  /* bytes 21 to 28 */
  uint8_t timestamp[8];  /* bytes 29 to 36 */
} TradeBustMessage;

/* any Trade Bust Message at all: every byte one the checker chooses */
static void any_trade_bust_message(TradeBustMessage *record) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = arbitrary(); }
}

/* Trade Bust Message to the wire: 37 bytes from at, returning where the next byte goes */
static size_t encode_trade_bust_message(const TradeBustMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->timestamp[i]; }

  return at;
}

/* Trade Bust Message off the wire: 37 bytes from at, returning where the next byte lies */
static size_t decode_trade_bust_message(TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Trade Bust Message lies on the wire at its own offset */
static void lies_trade_bust_message(const TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 12 + i] == record->price[i]); }
  assert(wire[at + 20] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 29 + i] == record->timestamp[i]); }
}

/* what was read of Trade Bust Message is what was written, byte for byte */
static void equal_trade_bust_message(const TradeBustMessage *read, const TradeBustMessage *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->timestamp[i] == written->timestamp[i]); }
}

/* Trade Bust Message: written and read back, then read and written back */
static void check_trade_bust_message(void) {
  TradeBustMessage sent;
  TradeBustMessage got;
  uint8_t wire[37];
  uint8_t again[37];

  any_trade_bust_message(&sent);
  assert(encode_trade_bust_message(&sent, wire, 0) == 37);
  lies_trade_bust_message(&sent, wire, 0);
  assert(decode_trade_bust_message(&got, wire, 0) == 37);
  equal_trade_bust_message(&got, &sent);

  for (size_t i = 0; i < 37; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_bust_message(&got, wire, 0) == 37);
  assert(encode_trade_bust_message(&got, again, 0) == 37);
  for (size_t i = 0; i < 37; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_message_header();
  check_login_message();
  check_login_response_message();
  check_logout_message();
  check_order_add_message();
  check_order_add_extended_message();
  check_order_cancel_message();
  check_order_modify_message();
  check_order_modify_extended_message();
  check_quote_request_message();
  check_quote_request_notification_message();
  check_quote_add_message();
  check_quote_modify_message();
  check_quote_cancel_message();
  check_trade_message();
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
