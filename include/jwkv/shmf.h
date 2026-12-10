#pragma once

#include <stddef.h>
#include <stdint.h>

#define JWSHMF_NULL_IDX    UINT32_MAX
#define JWSHMF_BAD_OFF     UINT32_MAX

#define JWSHMF_MAGIC    0x5448564B
#define JWSHMF_VERSION  0x0103
#define JWSHMF_ALIGN    sizeof(uint32_t)

typedef struct jwshmf_file_header {
    uint32_t    fh_magic;
    uint16_t    fh_version;
    uint16_t    fh_align;
    uint32_t    fh_bucketc;
    uint32_t    fh_slotc;
    uint32_t    fh_used_slotc;
    uint32_t    fh_arena_len;
    uint32_t    fh_bucket_arr_off;
    uint32_t    fh_slot_arr_off;
    uint32_t    fh_arena_off;
    uint32_t    fh_payload_crc32;
    uint32_t    fh_payload_len;
    uint8_t     fh_payload[];
} jwshmf_file_header;

typedef uint32_t jwshmf_slot_idx;
//typedef jwshmf_slot_idx jwshmf_iter;

typedef struct jwshmf_hash_bucket {
    uint32_t    hb_chain_head_idx;
} jwshmf_hash_bucket;

typedef struct jwshmf_hash_slot {
    uint32_t    hs_hash;
    uint32_t    hs_rec_off;
    uint32_t    hs_key_len;
    uint32_t    hs_val_len;
    uint32_t    hs_next_idx;
} jwshmf_hash_slot;

/*
layout:
[file_header]
[bucket_arr[bucket_cnt]]
[slot_arr[slot_cnt]]
[blob_arena_buf[]]

*/

typedef struct jwshmf_hash_table {
    uint32_t                ht_bucket_cnt;      // [0]
    uint32_t                ht_slot_cnt;        // [1]
    uint32_t                ht_used_slotc;      // [2]
    uint32_t                ht_blob_arena_size; // [3]
    uint32_t                ht_blob_arena_len;  // [4]
    jwshmf_hash_bucket     *ht_bucket_arr;      // [5]
    jwshmf_hash_slot       *ht_slot_arr;        // [6]
    uint8_t                *ht_blob_arena_p;    // [7]
    void                   *_ht_storage_buf;    // [8]; ownership
    int                     ht_err;             // [9]
} jwshmf_hash_table;


#include <stdio.h>
typedef struct jwshmf_mapper {
    FILE                       *mp_fp;
    void                       *mp_addr;
    size_t                      mp_size;
    const jwshmf_file_header   *mp_fhdr_p;
    const jwshmf_hash_bucket   *mp_bucket_arr;
    const jwshmf_hash_slot     *mp_slot_arr;
    const uint8_t              *mp_arena_p;
    int                         mp_err;
} jwshmf_mapper;

typedef struct jwshmf_iter {
    const jwshmf_hash_slot *it_slot_arr;
    uint32_t                it_slot_used_cnt;
    uint32_t                it_slot_idx;
} jwshmf_iter;

typedef struct jwshmf_entview {
    uint32_t    ev_key_hash;
    const char *ev_key_p;
    uint32_t    ev_key_len;
    const void *ev_val_p;
    uint32_t    ev_val_len;
    const jwshmf_hash_slot *_ev_slot_p;
} jwshmf_entview;

#define JWSHMF_OK 0

extern int jwshmf_ht_init(
    jwshmf_hash_table  *ht_p,
    uint32_t            bucketc,
    uint32_t            slotc,
    uint32_t            arena_size
);
extern void jwshmf_ht_cleanup(jwshmf_hash_table *ht_p);

extern jwshmf_slot_idx jwshmf_ht_lookup(
    jwshmf_hash_table  *ht_p,
    const char         *key_p,
    uint32_t            key_len
);

