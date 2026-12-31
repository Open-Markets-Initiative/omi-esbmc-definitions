// bitnomial/bitnomialexchange/pricefeed/BitnomialExchange_Pricefeed_v4.c
/*
 * Bitnomial Pricefeed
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
 *   - the dispatch that chooses a message by its type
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

/* ---- Btp Header: 12 bytes ---------------------------------------------------- */

/* Btp header, carried by every message: it describes how the body is encoded */
typedef struct {
  uint8_t protocol_id[2];    /* bytes 0 to 1 */
  uint8_t version[2];        /* bytes 2 to 3 */
  uint8_t sequence_id[4];    /* bytes 4 to 7 */
  uint8_t body_encoding[2];  /* bytes 8 to 9 */
  uint8_t body_length[2];    /* bytes 10 to 11 */
} BtpHeader;

/* any Btp Header at all: every byte one the checker chooses */
static void any_btp_header(BtpHeader *record) {
  for (size_t i = 0; i < 2; i++) { record->protocol_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->version[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->sequence_id[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->body_encoding[i] = arbitrary(); }
  for (size_t i = 0; i < 2; i++) { record->body_length[i] = arbitrary(); }
}

/* Btp Header to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_btp_header(const BtpHeader *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->protocol_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->version[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->sequence_id[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->body_encoding[i]; }
  for (size_t i = 0; i < 2; i++) { wire[at++] = record->body_length[i]; }

  return at;
}

/* Btp Header off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_btp_header(BtpHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { record->protocol_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->version[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->sequence_id[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->body_encoding[i] = wire[at++]; }
  for (size_t i = 0; i < 2; i++) { record->body_length[i] = wire[at++]; }

  return at;
}

/* every field of Btp Header lies on the wire at its own offset */
static void lies_btp_header(const BtpHeader *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 0 + i] == record->protocol_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 2 + i] == record->version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 4 + i] == record->sequence_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 8 + i] == record->body_encoding[i]); }
  for (size_t i = 0; i < 2; i++) { assert(wire[at + 10 + i] == record->body_length[i]); }
}

/* what was read of Btp Header is what was written, byte for byte */
static void equal_btp_header(const BtpHeader *read, const BtpHeader *written) {
  for (size_t i = 0; i < 2; i++) { assert(read->protocol_id[i] == written->protocol_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->version[i] == written->version[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->sequence_id[i] == written->sequence_id[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->body_encoding[i] == written->body_encoding[i]); }
  for (size_t i = 0; i < 2; i++) { assert(read->body_length[i] == written->body_length[i]); }
}

/* Btp Header: written and read back, then read and written back */
static void check_btp_header(void) {
  BtpHeader sent;
  BtpHeader got;
  uint8_t wire[12];
  uint8_t again[12];

  any_btp_header(&sent);
  assert(encode_btp_header(&sent, wire, 0) == 12);
  lies_btp_header(&sent, wire, 0);
  assert(decode_btp_header(&got, wire, 0) == 12);
  equal_btp_header(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_btp_header(&got, wire, 0) == 12);
  assert(encode_btp_header(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- List Products Request: 8 bytes ------------------------------------------ */

/* List Products request (BTP version 4 onward): asks for the products currently available for subscription, answered with one Product Listing per product and a Product Listing End */
typedef struct {
  uint8_t list_products_id[8];  /* bytes 0 to 7 */
} ListProductsRequest;

/* any List Products Request at all: every byte one the checker chooses */
static void any_list_products_request(ListProductsRequest *record) {
  for (size_t i = 0; i < 8; i++) { record->list_products_id[i] = arbitrary(); }
}

/* List Products Request to the wire: 8 bytes from at, returning where the next byte goes */
static size_t encode_list_products_request(const ListProductsRequest *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->list_products_id[i]; }

  return at;
}

/* List Products Request off the wire: 8 bytes from at, returning where the next byte lies */
static size_t decode_list_products_request(ListProductsRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->list_products_id[i] = wire[at++]; }

  return at;
}

/* every field of List Products Request lies on the wire at its own offset */
static void lies_list_products_request(const ListProductsRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->list_products_id[i]); }
}

/* what was read of List Products Request is what was written, byte for byte */
static void equal_list_products_request(const ListProductsRequest *read, const ListProductsRequest *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->list_products_id[i] == written->list_products_id[i]); }
}

