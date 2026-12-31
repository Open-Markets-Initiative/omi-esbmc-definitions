// aquis/tradingprotocol/AquisEquities_TradingProtocol_v4_5.c
/*
 * Aquis Exchange Aquis Trading Protocol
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

/* ---- Message Header: 7 bytes ------------------------------------------------- */

/* Aquis Atp message header */
typedef struct {
  uint8_t msg_length[2];  /* bytes 0 to 1 */
  uint8_t msg_type;       /* byte 2 */
  uint8_t msg_seq_no[4];  /* bytes 3 to 6 */
} MessageHeader;

/* any Message Header at all: every byte one the checker chooses */
static void any_message_header(MessageHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->msg_length[i] = arbitrary(); }
  record->msg_type = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->msg_seq_no[i] = arbitrary(); }
}

/* Message Header to the wire: 7 bytes from at, returning where the next byte goes */
static size_t encode_message_header(const MessageHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->msg_length[i]; }
  wire[at++] = record->msg_type;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->msg_seq_no[i]; }

  return at;
}

/* Message Header off the wire: 7 bytes from at, returning where the next byte lies */
static size_t decode_message_header(MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->msg_length[i] = wire[at++]; }
  record->msg_type = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->msg_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Message Header lies on the wire at its own offset */
static void lies_message_header(const MessageHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->msg_length[i]); }
  assert(wire[at + 2] == record->msg_type);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 3 + i] == record->msg_seq_no[i]); }
}

/* what was read of Message Header is what was written, byte for byte */
static void equal_message_header(const MessageHeader *read, const MessageHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->msg_length[i] == written->msg_length[i]); }
  assert(read->msg_type == written->msg_type);
  for (size_t i = 0; i < 4; i++) { assert(read->msg_seq_no[i] == written->msg_seq_no[i]); }
}

/* Message Header: written and read back, then read and written back */
static void check_message_header(void) {
  MessageHeader sent;
  MessageHeader got;
  uint8_t wire[7];
  uint8_t again[7];

  any_message_header(&sent);
  assert(encode_message_header(&sent, wire, 0) == 7);
  lies_message_header(&sent, wire, 0);
  assert(decode_message_header(&got, wire, 0) == 7);
  equal_message_header(&got, &sent);

  for (size_t i = 0; i < 7; i++) { wire[i] = arbitrary(); }
  assert(decode_message_header(&got, wire, 0) == 7);
  assert(encode_message_header(&got, again, 0) == 7);
  for (size_t i = 0; i < 7; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Message: 40 bytes ------------------------------------------------- */

/* The Login message is sent by the trading Member as the initial message used to establish a trading session. It is also used to re-establish a session after a break. */
typedef struct {
  uint8_t protocol_version[2];    /* bytes 0 to 1 */
  uint8_t sender_id[16];          /* bytes 2 to 17 */
  uint8_t password[16];           /* bytes 18 to 33 */
  uint8_t inactivity_timeout[2];  /* bytes 34 to 35 */
  uint8_t atp_seq_no[4];          /* bytes 36 to 39 */
} LoginMessage;

/* any Login Message at all: every byte one the checker chooses */
static void any_login_message(LoginMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->protocol_version[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->sender_id[i] = arbitrary(); }
  for (size_t i = 0; i < 16; i++) { record->password[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->inactivity_timeout[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->atp_seq_no[i] = arbitrary(); }
}

/* Login Message to the wire: 40 bytes from at, returning where the next byte goes */
static size_t encode_login_message(const LoginMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->protocol_version[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->sender_id[i]; }
  for (size_t i = 0; i < 16; i++) { wire[at++] = record->password[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->inactivity_timeout[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->atp_seq_no[i]; }

  return at;
}

/* Login Message off the wire: 40 bytes from at, returning where the next byte lies */
static size_t decode_login_message(LoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->protocol_version[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->sender_id[i] = wire[at++]; }
  for (size_t i = 0; i < 16; i++) { record->password[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->inactivity_timeout[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->atp_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Login Message lies on the wire at its own offset */
static void lies_login_message(const LoginMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->protocol_version[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 2 + i] == record->sender_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(wire[at + 18 + i] == record->password[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 34 + i] == record->inactivity_timeout[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->atp_seq_no[i]); }
}

/* what was read of Login Message is what was written, byte for byte */
static void equal_login_message(const LoginMessage *read, const LoginMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->protocol_version[i] == written->protocol_version[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->sender_id[i] == written->sender_id[i]); }
  for (size_t i = 0; i < 16; i++) { assert(read->password[i] == written->password[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->inactivity_timeout[i] == written->inactivity_timeout[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->atp_seq_no[i] == written->atp_seq_no[i]); }
}

/* Login Message: written and read back, then read and written back */
static void check_login_message(void) {
  LoginMessage sent;
  LoginMessage got;
  uint8_t wire[40];
  uint8_t again[40];

  any_login_message(&sent);
  assert(encode_login_message(&sent, wire, 0) == 40);
  lies_login_message(&sent, wire, 0);
  assert(decode_login_message(&got, wire, 0) == 40);
  equal_login_message(&got, &sent);

  for (size_t i = 0; i < 40; i++) { wire[i] = arbitrary(); }
  assert(decode_login_message(&got, wire, 0) == 40);
  assert(encode_login_message(&got, again, 0) == 40);
  for (size_t i = 0; i < 40; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Response Message: 5 bytes ----------------------------------------- */

/* The Login Response message is sent by Aquis to acknowledge a Login request, and either accept or reject it. */
typedef struct {
  uint8_t result_code;       /* byte 0 */
  uint8_t client_seq_no[4];  /* bytes 1 to 4 */
} LoginResponseMessage;

/* any Login Response Message at all: every byte one the checker chooses */
static void any_login_response_message(LoginResponseMessage *record) {
  record->result_code = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->client_seq_no[i] = arbitrary(); }
}

/* Login Response Message to the wire: 5 bytes from at, returning where the next byte goes */
static size_t encode_login_response_message(const LoginResponseMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->result_code;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->client_seq_no[i]; }

  return at;
}

/* Login Response Message off the wire: 5 bytes from at, returning where the next byte lies */
static size_t decode_login_response_message(LoginResponseMessage *record, const uint8_t *wire, size_t at) {
  record->result_code = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->client_seq_no[i] = wire[at++]; }

  return at;
}

/* every field of Login Response Message lies on the wire at its own offset */
static void lies_login_response_message(const LoginResponseMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->result_code);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->client_seq_no[i]); }
}

/* what was read of Login Response Message is what was written, byte for byte */
static void equal_login_response_message(const LoginResponseMessage *read, const LoginResponseMessage *written) {
  assert(read->result_code == written->result_code);
  for (size_t i = 0; i < 4; i++) { assert(read->client_seq_no[i] == written->client_seq_no[i]); }
}

/* Login Response Message: written and read back, then read and written back */
static void check_login_response_message(void) {
  LoginResponseMessage sent;
  LoginResponseMessage got;
  uint8_t wire[5];
  uint8_t again[5];

  any_login_response_message(&sent);
  assert(encode_login_response_message(&sent, wire, 0) == 5);
  lies_login_response_message(&sent, wire, 0);
  assert(decode_login_response_message(&got, wire, 0) == 5);
  equal_login_response_message(&got, &sent);

  for (size_t i = 0; i < 5; i++) { wire[i] = arbitrary(); }
  assert(decode_login_response_message(&got, wire, 0) == 5);
  assert(encode_login_response_message(&got, again, 0) == 5);
  for (size_t i = 0; i < 5; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logout Message: 33 bytes ------------------------------------------------ */

/* The Logout message is usually sent as a response to the Logout Request. However it may also be sent by Aquis in case of a low sequence number or other protocol violation, or for other reasons. The TCP/IP connection is closed immediately after this message has been sent. */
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

/* ---- Order Add Message: 43 bytes --------------------------------------------- */

/* The Order Add message is sent by the trading Member to enter an order for a particular security. */
typedef struct {
  uint8_t security_id_short[2];  /* bytes 0 to 1 */
  uint8_t order_type;            /* byte 2 */
  uint8_t time_in_force;         /* byte 3 */
  uint8_t side;                  /* byte 4 */
  uint8_t quantity[4];           /* bytes 5 to 8 */
  uint8_t price[8];              /* bytes 9 to 16 */
  uint8_t order_capacity;        /* byte 17 */
  uint8_t account;               /* byte 18 */
  uint8_t user_tag[8];           /* bytes 19 to 26 */
  uint8_t flags;                 /* byte 27 */
  uint8_t table_select_1;        /* byte 28 */
  uint8_t short_code_1[4];       /* bytes 29 to 32 */
  uint8_t table_select_2;        /* byte 33 */
  uint8_t short_code_2[4];       /* bytes 34 to 37 */
  uint8_t table_select_3;        /* byte 38 */
  uint8_t short_code_3[4];       /* bytes 39 to 42 */
} OrderAddMessage;

/* any Order Add Message at all: every byte one the checker chooses */
static void any_order_add_message(OrderAddMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = arbitrary(); }
  record->order_type = arbitrary();
  record->time_in_force = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->order_capacity = arbitrary();
  record->account = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->flags = arbitrary();
  record->table_select_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = arbitrary(); }
  record->table_select_2 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = arbitrary(); }
  record->table_select_3 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = arbitrary(); }
}

/* Order Add Message to the wire: 43 bytes from at, returning where the next byte goes */
static size_t encode_order_add_message(const OrderAddMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id_short[i]; }
  wire[at++] = record->order_type;
  wire[at++] = record->time_in_force;
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->order_capacity;
  wire[at++] = record->account;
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

/* Order Add Message off the wire: 43 bytes from at, returning where the next byte lies */
static size_t decode_order_add_message(OrderAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = wire[at++]; }
  record->order_type = wire[at++];
  record->time_in_force = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->order_capacity = wire[at++];
  record->account = wire[at++];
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
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id_short[i]); }
  assert(wire[at + 2] == record->order_type);
  assert(wire[at + 3] == record->time_in_force);
  assert(wire[at + 4] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->price[i]); }
  assert(wire[at + 17] == record->order_capacity);
  assert(wire[at + 18] == record->account);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->user_tag[i]); }
  assert(wire[at + 27] == record->flags);
  assert(wire[at + 28] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->short_code_1[i]); }
  assert(wire[at + 33] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->short_code_2[i]); }
  assert(wire[at + 38] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->short_code_3[i]); }
}