extern jwshmf_hash_slot *
jwshmf_ht_slot_from_idx(
    jwshmf_hash_table  *ht_p,
    jwshmf_slot_idx     slot_idx
);

extern int jwshmf_ht_insert(
    jwshmf_hash_table  *ht_p,
    const char         *key_p,
    uint32_t            key_len,
    const void         *data,
    uint32_t            data_len
);

#include <string.h>
#define jwshmf_ht_put(ht_p, key_cstr, data, data_len) \
    jwshmf_ht_insert(ht_p, key_cstr, strlen(key_cstr), data, data_len)

#define jwshmf_ht_get(ht_p, key_p) jwshmf_ht_find(ht_p, key_p)

#define jwshmf_ht_get_slot(ht_p, slot_idx) \
    jwshmf_ht_slot_from_idx(ht_p, slot_idx)

extern void *jwshmf_ht_find(
    jwshmf_hash_table  *ht_p,
    const char         *key_p
);

extern int jwshmf_ht_rehash(
    jwshmf_hash_table  *ht_p,
    uint32_t            new_bucketc,
    uint32_t            new_slotc,
    uint32_t            new_arena_size
);

extern const char *
jwshmf_ht_slot_key(
    jwshmf_hash_table      *ht_p,
    const jwshmf_hash_slot *slot_p
);

extern const void *
jwshmf_ht_slot_value(
    jwshmf_hash_table      *ht_p,
    const jwshmf_hash_slot *slot_p
);

#define jwshmf_key_count(ht_p) (ht_p)->ht_used_slotc
#define jwshmf_bucket_count(ht_p) (ht_p)->ht_bucket_cnt
#define jwshmf_slot_count(ht_p) (ht_p)->ht_slot_cnt

#define jwshmf_mpr_key_count(mpr_p) (mpr_p)->mp_fhdr_p->fh_used_slotc


extern int jwshmf_ht_dump(
    jwshmf_hash_table  *ht_p,
    const char         *filename
);

extern uint32_t
jwshmf_ht_next_arena_size(
    uint32_t    old_arena_size,
    uint32_t    key_len,
    uint32_t    val_size
);

extern int jwshmf_mpr_open(
    jwshmf_mapper  *mpr_p,
    const char     *filename
);

extern void jwshmf_mpr_close(jwshmf_mapper *mpr_p);

extern const jwshmf_hash_slot *
jwshmf_mpr_lookup(
    jwshmf_mapper  *mpr_p,
    const char     *key_p,
    uint32_t        key_len
);

const char *jwshmf_mpr_slot_key(
    jwshmf_mapper          *mpr_p,
    const jwshmf_hash_slot *slot_p
);

const void *jwshmf_mpr_slot_value(
    jwshmf_mapper          *mpr_p,
    const jwshmf_hash_slot *slot_p
);

extern const void *jwshmf_mpr_find(
    jwshmf_mapper  *mpr_p,
    const char     *key_p
);

extern const char *jwshmf_strerror(int errc);
extern int jwshmf_ht_geterr(jwshmf_hash_table *ht_p);
extern int jwshmf_mpr_geterr(jwshmf_mapper *mpr_p);

#define jwshmf_ht_errmsg(ht_p) \
    jwshmf_strerror(jwshmf_ht_geterr(ht_p))

#define jwshmf_mpr_errmsg(mpr_p) \
    jwshmf_strerror(jwshmf_mpr_geterr(mpr_p))


extern int jwshmf_iter_init_from_ht(
    jwshmf_iter                *it_p,
    const jwshmf_hash_table    *ht_p
);
extern int jwshmf_iter_init_from_mpr(
    jwshmf_iter            *it_p,
    const jwshmf_mapper    *mpr_p
);
extern void jwshmf_iter_cleanup(jwshmf_iter *it_p);
extern const jwshmf_hash_slot *
    jwshmf_iter_next_slot(jwshmf_iter *it_p);