/* List Products Request: written and read back, then read and written back */
static void check_list_products_request(void) {
  ListProductsRequest sent;
  ListProductsRequest got;
  uint8_t wire[8];
  uint8_t again[8];

  any_list_products_request(&sent);
  assert(encode_list_products_request(&sent, wire, 0) == 8);
  lies_list_products_request(&sent, wire, 0);
  assert(decode_list_products_request(&got, wire, 0) == 8);
  equal_list_products_request(&got, &sent);

  for (size_t i = 0; i < 8; i++) { wire[i] = arbitrary(); }
  assert(decode_list_products_request(&got, wire, 0) == 8);
  assert(encode_list_products_request(&got, again, 0) == 8);
  for (size_t i = 0; i < 8; i++) { assert(again[i] == wire[i]); }
}

/* ---- Product Listing: 16 bytes ----------------------------------------------- */

/* Product Listing (BTP version 4 onward): one per available product in reply to a List Products request */
typedef struct {
  uint8_t list_products_id[8];  /* bytes 0 to 7 */
  uint8_t product_id[8];        /* bytes 8 to 15 */
} ProductListing;

/* any Product Listing at all: every byte one the checker chooses */
static void any_product_listing(ProductListing *record) {
  for (size_t i = 0; i < 8; i++) { record->list_products_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = arbitrary(); }
}

/* Product Listing to the wire: 16 bytes from at, returning where the next byte goes */
static size_t encode_product_listing(const ProductListing *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->list_products_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_id[i]; }

  return at;
}

/* Product Listing off the wire: 16 bytes from at, returning where the next byte lies */
static size_t decode_product_listing(ProductListing *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->list_products_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = wire[at++]; }

  return at;
}

/* every field of Product Listing lies on the wire at its own offset */
static void lies_product_listing(const ProductListing *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->list_products_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->product_id[i]); }
}

/* what was read of Product Listing is what was written, byte for byte */
static void equal_product_listing(const ProductListing *read, const ProductListing *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->list_products_id[i] == written->list_products_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_id[i] == written->product_id[i]); }
}

/* Product Listing: written and read back, then read and written back */
static void check_product_listing(void) {
  ProductListing sent;
  ProductListing got;
  uint8_t wire[16];
  uint8_t again[16];

  any_product_listing(&sent);
  assert(encode_product_listing(&sent, wire, 0) == 16);
  lies_product_listing(&sent, wire, 0);
  assert(decode_product_listing(&got, wire, 0) == 16);
  equal_product_listing(&got, &sent);

  for (size_t i = 0; i < 16; i++) { wire[i] = arbitrary(); }
  assert(decode_product_listing(&got, wire, 0) == 16);
  assert(encode_product_listing(&got, again, 0) == 16);
  for (size_t i = 0; i < 16; i++) { assert(again[i] == wire[i]); }
}

/* ---- Product Listing End: 12 bytes ------------------------------------------- */

/* Product Listing End (BTP version 4 onward): terminates the reply to a List Products request */
typedef struct {
  uint8_t list_products_id[8];  /* bytes 0 to 7 */
  uint8_t product_count[4];     /* bytes 8 to 11 */
} ProductListingEnd;

/* any Product Listing End at all: every byte one the checker chooses */
static void any_product_listing_end(ProductListingEnd *record) {
  for (size_t i = 0; i < 8; i++) { record->list_products_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->product_count[i] = arbitrary(); }
}

/* Product Listing End to the wire: 12 bytes from at, returning where the next byte goes */
static size_t encode_product_listing_end(const ProductListingEnd *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->list_products_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->product_count[i]; }

  return at;
}

/* Product Listing End off the wire: 12 bytes from at, returning where the next byte lies */
static size_t decode_product_listing_end(ProductListingEnd *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->list_products_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->product_count[i] = wire[at++]; }

  return at;
}

/* every field of Product Listing End lies on the wire at its own offset */
static void lies_product_listing_end(const ProductListingEnd *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->list_products_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 8 + i] == record->product_count[i]); }
}