/* what was read of Order Add Message is what was written, byte for byte */
static void equal_order_add_message(const OrderAddMessage *read, const OrderAddMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id_short[i] == written->security_id_short[i]); }
  assert(read->order_type == written->order_type);
  assert(read->time_in_force == written->time_in_force);
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->order_capacity == written->order_capacity);
  assert(read->account == written->account);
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
  uint8_t wire[43];
  uint8_t again[43];

  any_order_add_message(&sent);
  assert(encode_order_add_message(&sent, wire, 0) == 43);
  lies_order_add_message(&sent, wire, 0);
  assert(decode_order_add_message(&got, wire, 0) == 43);
  equal_order_add_message(&got, &sent);

  for (size_t i = 0; i < 43; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add_message(&got, wire, 0) == 43);
  assert(encode_order_add_message(&got, again, 0) == 43);
  for (size_t i = 0; i < 43; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Add Extended Message: 88 bytes ------------------------------------ */

/* The Order Add Extended message is sent by the trading Member to enter an order for a particular security with additional attributes. */
typedef struct {
  uint8_t security_id_short[2];    /* bytes 0 to 1 */
  uint8_t order_type;              /* byte 2 */
  uint8_t time_in_force;           /* byte 3 */
  uint8_t side;                    /* byte 4 */
  uint8_t quantity[4];             /* bytes 5 to 8 */
  uint8_t price[8];                /* bytes 9 to 16 */
  uint8_t order_capacity;          /* byte 17 */
  uint8_t account;                 /* byte 18 */
  uint8_t user_tag[8];             /* bytes 19 to 26 */
  uint8_t flags;                   /* byte 27 */
  uint8_t table_select_1;          /* byte 28 */
  uint8_t short_code_1[4];         /* bytes 29 to 32 */
  uint8_t table_select_2;          /* byte 33 */
  uint8_t short_code_2[4];         /* bytes 34 to 37 */
  uint8_t table_select_3;          /* byte 38 */
  uint8_t short_code_3[4];         /* bytes 39 to 42 */
  uint8_t display_quantity[4];     /* bytes 43 to 46 */
  uint8_t min_qty[4];              /* bytes 47 to 50 */
  uint8_t extended_order_flags;    /* byte 51 */
  uint8_t reserved_8[8];           /* bytes 52 to 59 */
  uint8_t designated_order_id[8];  /* bytes 60 to 67 */
  uint8_t reserved_2[2];           /* bytes 68 to 69 */
  uint8_t peg_difference[8];       /* bytes 70 to 77 */
  uint8_t display_low_qty[4];      /* bytes 78 to 81 */
  uint8_t display_high_qty[4];     /* bytes 82 to 85 */
  uint8_t order_flags_2[2];        /* bytes 86 to 87 */
} OrderAddExtendedMessage;

/* any Order Add Extended Message at all: every byte one the checker chooses */
static void any_order_add_extended_message(OrderAddExtendedMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = arbitrary(); }
  record->order_type = arbitrary();
  record->time_in_force = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->order_capacity = arbitrary();
  record->account = arbitrary();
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
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->designated_order_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->peg_difference[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_low_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->display_high_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->order_flags_2[i] = arbitrary(); }
}