/* what was read of Product Listing End is what was written, byte for byte */
static void equal_product_listing_end(const ProductListingEnd *read, const ProductListingEnd *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->list_products_id[i] == written->list_products_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->product_count[i] == written->product_count[i]); }
}

/* Product Listing End: written and read back, then read and written back */
static void check_product_listing_end(void) {
  ProductListingEnd sent;
  ProductListingEnd got;
  uint8_t wire[12];
  uint8_t again[12];

  any_product_listing_end(&sent);
  assert(encode_product_listing_end(&sent, wire, 0) == 12);
  lies_product_listing_end(&sent, wire, 0);
  assert(decode_product_listing_end(&got, wire, 0) == 12);
  equal_product_listing_end(&got, &sent);

  for (size_t i = 0; i < 12; i++) { wire[i] = arbitrary(); }
  assert(decode_product_listing_end(&got, wire, 0) == 12);
  assert(encode_product_listing_end(&got, again, 0) == 12);
  for (size_t i = 0; i < 12; i++) { assert(again[i] == wire[i]); }
}

/* ---- Trade: 29 bytes --------------------------------------------------------- */

/* Trade. Customers are not expected to mutate the book upon a trade: each is accompanied by the level updates that do, and trade updates from a match event are sent before them */
typedef struct {
  uint8_t ack_id[8];      /* bytes 0 to 7 */
  uint8_t product_id[8];  /* bytes 8 to 15 */
  uint8_t taker_side;     /* byte 16 */
  uint8_t price[8];       /* bytes 17 to 24 */
  uint8_t quantity[4];    /* bytes 25 to 28 */
} Trade;

/* any Trade at all: every byte one the checker chooses */
static void any_trade(Trade *record) {
  for (size_t i = 0; i < 8; i++) { record->ack_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = arbitrary(); }
  record->taker_side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
}

/* Trade to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_trade(const Trade *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ack_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->taker_side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Trade off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_trade(Trade *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->ack_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = wire[at++]; }
  record->taker_side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Trade lies on the wire at its own offset */
static void lies_trade(const Trade *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->ack_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->product_id[i]); }
  assert(wire[at + 16] == record->taker_side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->quantity[i]); }
}

/* what was read of Trade is what was written, byte for byte */
static void equal_trade(const Trade *read, const Trade *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->ack_id[i] == written->ack_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->taker_side == written->taker_side);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Trade: written and read back, then read and written back */
static void check_trade(void) {
  Trade sent;
  Trade got;
  uint8_t wire[29];
  uint8_t again[29];

  any_trade(&sent);
  assert(encode_trade(&sent, wire, 0) == 29);
  lies_trade(&sent, wire, 0);
  assert(decode_trade(&got, wire, 0) == 29);
  equal_trade(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_trade(&got, wire, 0) == 29);
  assert(encode_trade(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Level: 29 bytes --------------------------------------------------------- */

/* Level update: the current quantity at the respective price level, a cleared level a zero quantity */
typedef struct {
  uint8_t ack_id[8];      /* bytes 0 to 7 */
  uint8_t product_id[8];  /* bytes 8 to 15 */
  uint8_t side;           /* byte 16 */
  uint8_t price[8];       /* bytes 17 to 24 */
  uint8_t quantity[4];    /* bytes 25 to 28 */
} Level;

/* any Level at all: every byte one the checker chooses */
static void any_level(Level *record) {
  for (size_t i = 0; i < 8; i++) { record->ack_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = arbitrary(); }
  record->side = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
}

/* Level to the wire: 29 bytes from at, returning where the next byte goes */
static size_t encode_level(const Level *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ack_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_id[i]; }
  wire[at++] = record->side;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Level off the wire: 29 bytes from at, returning where the next byte lies */
static size_t decode_level(Level *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->ack_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = wire[at++]; }
  record->side = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Level lies on the wire at its own offset */
static void lies_level(const Level *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->ack_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->product_id[i]); }
  assert(wire[at + 16] == record->side);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 17 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 25 + i] == record->quantity[i]); }
}