/* Order Add Extended Message to the wire: 88 bytes from at, returning where the next byte goes */
static size_t encode_order_add_extended_message(const OrderAddExtendedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id_short[i]; }
  wire[at++] = record->order_type;
  wire[at++] = record->time_in_force;
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->order_capacity;
  wire[at++] = record->account;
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
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->designated_order_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->peg_difference[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_low_qty[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->display_high_qty[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->order_flags_2[i]; }

  return at;
}

/* Order Add Extended Message off the wire: 88 bytes from at, returning where the next byte lies */
static size_t decode_order_add_extended_message(OrderAddExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = wire[at++]; }
  record->order_type = wire[at++];
  record->time_in_force = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->order_capacity = wire[at++];
  record->account = wire[at++];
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
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->designated_order_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->peg_difference[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_low_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->display_high_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->order_flags_2[i] = wire[at++]; }

  return at;
}

/* every field of Order Add Extended Message lies on the wire at its own offset */
static void lies_order_add_extended_message(const OrderAddExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id_short[i]); }
  assert(wire[at + 2] == record->order_type);
  assert(wire[at + 3] == record->time_in_force);
  assert(wire[at + 4] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->price[i]); }
  assert(wire[at + 17] == record->order_capacity);
  assert(wire[at + 18] == record->account);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->user_tag[i]); }
  assert(wire[at + 27] == record->flags);
  assert(wire[at + 28] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->short_code_1[i]); }
  assert(wire[at + 33] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->short_code_2[i]); }
  assert(wire[at + 38] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->short_code_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 47 + i] == record->min_qty[i]); }
  assert(wire[at + 51] == record->extended_order_flags);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 52 + i] == record->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 60 + i] == record->designated_order_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 68 + i] == record->reserved_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 70 + i] == record->peg_difference[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 78 + i] == record->display_low_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 82 + i] == record->display_high_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 86 + i] == record->order_flags_2[i]); }
}

/* what was read of Order Add Extended Message is what was written, byte for byte */
static void equal_order_add_extended_message(const OrderAddExtendedMessage *read, const OrderAddExtendedMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id_short[i] == written->security_id_short[i]); }
  assert(read->order_type == written->order_type);
  assert(read->time_in_force == written->time_in_force);
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->order_capacity == written->order_capacity);
  assert(read->account == written->account);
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
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->designated_order_id[i] == written->designated_order_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->peg_difference[i] == written->peg_difference[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_low_qty[i] == written->display_low_qty[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->display_high_qty[i] == written->display_high_qty[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->order_flags_2[i] == written->order_flags_2[i]); }
}

/* Order Add Extended Message: written and read back, then read and written back */
static void check_order_add_extended_message(void) {
  OrderAddExtendedMessage sent;
  OrderAddExtendedMessage got;
  uint8_t wire[88];
  uint8_t again[88];

  any_order_add_extended_message(&sent);
  assert(encode_order_add_extended_message(&sent, wire, 0) == 88);
  lies_order_add_extended_message(&sent, wire, 0);
  assert(decode_order_add_extended_message(&got, wire, 0) == 88);
  equal_order_add_extended_message(&got, &sent);

  for (size_t i = 0; i < 88; i++) { wire[i] = arbitrary(); }
  assert(decode_order_add_extended_message(&got, wire, 0) == 88);
  assert(encode_order_add_extended_message(&got, again, 0) == 88);
  for (size_t i = 0; i < 88; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Cancel Message: 28 bytes ------------------------------------------ */

/* The Order Cancel message is sent when a user wishes to cancel an open order. */
typedef struct {
  uint8_t order_ref[4];     /* bytes 0 to 3 */
  uint8_t user_tag[8];      /* bytes 4 to 11 */
  uint8_t flags;            /* byte 12 */
  uint8_t table_select_1;   /* byte 13 */
  uint8_t short_code_1[4];  /* bytes 14 to 17 */
  uint8_t table_select_2;   /* byte 18 */
  uint8_t short_code_2[4];  /* bytes 19 to 22 */
  uint8_t table_select_3;   /* byte 23 */
  uint8_t short_code_3[4];  /* bytes 24 to 27 */
} OrderCancelMessage;

/* any Order Cancel Message at all: every byte one the checker chooses */
static void any_order_cancel_message(OrderCancelMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->flags = arbitrary();
  record->table_select_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = arbitrary(); }
  record->table_select_2 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = arbitrary(); }
  record->table_select_3 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = arbitrary(); }
}