/* what was read of Level is what was written, byte for byte */
static void equal_level(const Level *read, const Level *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->ack_id[i] == written->ack_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_id[i] == written->product_id[i]); }
  assert(read->side == written->side);
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Level: written and read back, then read and written back */
static void check_level(void) {
  Level sent;
  Level got;
  uint8_t wire[29];
  uint8_t again[29];

  any_level(&sent);
  assert(encode_level(&sent, wire, 0) == 29);
  lies_level(&sent, wire, 0);
  assert(decode_level(&got, wire, 0) == 29);
  equal_level(&got, &sent);

  for (size_t i = 0; i < 29; i++) { wire[i] = arbitrary(); }
  assert(decode_level(&got, wire, 0) == 29);
  assert(encode_level(&got, again, 0) == 29);
  for (size_t i = 0; i < 29; i++) { assert(again[i] == wire[i]); }
}

/* ---- Block Trade: 28 bytes --------------------------------------------------- */

/* Block Trade: very similar to a Trade except that it does not have takerSide and does not interact with the book */
typedef struct {
  uint8_t ack_id[8];      /* bytes 0 to 7 */
  uint8_t product_id[8];  /* bytes 8 to 15 */
  uint8_t price[8];       /* bytes 16 to 23 */
  uint8_t quantity[4];    /* bytes 24 to 27 */
} BlockTrade;

/* any Block Trade at all: every byte one the checker chooses */
static void any_block_trade(BlockTrade *record) {
  for (size_t i = 0; i < 8; i++) { record->ack_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->price[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = arbitrary(); }
}

/* Block Trade to the wire: 28 bytes from at, returning where the next byte goes */
static size_t encode_block_trade(const BlockTrade *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ack_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->price[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->quantity[i]; }

  return at;
}

/* Block Trade off the wire: 28 bytes from at, returning where the next byte lies */
static size_t decode_block_trade(BlockTrade *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->ack_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->price[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->quantity[i] = wire[at++]; }

  return at;
}

/* every field of Block Trade lies on the wire at its own offset */
static void lies_block_trade(const BlockTrade *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->ack_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 8 + i] == record->product_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 16 + i] == record->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 24 + i] == record->quantity[i]); }
}

/* what was read of Block Trade is what was written, byte for byte */
static void equal_block_trade(const BlockTrade *read, const BlockTrade *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->ack_id[i] == written->ack_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_id[i] == written->product_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->price[i] == written->price[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->quantity[i] == written->quantity[i]); }
}

/* Block Trade: written and read back, then read and written back */
static void check_block_trade(void) {
  BlockTrade sent;
  BlockTrade got;
  uint8_t wire[28];
  uint8_t again[28];

  any_block_trade(&sent);
  assert(encode_block_trade(&sent, wire, 0) == 28);
  lies_block_trade(&sent, wire, 0);
  assert(decode_block_trade(&got, wire, 0) == 28);
  equal_block_trade(&got, &sent);

  for (size_t i = 0; i < 28; i++) { wire[i] = arbitrary(); }
  assert(decode_block_trade(&got, wire, 0) == 28);
  assert(encode_block_trade(&got, again, 0) == 28);
  for (size_t i = 0; i < 28; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Request: 41 bytes ------------------------------------------------- */

/* Login request. The Bitnomial trading system requires a Connection to be provisioned in order to login; ConnectionIDs are provided as a hex-encoded byte string that must be converted into a single uint64, and AuthTokens as hex-encoded byte strings */
typedef struct {
  uint8_t connection_id[8];    /* bytes 0 to 7 */
  uint8_t auth_token[32];      /* bytes 8 to 39 */
  uint8_t heartbeat_interval;  /* byte 40 */
} LoginRequest;

/* any Login Request at all: every byte one the checker chooses */
static void any_login_request(LoginRequest *record) {
  for (size_t i = 0; i < 8; i++) { record->connection_id[i] = arbitrary(); }
  for (size_t i = 0; i < 32; i++) { record->auth_token[i] = arbitrary(); }
  record->heartbeat_interval = arbitrary();
}

/* Login Request to the wire: 41 bytes from at, returning where the next byte goes */
static size_t encode_login_request(const LoginRequest *record, uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->connection_id[i]; }
  for (size_t i = 0; i < 32; i++) { wire[at++] = record->auth_token[i]; }
  wire[at++] = record->heartbeat_interval;

  return at;
}

/* Login Request off the wire: 41 bytes from at, returning where the next byte lies */
static size_t decode_login_request(LoginRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { record->connection_id[i] = wire[at++]; }
  for (size_t i = 0; i < 32; i++) { record->auth_token[i] = wire[at++]; }
  record->heartbeat_interval = wire[at++];

  return at;
}

/* every field of Login Request lies on the wire at its own offset */
static void lies_login_request(const LoginRequest *record, const uint8_t *wire, size_t at) {
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 0 + i] == record->connection_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(wire[at + 8 + i] == record->auth_token[i]); }
  assert(wire[at + 40] == record->heartbeat_interval);
}