/* Order Cancel Message to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_order_cancel_message(const OrderCancelMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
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

/* Order Cancel Message off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_order_cancel_message(OrderCancelMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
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
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->user_tag[i]); }
  assert(wire[at + 12] == record->flags);
  assert(wire[at + 13] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 14 + i] == record->short_code_1[i]); }
  assert(wire[at + 18] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 19 + i] == record->short_code_2[i]); }
  assert(wire[at + 23] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->short_code_3[i]); }
}

/* what was read of Order Cancel Message is what was written, byte for byte */
static void equal_order_cancel_message(const OrderCancelMessage *read, const OrderCancelMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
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
  uint8_t wire[28];
  uint8_t again[28];

  any_order_cancel_message(&sent);
  assert(encode_order_cancel_message(&sent, wire, 0) == 28);
  lies_order_cancel_message(&sent, wire, 0);
  assert(decode_order_cancel_message(&got, wire, 0) == 28);
  equal_order_cancel_message(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_order_cancel_message(&got, wire, 0) == 28);
  assert(encode_order_cancel_message(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modify Message: 41 bytes ------------------------------------------ */

/* The Order Modify message is sent when a user wishes to modify an open order. Order quantity and/or limit price may be modified. Both values must be included, even if one of them is unchanged. */
typedef struct {
  uint8_t order_ref[4];     /* bytes 0 to 3 */
  uint8_t price[8];         /* bytes 4 to 11 */
  uint8_t quantity[4];      /* bytes 12 to 15 */
  uint8_t user_tag[8];      /* bytes 16 to 23 */
  uint8_t flags;            /* byte 24 */
  uint8_t table_select_1;   /* byte 25 */
  uint8_t short_code_1[4];  /* bytes 26 to 29 */
  uint8_t table_select_2;   /* byte 30 */
  uint8_t short_code_2[4];  /* bytes 31 to 34 */
  uint8_t table_select_3;   /* byte 35 */
  uint8_t short_code_3[4];  /* bytes 36 to 39 */
  uint8_t order_capacity;   /* byte 40 */
} OrderModifyMessage;

/* any Order Modify Message at all: every byte one the checker chooses */
static void any_order_modify_message(OrderModifyMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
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

/* Order Modify Message to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_order_modify_message(const OrderModifyMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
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

/* Order Modify Message off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_order_modify_message(OrderModifyMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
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
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->user_tag[i]); }
  assert(wire[at + 24] == record->flags);
  assert(wire[at + 25] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->short_code_1[i]); }
  assert(wire[at + 30] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->short_code_2[i]); }
  assert(wire[at + 35] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->short_code_3[i]); }
  assert(wire[at + 40] == record->order_capacity);
}

/* what was read of Order Modify Message is what was written, byte for byte */
static void equal_order_modify_message(const OrderModifyMessage *read, const OrderModifyMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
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
  uint8_t wire[41];
  uint8_t again[41];

  any_order_modify_message(&sent);
  assert(encode_order_modify_message(&sent, wire, 0) == 41);
  lies_order_modify_message(&sent, wire, 0);
  assert(decode_order_modify_message(&got, wire, 0) == 41);
  equal_order_modify_message(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify_message(&got, wire, 0) == 41);
  assert(encode_order_modify_message(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- Order Modify Extended Message: 57 bytes --------------------------------- */

/* The Order Modify Extended message is sent when a user wants to modify an open Order Add Extended. All values must be included, even if some are unchanged. */
typedef struct {
  uint8_t order_ref[4];         /* bytes 0 to 3 */
  uint8_t price[8];             /* bytes 4 to 11 */
  uint8_t quantity[4];          /* bytes 12 to 15 */
  uint8_t user_tag[8];          /* bytes 16 to 23 */
  uint8_t flags;                /* byte 24 */
  uint8_t table_select_1;       /* byte 25 */
  uint8_t short_code_1[4];      /* bytes 26 to 29 */
  uint8_t table_select_2;       /* byte 30 */
  uint8_t short_code_2[4];      /* bytes 31 to 34 */
  uint8_t table_select_3;       /* byte 35 */
  uint8_t short_code_3[4];      /* bytes 36 to 39 */
  uint8_t order_capacity;       /* byte 40 */
  uint8_t display_quantity[4];  /* bytes 41 to 44 */
  uint8_t min_qty[4];           /* bytes 45 to 48 */
  uint8_t reserved_8[8];        /* bytes 49 to 56 */
} OrderModifyExtendedMessage;

/* any Order Modify Extended Message at all: every byte one the checker chooses */
static void any_order_modify_extended_message(OrderModifyExtendedMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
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
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = arbitrary(); }
}

/* Order Modify Extended Message to the wire: 57 bytes from at, returning where the next byte goes */
static size_t encode_order_modify_extended_message(const OrderModifyExtendedMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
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
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->reserved_8[i]; }

  return at;
}

/* Order Modify Extended Message off the wire: 57 bytes from at, returning where the next byte lies */
static size_t decode_order_modify_extended_message(OrderModifyExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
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
  for (size_t i = 0; i < 8; i++) { record->reserved_8[i] = wire[at++]; }

  return at;
}

/* every field of Order Modify Extended Message lies on the wire at its own offset */
static void lies_order_modify_extended_message(const OrderModifyExtendedMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->user_tag[i]); }
  assert(wire[at + 24] == record->flags);
  assert(wire[at + 25] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 26 + i] == record->short_code_1[i]); }
  assert(wire[at + 30] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 31 + i] == record->short_code_2[i]); }
  assert(wire[at + 35] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 36 + i] == record->short_code_3[i]); }
  assert(wire[at + 40] == record->order_capacity);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 41 + i] == record->display_quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 45 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 49 + i] == record->reserved_8[i]); }
}

/* what was read of Order Modify Extended Message is what was written, byte for byte */
static void equal_order_modify_extended_message(const OrderModifyExtendedMessage *read, const OrderModifyExtendedMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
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
  for (size_t i = 0; i < 8; i++) { assert(read->reserved_8[i] == written->reserved_8[i]); }
}

/* Order Modify Extended Message: written and read back, then read and written back */
static void check_order_modify_extended_message(void) {
  OrderModifyExtendedMessage sent;
  OrderModifyExtendedMessage got;
  uint8_t wire[57];
  uint8_t again[57];

  any_order_modify_extended_message(&sent);
  assert(encode_order_modify_extended_message(&sent, wire, 0) == 57);
  lies_order_modify_extended_message(&sent, wire, 0);
  assert(decode_order_modify_extended_message(&got, wire, 0) == 57);
  equal_order_modify_extended_message(&got, &sent);

  for (size_t i = 0; i < 57; i++) { wire[i] = arbitrary(); }
  assert(decode_order_modify_extended_message(&got, wire, 0) == 57);
  assert(encode_order_modify_extended_message(&got, again, 0) == 57);
  for (size_t i = 0; i < 57; i++) { assert(again[i] == wire[i]); }
}

/* ---- Iceberg Order Refresh Message: 16 bytes --------------------------------- */

/* Aquis sends an Iceberg Order Refresh message to notify the Member when an iceberg order is refreshed from the non-displayed reserve quantity. */
typedef struct {
  uint8_t order_ref[4];        /* bytes 0 to 3 */
  uint8_t orig_aqx_ord_id[4];  /* bytes 4 to 7 */
  uint8_t new_aqx_ord_id[4];   /* bytes 8 to 11 */
  uint8_t quantity[4];         /* bytes 12 to 15 */
} IcebergOrderRefreshMessage;

/* any Iceberg Order Refresh Message at all: every byte one the checker chooses */
static void any_iceberg_order_refresh_message(IcebergOrderRefreshMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->orig_aqx_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->new_aqx_ord_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
}

/* Iceberg Order Refresh Message to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_iceberg_order_refresh_message(const IcebergOrderRefreshMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->orig_aqx_ord_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->new_aqx_ord_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Iceberg Order Refresh Message off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_iceberg_order_refresh_message(IcebergOrderRefreshMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->orig_aqx_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->new_aqx_ord_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Iceberg Order Refresh Message lies on the wire at its own offset */
static void lies_iceberg_order_refresh_message(const IcebergOrderRefreshMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->orig_aqx_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->new_aqx_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->quantity[i]); }
}

/* what was read of Iceberg Order Refresh Message is what was written, byte for byte */
static void equal_iceberg_order_refresh_message(const IcebergOrderRefreshMessage *read, const IcebergOrderRefreshMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->orig_aqx_ord_id[i] == written->orig_aqx_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->new_aqx_ord_id[i] == written->new_aqx_ord_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Iceberg Order Refresh Message: written and read back, then read and written back */
static void check_iceberg_order_refresh_message(void) {
  IcebergOrderRefreshMessage sent;
  IcebergOrderRefreshMessage got;
  uint8_t wire[16];
  uint8_t again[16];

  any_iceberg_order_refresh_message(&sent);
  assert(encode_iceberg_order_refresh_message(&sent, wire, 0) == 16);
  lies_iceberg_order_refresh_message(&sent, wire, 0);
  assert(decode_iceberg_order_refresh_message(&got, wire, 0) == 16);
  equal_iceberg_order_refresh_message(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_iceberg_order_refresh_message(&got, wire, 0) == 16);
  assert(encode_iceberg_order_refresh_message(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Capture Message: 27 bytes ----------------------------------------- */

/* Aquis uses a Trade Capture Report message for the purposes of allowing members to submit Large In Scale (LIS) and Benchmark Cross trades to the exchange. */
typedef struct {
  uint8_t quantity[4];          /* bytes 0 to 3 */
  uint8_t price[8];             /* bytes 4 to 11 */
  uint8_t security_id_long[4];  /* bytes 12 to 15 */
  uint8_t trade_capture_type;   /* byte 16 */
  uint8_t trade_capture_flags;  /* byte 17 */
  uint8_t account;              /* byte 18 */
  uint8_t user_tag[8];          /* bytes 19 to 26 */
} TradeCaptureMessage;

/* any Trade Capture Message at all: every byte one the checker chooses */
static void any_trade_capture_message(TradeCaptureMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = arbitrary(); }
  record->trade_capture_type = arbitrary();
  record->trade_capture_flags = arbitrary();
  record->account = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
}

/* Trade Capture Message to the wire: 27 bytes from at, returning where the next byte goes */
static size_t encode_trade_capture_message(const TradeCaptureMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->security_id_long[i]; }
  wire[at++] = record->trade_capture_type;
  wire[at++] = record->trade_capture_flags;
  wire[at++] = record->account;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }

  return at;
}

/* Trade Capture Message off the wire: 27 bytes from at, returning where the next byte lies */
static size_t decode_trade_capture_message(TradeCaptureMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->security_id_long[i] = wire[at++]; }
  record->trade_capture_type = wire[at++];
  record->trade_capture_flags = wire[at++];
  record->account = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }

  return at;
}

/* every field of Trade Capture Message lies on the wire at its own offset */
static void lies_trade_capture_message(const TradeCaptureMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->security_id_long[i]); }
  assert(wire[at + 16] == record->trade_capture_type);
  assert(wire[at + 17] == record->trade_capture_flags);
  assert(wire[at + 18] == record->account);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->user_tag[i]); }
}

/* what was read of Trade Capture Message is what was written, byte for byte */
static void equal_trade_capture_message(const TradeCaptureMessage *read, const TradeCaptureMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->security_id_long[i] == written->security_id_long[i]); }
  assert(read->trade_capture_type == written->trade_capture_type);
  assert(read->trade_capture_flags == written->trade_capture_flags);
  assert(read->account == written->account);
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
}

/* Trade Capture Message: written and read back, then read and written back */
static void check_trade_capture_message(void) {
  TradeCaptureMessage sent;
  TradeCaptureMessage got;
  uint8_t wire[27];
  uint8_t again[27];

  any_trade_capture_message(&sent);
  assert(encode_trade_capture_message(&sent, wire, 0) == 27);
  lies_trade_capture_message(&sent, wire, 0);
  assert(decode_trade_capture_message(&got, wire, 0) == 27);
  equal_trade_capture_message(&got, &sent);

  for (size_t i = 0; i < 27; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_capture_message(&got, wire, 0) == 27);
  assert(encode_trade_capture_message(&got, again, 0) == 27);
  for (size_t i = 0; i < 27; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Capture Response Message: 19 bytes -------------------------------- */

/* Aquis sends a Trade Capture Response Message to accept or reject a Trade Capture Message. */
typedef struct {
  uint8_t status;          /* byte 0 */
  uint8_t trade_ref[4];    /* bytes 1 to 4 */
  uint8_t request_ref[4];  /* bytes 5 to 8 */
  uint8_t user_tag[8];     /* bytes 9 to 16 */
  uint8_t reserved_2[2];   /* bytes 17 to 18 */
} TradeCaptureResponseMessage;

/* any Trade Capture Response Message at all: every byte one the checker chooses */
static void any_trade_capture_response_message(TradeCaptureResponseMessage *record) {
  record->status = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->request_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = arbitrary(); }
}

/* Trade Capture Response Message to the wire: 19 bytes from at, returning where the next byte goes */
static size_t encode_trade_capture_response_message(const TradeCaptureResponseMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->status;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->request_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->reserved_2[i]; }

  return at;
}