/* what was read of Login Request is what was written, byte for byte */
static void equal_login_request(const LoginRequest *read, const LoginRequest *written) {
  for (size_t i = 0; i < 8; i++) { assert(read->connection_id[i] == written->connection_id[i]); }
  for (size_t i = 0; i < 32; i++) { assert(read->auth_token[i] == written->auth_token[i]); }
  assert(read->heartbeat_interval == written->heartbeat_interval);
}

/* Login Request: written and read back, then read and written back */
static void check_login_request(void) {
  LoginRequest sent;
  LoginRequest got;
  uint8_t wire[41];
  uint8_t again[41];

  any_login_request(&sent);
  assert(encode_login_request(&sent, wire, 0) == 41);
  lies_login_request(&sent, wire, 0);
  assert(decode_login_request(&got, wire, 0) == 41);
  equal_login_request(&got, &sent);

  for (size_t i = 0; i < 41; i++) { wire[i] = arbitrary(); }
  assert(decode_login_request(&got, wire, 0) == 41);
  assert(encode_login_request(&got, again, 0) == 41);
  for (size_t i = 0; i < 41; i++) { assert(again[i] == wire[i]); }
}

/* ---- Logout Request: 1 byte -------------------------------------------------- */

/* Logout request */
typedef struct {
  uint8_t persist_orders;  /* byte 0 */
} LogoutRequest;

/* any Logout Request at all: every byte one the checker chooses */
static void any_logout_request(LogoutRequest *record) {
  record->persist_orders = arbitrary();
}

/* Logout Request to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_logout_request(const LogoutRequest *record, uint8_t *wire, size_t at) {
  wire[at++] = record->persist_orders;

  return at;
}

/* Logout Request off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_logout_request(LogoutRequest *record, const uint8_t *wire, size_t at) {
  record->persist_orders = wire[at++];

  return at;
}

/* every field of Logout Request lies on the wire at its own offset */
static void lies_logout_request(const LogoutRequest *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->persist_orders);
}

/* what was read of Logout Request is what was written, byte for byte */
static void equal_logout_request(const LogoutRequest *read, const LogoutRequest *written) {
  assert(read->persist_orders == written->persist_orders);
}