/* Trade Capture Response Message off the wire: 19 bytes from at, returning where the next byte lies */
static size_t decode_trade_capture_response_message(TradeCaptureResponseMessage *record, const uint8_t *wire, size_t at) {
  record->status = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->request_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->reserved_2[i] = wire[at++]; }

  return at;
}

/* every field of Trade Capture Response Message lies on the wire at its own offset */
static void lies_trade_capture_response_message(const TradeCaptureResponseMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->status);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->trade_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->request_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->user_tag[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 17 + i] == record->reserved_2[i]); }
}

/* what was read of Trade Capture Response Message is what was written, byte for byte */
static void equal_trade_capture_response_message(const TradeCaptureResponseMessage *read, const TradeCaptureResponseMessage *written) {
  assert(read->status == written->status);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->request_ref[i] == written->request_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->reserved_2[i] == written->reserved_2[i]); }
}

/* Trade Capture Response Message: written and read back, then read and written back */
static void check_trade_capture_response_message(void) {
  TradeCaptureResponseMessage sent;
  TradeCaptureResponseMessage got;
  uint8_t wire[19];
  uint8_t again[19];

  any_trade_capture_response_message(&sent);
  assert(encode_trade_capture_response_message(&sent, wire, 0) == 19);
  lies_trade_capture_response_message(&sent, wire, 0);
  assert(decode_trade_capture_response_message(&got, wire, 0) == 19);
  equal_trade_capture_response_message(&got, &sent);

  for (size_t i = 0; i < 19; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_capture_response_message(&got, wire, 0) == 19);
  assert(encode_trade_capture_response_message(&got, again, 0) == 19);
  for (size_t i = 0; i < 19; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Message: 42 bytes ------------------------------------------------- */

/* The Trade message is published by Aquis when an order executes. The Trade message is also used to communicate indicative trade reports at lock time for Market at Close orders, and matched firm VWAP orders beginning their crossing duration. */
typedef struct {
  uint8_t order_ref[4];          /* bytes 0 to 3 */
  uint8_t quantity[4];           /* bytes 4 to 7 */
  uint8_t price[8];              /* bytes 8 to 15 */
  uint8_t side;                  /* byte 16 */
  uint8_t trade_ref[4];          /* bytes 17 to 20 */
  uint8_t ccp_code;              /* byte 21 */
  uint8_t liq_indicator;         /* byte 22 */
  uint8_t security_id_short[2];  /* bytes 23 to 24 */
  uint8_t trade_timestamp[8];    /* bytes 25 to 32 */
  uint8_t user_tag[8];           /* bytes 33 to 40 */
  uint8_t trade_flags;           /* byte 41 */
} TradeMessage;

/* any Trade Message at all: every byte one the checker chooses */
static void any_trade_message(TradeMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  record->ccp_code = arbitrary();
  record->liq_indicator = arbitrary();
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->trade_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->trade_flags = arbitrary();
}

/* Trade Message to the wire: 42 bytes from at, returning where the next byte goes */
static size_t encode_trade_message(const TradeMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  wire[at++] = record->ccp_code;
  wire[at++] = record->liq_indicator;
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id_short[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->trade_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->trade_flags;

  return at;
}

/* Trade Message off the wire: 42 bytes from at, returning where the next byte lies */
static size_t decode_trade_message(TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  record->ccp_code = wire[at++];
  record->liq_indicator = wire[at++];
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->trade_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->trade_flags = wire[at++];

  return at;
}

/* every field of Trade Message lies on the wire at its own offset */
static void lies_trade_message(const TradeMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->trade_ref[i]); }
  assert(wire[at + 21] == record->ccp_code);
  assert(wire[at + 22] == record->liq_indicator);
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 23 + i] == record->security_id_short[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 25 + i] == record->trade_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 33 + i] == record->user_tag[i]); }
  assert(wire[at + 41] == record->trade_flags);
}

/* what was read of Trade Message is what was written, byte for byte */
static void equal_trade_message(const TradeMessage *read, const TradeMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  assert(read->ccp_code == written->ccp_code);
  assert(read->liq_indicator == written->liq_indicator);
  for (size_t i = 0; i < 2; i++) { assert(read->security_id_short[i] == written->security_id_short[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->trade_timestamp[i] == written->trade_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->trade_flags == written->trade_flags);
}

/* Trade Message: written and read back, then read and written back */
static void check_trade_message(void) {
  TradeMessage sent;
  TradeMessage got;
  uint8_t wire[42];
  uint8_t again[42];

  any_trade_message(&sent);
  assert(encode_trade_message(&sent, wire, 0) == 42);
  lies_trade_message(&sent, wire, 0);
  assert(decode_trade_message(&got, wire, 0) == 42);
  equal_trade_message(&got, &sent);

  for (size_t i = 0; i < 42; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_message(&got, wire, 0) == 42);
  assert(encode_trade_message(&got, again, 0) == 42);
  for (size_t i = 0; i < 42; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade Bust Message: 29 bytes -------------------------------------------- */

/* If a trade is invalidated, a Trade Bust message is sent to notify the trading Member. */
typedef struct {
  uint8_t order_ref[4];       /* bytes 0 to 3 */
  uint8_t quantity[4];        /* bytes 4 to 7 */
  uint8_t price[8];           /* bytes 8 to 15 */
  uint8_t side;               /* byte 16 */
  uint8_t trade_ref[4];       /* bytes 17 to 20 */
  uint8_t bust_timestamp[8];  /* bytes 21 to 28 */
} TradeBustMessage;

/* any Trade Bust Message at all: every byte one the checker chooses */
static void any_trade_bust_message(TradeBustMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->bust_timestamp[i] = arbitrary(); }
}

/* Trade Bust Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_trade_bust_message(const TradeBustMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->trade_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->bust_timestamp[i]; }

  return at;
}

/* Trade Bust Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_trade_bust_message(TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->trade_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->bust_timestamp[i] = wire[at++]; }

  return at;
}

/* every field of Trade Bust Message lies on the wire at its own offset */
static void lies_trade_bust_message(const TradeBustMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->price[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 17 + i] == record->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 21 + i] == record->bust_timestamp[i]); }
}

/* what was read of Trade Bust Message is what was written, byte for byte */
static void equal_trade_bust_message(const TradeBustMessage *read, const TradeBustMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->trade_ref[i] == written->trade_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->bust_timestamp[i] == written->bust_timestamp[i]); }
}