/* Logout Request: written and read back, then read and written back */
static void check_logout_request(void) {
  LogoutRequest sent;
  LogoutRequest got;
  uint8_t wire[1];
  uint8_t again[1];

  any_logout_request(&sent);
  assert(encode_logout_request(&sent, wire, 0) == 1);
  lies_logout_request(&sent, wire, 0);
  assert(decode_logout_request(&got, wire, 0) == 1);
  equal_logout_request(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_logout_request(&got, wire, 0) == 1);
  assert(encode_logout_request(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Login Logout Reject: 1 byte --------------------------------------------- */

/* Login/out reply: the login or logout is rejected */
typedef struct {
  uint8_t reject_reason;  /* byte 0 */
} LoginLogoutReject;

/* any Login Logout Reject at all: every byte one the checker chooses */
static void any_login_logout_reject(LoginLogoutReject *record) {
  record->reject_reason = arbitrary();
}

/* Login Logout Reject to the wire: 1 byte from at, returning where the next byte goes */
static size_t encode_login_logout_reject(const LoginLogoutReject *record, uint8_t *wire, size_t at) {
  wire[at++] = record->reject_reason;

  return at;
}

/* Login Logout Reject off the wire: 1 byte from at, returning where the next byte lies */
static size_t decode_login_logout_reject(LoginLogoutReject *record, const uint8_t *wire, size_t at) {
  record->reject_reason = wire[at++];

  return at;
}

/* every field of Login Logout Reject lies on the wire at its own offset */
static void lies_login_logout_reject(const LoginLogoutReject *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->reject_reason);
}

/* what was read of Login Logout Reject is what was written, byte for byte */
static void equal_login_logout_reject(const LoginLogoutReject *read, const LoginLogoutReject *written) {
  assert(read->reject_reason == written->reject_reason);
}

/* Login Logout Reject: written and read back, then read and written back */
static void check_login_logout_reject(void) {
  LoginLogoutReject sent;
  LoginLogoutReject got;
  uint8_t wire[1];
  uint8_t again[1];

  any_login_logout_reject(&sent);
  assert(encode_login_logout_reject(&sent, wire, 0) == 1);
  lies_login_logout_reject(&sent, wire, 0);
  assert(decode_login_logout_reject(&got, wire, 0) == 1);
  equal_login_logout_reject(&got, &sent);

  for (size_t i = 0; i < 1; i++) { wire[i] = arbitrary(); }
  assert(decode_login_logout_reject(&got, wire, 0) == 1);
  assert(encode_login_logout_reject(&got, again, 0) == 1);
  for (size_t i = 0; i < 1; i++) { assert(again[i] == wire[i]); }
}

/* ---- Market State Message: 17 bytes ------------------------------------------ */

/* Market state update, sent over the order entry and pricefeed connections with the same structure. Only Close is useful when constructing the book: it destroys the book, where Open and Halt do not alter it */
typedef struct {
  uint8_t market_state;   /* byte 0 */
  uint8_t ack_id[8];      /* bytes 1 to 8 */
  uint8_t product_id[8];  /* bytes 9 to 16 */
} MarketStateMessage;

/* any Market State Message at all: every byte one the checker chooses */
static void any_market_state_message(MarketStateMessage *record) {
  record->market_state = arbitrary();
  for (size_t i = 0; i < 8; i++) { record->ack_id[i] = arbitrary(); }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = arbitrary(); }
}

/* Market State Message to the wire: 17 bytes from at, returning where the next byte goes */
static size_t encode_market_state_message(const MarketStateMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->market_state;
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->ack_id[i]; }
  for (size_t i = 0; i < 8; i++) { wire[at++] = record->product_id[i]; }

  return at;
}

/* Market State Message off the wire: 17 bytes from at, returning where the next byte lies */
static size_t decode_market_state_message(MarketStateMessage *record, const uint8_t *wire, size_t at) {
  record->market_state = wire[at++];
  for (size_t i = 0; i < 8; i++) { record->ack_id[i] = wire[at++]; }
  for (size_t i = 0; i < 8; i++) { record->product_id[i] = wire[at++]; }

  return at;
}

/* every field of Market State Message lies on the wire at its own offset */
static void lies_market_state_message(const MarketStateMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->market_state);
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 1 + i] == record->ack_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(wire[at + 9 + i] == record->product_id[i]); }
}

/* what was read of Market State Message is what was written, byte for byte */
static void equal_market_state_message(const MarketStateMessage *read, const MarketStateMessage *written) {
  assert(read->market_state == written->market_state);
  for (size_t i = 0; i < 8; i++) { assert(read->ack_id[i] == written->ack_id[i]); }
  for (size_t i = 0; i < 8; i++) { assert(read->product_id[i] == written->product_id[i]); }
}

/* Market State Message: written and read back, then read and written back */
static void check_market_state_message(void) {
  MarketStateMessage sent;
  MarketStateMessage got;
  uint8_t wire[17];
  uint8_t again[17];

  any_market_state_message(&sent);
  assert(encode_market_state_message(&sent, wire, 0) == 17);
  lies_market_state_message(&sent, wire, 0);
  assert(decode_market_state_message(&got, wire, 0) == 17);
  equal_market_state_message(&got, &sent);

  for (size_t i = 0; i < 17; i++) { wire[i] = arbitrary(); }
  assert(decode_market_state_message(&got, wire, 0) == 17);
  assert(encode_market_state_message(&got, again, 0) == 17);
  for (size_t i = 0; i < 17; i++) { assert(again[i] == wire[i]); }
}