/* Trade Bust Message: written and read back, then read and written back */
static void check_trade_bust_message(void) {
  TradeBustMessage sent;
  TradeBustMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_trade_bust_message(&sent);
  assert(encode_trade_bust_message(&sent, wire, 0) == 29);
  lies_trade_bust_message(&sent, wire, 0);
  assert(decode_trade_bust_message(&got, wire, 0) == 29);
  equal_trade_bust_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_trade_bust_message(&got, wire, 0) == 29);
  assert(encode_trade_bust_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ioi Add Message: 99 bytes ----------------------------------------------- */

/* IOI to send a conditional into the AMP or AVM. Expect a response using Order Add Response Message. IOIs can be cancelled and modified using Order Modify and Order Cancel. */
typedef struct {
  uint8_t security_id_short[2];   /* bytes 0 to 1 */
  uint8_t ioi_order_type;         /* byte 2 */
  uint8_t time_in_force;          /* byte 3 */
  uint8_t side;                   /* byte 4 */
  uint8_t quantity[4];            /* bytes 5 to 8 */
  uint8_t price[8];               /* bytes 9 to 16 */
  uint8_t order_capacity;         /* byte 17 */
  uint8_t account;                /* byte 18 */
  uint8_t user_tag[8];            /* bytes 19 to 26 */
  uint8_t flags;                  /* byte 27 */
  uint8_t table_select_1;         /* byte 28 */
  uint8_t short_code_1[4];        /* bytes 29 to 32 */
  uint8_t table_select_2;         /* byte 33 */
  uint8_t short_code_2[4];        /* bytes 34 to 37 */
  uint8_t table_select_3;         /* byte 38 */
  uint8_t short_code_3[4];        /* bytes 39 to 42 */
  uint8_t min_qty[4];             /* bytes 43 to 46 */
  uint8_t ioi_extended_flags;     /* byte 47 */
  uint8_t optim_x_universe;       /* byte 48 */
  uint8_t blotter_blacklist[50];  /* bytes 49 to 98 */
} IoiAddMessage;

/* any Ioi Add Message at all: every byte one the checker chooses */
static void any_ioi_add_message(IoiAddMessage *record) {
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = arbitrary(); }
  record->ioi_order_type = arbitrary();
  record->time_in_force = arbitrary();
  record->side = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  record->order_capacity = arbitrary();
  record->account = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->flags = arbitrary();
  record->table_select_1 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = arbitrary(); }
  record->table_select_2 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = arbitrary(); }
  record->table_select_3 = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  record->ioi_extended_flags = arbitrary();
  record->optim_x_universe = arbitrary();
  for (size_t i = 0; i < 50; i++) { record->blotter_blacklist[i] = arbitrary(); }
}

/* Ioi Add Message to the wire: 99 bytes from at, returning where the next byte goes */
static size_t encode_ioi_add_message(const IoiAddMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->security_id_short[i]; }
  wire[at++] = record->ioi_order_type;
  wire[at++] = record->time_in_force;
  wire[at++] = record->side;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  wire[at++] = record->order_capacity;
  wire[at++] = record->account;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->flags;
  wire[at++] = record->table_select_1;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_1[i]; }
  wire[at++] = record->table_select_2;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_2[i]; }
  wire[at++] = record->table_select_3;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->short_code_3[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  wire[at++] = record->ioi_extended_flags;
  wire[at++] = record->optim_x_universe;
  for (size_t i = 0; i < 50; i++) { wire[at++] = record->blotter_blacklist[i]; }

  return at;
}

/* Ioi Add Message off the wire: 99 bytes from at, returning where the next byte lies */
static size_t decode_ioi_add_message(IoiAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->security_id_short[i] = wire[at++]; }
  record->ioi_order_type = wire[at++];
  record->time_in_force = wire[at++];
  record->side = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  record->order_capacity = wire[at++];
  record->account = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->flags = wire[at++];
  record->table_select_1 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_1[i] = wire[at++]; }
  record->table_select_2 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_2[i] = wire[at++]; }
  record->table_select_3 = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->short_code_3[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  record->ioi_extended_flags = wire[at++];
  record->optim_x_universe = wire[at++];
  for (size_t i = 0; i < 50; i++) { record->blotter_blacklist[i] = wire[at++]; }

  return at;
}

/* every field of Ioi Add Message lies on the wire at its own offset */
static void lies_ioi_add_message(const IoiAddMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->security_id_short[i]); }
  assert(wire[at + 2] == record->ioi_order_type);
  assert(wire[at + 3] == record->time_in_force);
  assert(wire[at + 4] == record->side);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->price[i]); }
  assert(wire[at + 17] == record->order_capacity);
  assert(wire[at + 18] == record->account);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 19 + i] == record->user_tag[i]); }
  assert(wire[at + 27] == record->flags);
  assert(wire[at + 28] == record->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 29 + i] == record->short_code_1[i]); }
  assert(wire[at + 33] == record->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 34 + i] == record->short_code_2[i]); }
  assert(wire[at + 38] == record->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 39 + i] == record->short_code_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 43 + i] == record->min_qty[i]); }
  assert(wire[at + 47] == record->ioi_extended_flags);
  assert(wire[at + 48] == record->optim_x_universe);
  for (size_t i = 0; i < 50; i++) { assert(wire[at + 49 + i] == record->blotter_blacklist[i]); }
}

/* what was read of Ioi Add Message is what was written, byte for byte */
static void equal_ioi_add_message(const IoiAddMessage *read, const IoiAddMessage *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->security_id_short[i] == written->security_id_short[i]); }
  assert(read->ioi_order_type == written->ioi_order_type);
  assert(read->time_in_force == written->time_in_force);
  assert(read->side == written->side);
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  assert(read->order_capacity == written->order_capacity);
  assert(read->account == written->account);
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->flags == written->flags);
  assert(read->table_select_1 == written->table_select_1);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_1[i] == written->short_code_1[i]); }
  assert(read->table_select_2 == written->table_select_2);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_2[i] == written->short_code_2[i]); }
  assert(read->table_select_3 == written->table_select_3);
  for (size_t i = 0; i < 4; i++) { assert(read->short_code_3[i] == written->short_code_3[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  assert(read->ioi_extended_flags == written->ioi_extended_flags);
  assert(read->optim_x_universe == written->optim_x_universe);
  for (size_t i = 0; i < 50; i++) { assert(read->blotter_blacklist[i] == written->blotter_blacklist[i]); }
}

/* Ioi Add Message: written and read back, then read and written back */
static void check_ioi_add_message(void) {
  IoiAddMessage sent;
  IoiAddMessage got;
  uint8_t wire[99];
  uint8_t again[99];

  any_ioi_add_message(&sent);
  assert(encode_ioi_add_message(&sent, wire, 0) == 99);
  lies_ioi_add_message(&sent, wire, 0);
  assert(decode_ioi_add_message(&got, wire, 0) == 99);
  equal_ioi_add_message(&got, &sent);

  for (size_t i = 0; i < 99; i++) { wire[i] = arbitrary(); }
  assert(decode_ioi_add_message(&got, wire, 0) == 99);
  assert(encode_ioi_add_message(&got, again, 0) == 99);
  for (size_t i = 0; i < 99; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ioi Invite Message: 36 bytes -------------------------------------------- */

/* Message from Aquis to the member indicating a firm up invite. The invite will expire 300ms after the value in the timestamp field. */
typedef struct {
  uint8_t order_ref[4];         /* bytes 0 to 3 */
  uint8_t price[8];             /* bytes 4 to 11 */
  uint8_t quantity[4];          /* bytes 12 to 15 */
  uint8_t min_qty[4];           /* bytes 16 to 19 */
  uint8_t invite_timestamp[8];  /* bytes 20 to 27 */
  uint8_t user_tag[8];          /* bytes 28 to 35 */
} IoiInviteMessage;

/* any Ioi Invite Message at all: every byte one the checker chooses */
static void any_ioi_invite_message(IoiInviteMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->invite_timestamp[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
}

/* Ioi Invite Message to the wire: 36 bytes from at, returning where the next byte goes */
static size_t encode_ioi_invite_message(const IoiInviteMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->invite_timestamp[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }

  return at;
}

/* Ioi Invite Message off the wire: 36 bytes from at, returning where the next byte lies */
static size_t decode_ioi_invite_message(IoiInviteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->invite_timestamp[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }

  return at;
}

/* every field of Ioi Invite Message lies on the wire at its own offset */
static void lies_ioi_invite_message(const IoiInviteMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->invite_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 28 + i] == record->user_tag[i]); }
}

/* what was read of Ioi Invite Message is what was written, byte for byte */
static void equal_ioi_invite_message(const IoiInviteMessage *read, const IoiInviteMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->invite_timestamp[i] == written->invite_timestamp[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
}

/* Ioi Invite Message: written and read back, then read and written back */
static void check_ioi_invite_message(void) {
  IoiInviteMessage sent;
  IoiInviteMessage got;
  uint8_t wire[36];
  uint8_t again[36];

  any_ioi_invite_message(&sent);
  assert(encode_ioi_invite_message(&sent, wire, 0) == 36);
  lies_ioi_invite_message(&sent, wire, 0);
  assert(decode_ioi_invite_message(&got, wire, 0) == 36);
  equal_ioi_invite_message(&got, &sent);

  for (size_t i = 0; i < 36; i++) { wire[i] = arbitrary(); }
  assert(decode_ioi_invite_message(&got, wire, 0) == 36);
  assert(encode_ioi_invite_message(&got, again, 0) == 36);
  for (size_t i = 0; i < 36; i++) { assert(again[i] == wire[i]); }
}

/* ---- Ioi Firmup Message: 29 bytes -------------------------------------------- */

/* Firm up message to be used as a response to an invite. */
typedef struct {
  uint8_t order_ref[4];   /* bytes 0 to 3 */
  uint8_t price[8];       /* bytes 4 to 11 */
  uint8_t quantity[4];    /* bytes 12 to 15 */
  uint8_t min_qty[4];     /* bytes 16 to 19 */
  uint8_t user_tag[8];    /* bytes 20 to 27 */
  uint8_t time_in_force;  /* byte 28 */
} IoiFirmupMessage;

/* any Ioi Firmup Message at all: every byte one the checker chooses */
static void any_ioi_firmup_message(IoiFirmupMessage *record) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = arbitrary(); }
  record->time_in_force = arbitrary();
}

/* Ioi Firmup Message to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_ioi_firmup_message(const IoiFirmupMessage *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->order_ref[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->min_qty[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->user_tag[i]; }
  wire[at++] = record->time_in_force;

  return at;
}

/* Ioi Firmup Message off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_ioi_firmup_message(IoiFirmupMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { record->order_ref[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->min_qty[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->user_tag[i] = wire[at++]; }
  record->time_in_force = wire[at++];

  return at;
}

/* every field of Ioi Firmup Message lies on the wire at its own offset */
static void lies_ioi_firmup_message(const IoiFirmupMessage *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 0 + i] == record->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 4 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 12 + i] == record->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 16 + i] == record->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 20 + i] == record->user_tag[i]); }
  assert(wire[at + 28] == record->time_in_force);
}

/* what was read of Ioi Firmup Message is what was written, byte for byte */
static void equal_ioi_firmup_message(const IoiFirmupMessage *read, const IoiFirmupMessage *written) {
  for (size_t i = 0; i < 4; i++) { assert(read->order_ref[i] == written->order_ref[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->min_qty[i] == written->min_qty[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->user_tag[i] == written->user_tag[i]); }
  assert(read->time_in_force == written->time_in_force);
}

/* Ioi Firmup Message: written and read back, then read and written back */
static void check_ioi_firmup_message(void) {
  IoiFirmupMessage sent;
  IoiFirmupMessage got;
  uint8_t wire[29];
  uint8_t again[29];

  any_ioi_firmup_message(&sent);
  assert(encode_ioi_firmup_message(&sent, wire, 0) == 29);
  lies_ioi_firmup_message(&sent, wire, 0);
  assert(decode_ioi_firmup_message(&got, wire, 0) == 29);
  equal_ioi_firmup_message(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_ioi_firmup_message(&got, wire, 0) == 29);
  assert(encode_ioi_firmup_message(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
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
  check_iceberg_order_refresh_message();
  check_trade_capture_message();
  check_trade_capture_response_message();
  check_trade_message();
  check_trade_bust_message();
  check_ioi_add_message();
  check_ioi_invite_message();
  check_ioi_firmup_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