/* ---- Disconnect Message: 9 bytes --------------------------------------------- */

/* Disconnect message: an order entry gateway or pricefeed may disconnect a connection at any time for the Disconnect Reasons */
typedef struct {
  uint8_t disconnect_reason;        /* byte 0 */
  uint8_t expected_sequence_id[4];  /* bytes 1 to 4 */
  uint8_t actual_sequence_id[4];    /* bytes 5 to 8 */
} DisconnectMessage;

/* any Disconnect Message at all: every byte one the checker chooses */
static void any_disconnect_message(DisconnectMessage *record) {
  record->disconnect_reason = arbitrary();
  for (size_t i = 0; i < 4; i++) { record->expected_sequence_id[i] = arbitrary(); }
  for (size_t i = 0; i < 4; i++) { record->actual_sequence_id[i] = arbitrary(); }
}

/* Disconnect Message to the wire: 9 bytes from at, returning where the next byte goes */
static size_t encode_disconnect_message(const DisconnectMessage *record, uint8_t *wire, size_t at) {
  wire[at++] = record->disconnect_reason;
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->expected_sequence_id[i]; }
  for (size_t i = 0; i < 4; i++) { wire[at++] = record->actual_sequence_id[i]; }

  return at;
}

/* Disconnect Message off the wire: 9 bytes from at, returning where the next byte lies */
static size_t decode_disconnect_message(DisconnectMessage *record, const uint8_t *wire, size_t at) {
  record->disconnect_reason = wire[at++];
  for (size_t i = 0; i < 4; i++) { record->expected_sequence_id[i] = wire[at++]; }
  for (size_t i = 0; i < 4; i++) { record->actual_sequence_id[i] = wire[at++]; }

  return at;
}

/* every field of Disconnect Message lies on the wire at its own offset */
static void lies_disconnect_message(const DisconnectMessage *record, const uint8_t *wire, size_t at) {
  assert(wire[at + 0] == record->disconnect_reason);
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 1 + i] == record->expected_sequence_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(wire[at + 5 + i] == record->actual_sequence_id[i]); }
}

/* what was read of Disconnect Message is what was written, byte for byte */
static void equal_disconnect_message(const DisconnectMessage *read, const DisconnectMessage *written) {
  assert(read->disconnect_reason == written->disconnect_reason);
  for (size_t i = 0; i < 4; i++) { assert(read->expected_sequence_id[i] == written->expected_sequence_id[i]); }
  for (size_t i = 0; i < 4; i++) { assert(read->actual_sequence_id[i] == written->actual_sequence_id[i]); }
}

/* Disconnect Message: written and read back, then read and written back */
static void check_disconnect_message(void) {
  DisconnectMessage sent;
  DisconnectMessage got;
  uint8_t wire[9];
  uint8_t again[9];

  any_disconnect_message(&sent);
  assert(encode_disconnect_message(&sent, wire, 0) == 9);
  lies_disconnect_message(&sent, wire, 0);
  assert(decode_disconnect_message(&got, wire, 0) == 9);
  equal_disconnect_message(&got, &sent);

  for (size_t i = 0; i < 9; i++) { wire[i] = arbitrary(); }
  assert(decode_disconnect_message(&got, wire, 0) == 9);
  assert(encode_disconnect_message(&got, again, 0) == 9);
  for (size_t i = 0; i < 9; i++) { assert(again[i] == wire[i]); }
}

/* ---- What esbmc checks ------------------------------------------------------- */

/* every record of the protocol, each on its own buffers */
static void checks(void) {
  check_btp_header();
  check_list_products_request();
  check_product_listing();
  check_product_listing_end();
  check_trade();
  check_level();
  check_block_trade();
  check_login_request();
  check_logout_request();
  check_login_logout_reject();
  check_market_state_message();
  check_disconnect_message();
}

int main(void) {
#ifdef CONCRETE
  for (pattern = 0; pattern < 4; pattern++) { checks(); }
#else
  checks();
#endif

  return 0;
}
