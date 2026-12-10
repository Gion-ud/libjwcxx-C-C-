#include <jwkv/shmf.h>
#include <string.h>
#include <stdlib.h>
#include <jw/align.h>
#include <assert.h>
#include <jw/fnv1a_hash.h>
#include <stdio.h>
#include <corecrt.h>


enum _JwErrorCode {
    JWE_NOERROR = JWSHMF_OK,
    JWE_NULLPTR,
    JWE_HSPOOL_FULL,
    JWE_ARENA_FULL,
    JWE_INVAL_OFF_OR_SIZE,
    JWE_KEY_NOT_FOUND,
    JWE_KEY_ALREADY_EXISTS,
    JWE_FOPEN,
    JWE_FWRITE,
    JWE_FSTAT,
    JWE_MMAP,
    JWE_BAD_FHDR,
    JWE_BAD_CRC
};
const char *jwshmf_strerror(int errc) {
    switch (errc) {
        case JWE_NOERROR:           return "no error";
        case JWE_NULLPTR:           return "nullptr arg";
        case JWE_HSPOOL_FULL:       return "hash slot pool full";
        case JWE_ARENA_FULL:        return "blob arena full";
        case JWE_INVAL_OFF_OR_SIZE: return "invalid size or offset";
        case JWE_KEY_NOT_FOUND:     return "key not found";
        case JWE_KEY_ALREADY_EXISTS: return "key already exists";
        case JWE_FOPEN:             return "fopen failed";
        case JWE_FWRITE:            return "fwrite failed";
        case JWE_FSTAT:             return "fstat failed";
        case JWE_MMAP:              return "mmap failed";
        case JWE_BAD_FHDR:          return "bad file header";
        case JWE_BAD_CRC:           return "crc mismatch";
        default: break;
    }
    return "unknown error";
}
int jwshmf_ht_geterr(jwshmf_hash_table *ht_p) {
    return (!ht_p) ? 0 : ht_p->ht_err;
}
int jwshmf_mpr_geterr(jwshmf_mapper *mpr_p) {
    return (!mpr_p) ? 0 : mpr_p->mp_err;
}

static __auto_type hash32 = jw_fnv1a_hash32;

#define _HT_MIN_BUCKETC     8u
#define _HT_MIN_SLOTC       4u
#define _HT_MIN_ARENA_SIZE  32u
#define _ht_align_off(off) jw_align_off(off, JWSHMF_ALIGN)
#define _ht_bucket_arr_off() 0u

#define _ht_slot_arr_off(bucketc) \
    ((bucketc) * sizeof(jwshmf_hash_bucket))

#define _ht_arena_off(bucketc, slotc) \
    (_ht_slot_arr_off(bucketc) + (slotc) * sizeof(jwshmf_hash_slot))

#define NULL_IDX32 UINT32_MAX
#define INVAL_UOFF32 UINT32_MAX


static void *_jwshmf_alloc_and_init_storage(
    uint32_t                bucketc,
    uint32_t                slotc,
    uint32_t                arena_size,
    jwshmf_hash_bucket    **out_bucket_arr_p,
    jwshmf_hash_slot      **out_slot_arr_p,
    uint8_t               **out_arena_buf_p
) {
    assert(bucketc >= _HT_MIN_BUCKETC);
    assert(slotc >= _HT_MIN_SLOTC);
    assert(arena_size >= _HT_MIN_ARENA_SIZE);
    assert(out_bucket_arr_p && out_slot_arr_p && out_arena_buf_p);

    uint32_t raw_buf_size =
        _ht_arena_off(bucketc, slotc) + _ht_align_off(arena_size);

    uint8_t *raw_buf = (uint8_t*)malloc(raw_buf_size);
    if (!raw_buf) return NULL;
    memset(raw_buf, 0, raw_buf_size);

    *out_bucket_arr_p   = (jwshmf_hash_bucket*)(raw_buf + _ht_bucket_arr_off());
    *out_slot_arr_p     = (jwshmf_hash_slot*)(raw_buf + _ht_slot_arr_off(bucketc));
    *out_arena_buf_p    = raw_buf + _ht_arena_off(bucketc, slotc);

    for (uint32_t i = 0u; i < bucketc; ++i)
        (*out_bucket_arr_p)[i].hb_chain_head_idx = NULL_IDX32;

    for (uint32_t i = 0u; i < slotc; ++i) {
        jwshmf_hash_slot *slot_p = *out_slot_arr_p + i;
        slot_p->hs_rec_off  = INVAL_UOFF32;
        slot_p->hs_next_idx = NULL_IDX32;
    }

    return raw_buf;
}

uint32_t jwshmf_ht_next_arena_size(
    uint32_t    old_arena_size,
    uint32_t    key_len,
    uint32_t    val_size
) {
    return
        old_arena_size +
        _ht_align_off(key_len) +
        _ht_align_off(val_size);
}


int jwshmf_ht_init(
    jwshmf_hash_table  *ht_p,
    uint32_t            bucketc,
    uint32_t            slotc,
    uint32_t            arena_size
) {
    if (!ht_p) return JWE_NULLPTR;
    if (bucketc < _HT_MIN_BUCKETC) bucketc = _HT_MIN_BUCKETC;
    if (slotc < _HT_MIN_SLOTC) slotc = _HT_MIN_SLOTC;
    if (arena_size < _HT_MIN_ARENA_SIZE) arena_size = _HT_MIN_ARENA_SIZE;


    memset(ht_p, 0, sizeof(*ht_p));
    jwshmf_hash_bucket    *bucket_arr  = NULL;
    jwshmf_hash_slot      *slot_arr    = NULL;
    uint8_t                *arena_buf   = NULL;

    void *_storage_buf = _jwshmf_alloc_and_init_storage(
        bucketc,
        slotc,
        arena_size,
        &bucket_arr,
        &slot_arr,
        &arena_buf
    );
    if (!_storage_buf) return JWE_NULLPTR;

    ht_p->ht_bucket_cnt         = bucketc;
    ht_p->ht_slot_cnt           = slotc;
    ht_p->ht_used_slotc         = 0u;
    ht_p->ht_blob_arena_size    = arena_size;
    ht_p->ht_blob_arena_len     = 0u;
    ht_p->ht_bucket_arr         = bucket_arr;
    ht_p->ht_slot_arr           = slot_arr;
    ht_p->ht_blob_arena_p       = arena_buf;
    ht_p->_ht_storage_buf       = _storage_buf;
    ht_p->ht_err                = JWE_NOERROR;

    return JWSHMF_OK;
}

void jwshmf_ht_cleanup(
    jwshmf_hash_table  *ht_p
) {
    if (!ht_p) return;
    if (ht_p->_ht_storage_buf)
        free(ht_p->_ht_storage_buf);

    memset(ht_p, 0, sizeof(*ht_p));
}

#define _ht_bucket_from_hash(bucket_arr, bucket_cnt, hash) \
    ((bucket_arr) + ((hash) % (bucket_cnt)))

static inline uint32_t
_jwshmf_blob_record_size(
    uint32_t    key_len,
    uint32_t    val_len
) {
    return
        _ht_align_off(key_len) +
        _ht_align_off(val_len);
}

#define _ht_blob_val_off(key_len) _ht_align_off(key_len)

#define _ht_blob_getval(blob_p, key_len) \
    ((uint8_t*)(blob_p) + _ht_blob_val_off(key_len))

static void _jwshmf_link_slot(
    jwshmf_hash_slot      *slot_arr,
    jwshmf_hash_bucket    *bucket_p,
    jwshmf_hash_slot      *slot_p
) {
    assert(slot_arr && bucket_p && slot_p);

    uint32_t slot_idx = slot_p - slot_arr;
    slot_p->hs_next_idx = bucket_p->hb_chain_head_idx;
    bucket_p->hb_chain_head_idx = slot_idx;
}

static uint32_t _jwshmf_probe_chain(
    const jwshmf_hash_slot     *slot_arr,
    const char                 *key_p,
    uint32_t                    key_len,
    uint32_t                    key_hash,
    const uint8_t              *arena_buf,
    const jwshmf_hash_bucket   *bucket_p
) {
    assert(slot_arr && key_p && arena_buf && bucket_p);

    uint32_t slot_idx = bucket_p->hb_chain_head_idx;
    while (slot_idx != NULL_IDX32) {
        const jwshmf_hash_slot *slot_p = slot_arr + slot_idx;
        const uint8_t *_key_p = arena_buf + slot_p->hs_rec_off;
        if (
            slot_p->hs_hash == key_hash &&
            slot_p->hs_key_len == key_len &&
            memcmp(key_p, _key_p, key_len) == 0
        )
            return slot_idx;

        slot_idx = slot_p->hs_next_idx;
    }

    return NULL_IDX32;
}

jwshmf_slot_idx jwshmf_ht_lookup(
    jwshmf_hash_table  *ht_p,
    const char         *key_p,
    uint32_t            key_len
) {
    if (!ht_p || !key_p) return JWE_NULLPTR;
    ht_p->ht_err = JWE_NOERROR;

    uint32_t key_hash = hash32(key_p, key_len);
    jwshmf_hash_bucket *bucket_p = _ht_bucket_from_hash(
        ht_p->ht_bucket_arr,
        ht_p->ht_bucket_cnt,
        key_hash
    );

    uint32_t slot_idx = _jwshmf_probe_chain(
        ht_p->ht_slot_arr,
        key_p,
        key_len,
        key_hash,
        ht_p->ht_blob_arena_p,
        bucket_p
    );

    if (slot_idx == NULL_IDX32)
        ht_p->ht_err = JWE_KEY_NOT_FOUND;

    return slot_idx;
}

int jwshmf_ht_insert(
    jwshmf_hash_table  *ht_p,
    const char         *key_p,
    uint32_t            key_len,
    const void         *data,
    uint32_t            data_len
) {
    if (!ht_p || !key_p) return JWE_NULLPTR;
    ht_p->ht_err = JWE_NOERROR;

    if (ht_p->ht_used_slotc >= ht_p->ht_slot_cnt) {
        ht_p->ht_err = JWE_HSPOOL_FULL;
        return ht_p->ht_err;
    }

    uint32_t key_hash = hash32(key_p, key_len);
    jwshmf_hash_bucket *bucket_p = _ht_bucket_from_hash(
        ht_p->ht_bucket_arr,
        ht_p->ht_bucket_cnt,
        key_hash
    );

    uint32_t slot_idx = _jwshmf_probe_chain(
        ht_p->ht_slot_arr,
        key_p,
        key_len,
        key_hash,
        ht_p->ht_blob_arena_p,
        bucket_p
    );

    if (slot_idx != NULL_IDX32) {
        ht_p->ht_err = JWE_KEY_ALREADY_EXISTS;
        return ht_p->ht_err;
    }

    assert(_ht_align_off(ht_p->ht_blob_arena_len) == ht_p->ht_blob_arena_len);

    uint32_t blob_size = _jwshmf_blob_record_size(key_len, data_len);
    if (ht_p->ht_blob_arena_len + blob_size > ht_p->ht_blob_arena_size) {
        ht_p->ht_err = JWE_ARENA_FULL;
        return ht_p->ht_err;
    }

    slot_idx = ht_p->ht_used_slotc;
    jwshmf_hash_slot *slot_p = ht_p->ht_slot_arr + slot_idx;
    
    slot_p->hs_hash     = key_hash;
    slot_p->hs_rec_off  = ht_p->ht_blob_arena_len;
    slot_p->hs_key_len  = key_len;
    slot_p->hs_val_len  = data_len;
    slot_p->hs_next_idx = bucket_p->hb_chain_head_idx;

    bucket_p->hb_chain_head_idx = slot_idx;

    uint8_t *_key_p = ht_p->ht_blob_arena_p + slot_p->hs_rec_off;
    memcpy(_key_p, key_p, key_len);
    _key_p[key_len] = '\0';

    if (data) {
        void *_data = _ht_blob_getval(_key_p, key_len);
        memcpy(_data, data, data_len);
    }

    ht_p->ht_blob_arena_len += blob_size;
    ++ht_p->ht_used_slotc;

    return JWSHMF_OK;
}

void *jwshmf_ht_find(
    jwshmf_hash_table  *ht_p,
    const char         *key_p
) {
    if (!ht_p || !key_p) return NULL;
    uint32_t slot_idx = jwshmf_ht_lookup(ht_p, key_p, strlen(key_p));
    if (slot_idx == NULL_IDX32) return NULL;
    jwshmf_hash_slot *slot_p = ht_p->ht_slot_arr + slot_idx;
    uint8_t *blob_p = ht_p->ht_blob_arena_p + slot_p->hs_rec_off;
    return _ht_blob_getval(blob_p, slot_p->hs_key_len);
}

int jwshmf_ht_rehash(
    jwshmf_hash_table  *ht_p,
    uint32_t            new_bucketc,
    uint32_t            new_slotc,
    uint32_t            new_arena_size
) {
    if (!ht_p) return JWE_NULLPTR;
    ht_p->ht_err = JWE_NOERROR;
    if (
        new_bucketc     <= ht_p->ht_bucket_cnt    &&
        new_slotc       <= ht_p->ht_slot_cnt      &&
        new_arena_size  <= ht_p->ht_blob_arena_size
    ) return JWSHMF_OK;

    jwshmf_hash_bucket    *new_bucket_arr  = NULL;
    jwshmf_hash_slot      *new_slot_arr    = NULL;
    uint8_t                *new_arena_buf   = NULL;

    void *new_storage_buf = _jwshmf_alloc_and_init_storage(
        new_bucketc,
        new_slotc,
        new_arena_size,
        &new_bucket_arr,
        &new_slot_arr,
        &new_arena_buf
    );
    if (!new_storage_buf) return JWE_NULLPTR;

    memcpy(
        new_slot_arr,
        ht_p->ht_slot_arr,
        ht_p->ht_used_slotc * sizeof(*new_slot_arr)
    );
    memcpy(
        new_arena_buf,
        ht_p->ht_blob_arena_p,
        ht_p->ht_blob_arena_len
    );

    for (uint32_t i = 0u; i < ht_p->ht_used_slotc; ++i) {
        jwshmf_hash_slot *slot_p = new_slot_arr + i;
        jwshmf_hash_bucket *bucket_p =
            _ht_bucket_from_hash(new_bucket_arr, new_bucketc, slot_p->hs_hash);

        _jwshmf_link_slot(new_slot_arr, bucket_p, slot_p);
    }

    ht_p->ht_bucket_cnt         = new_bucketc;
    ht_p->ht_slot_cnt           = new_slotc;
//  ht_p->ht_used_slotc;
    ht_p->ht_blob_arena_size    = new_arena_size;
//  ht_p->ht_blob_arena_len;
    ht_p->ht_bucket_arr         = new_bucket_arr;
    ht_p->ht_slot_arr           = new_slot_arr;
    ht_p->ht_blob_arena_p       = new_arena_buf;

    free(ht_p->_ht_storage_buf);
    ht_p->_ht_storage_buf     = new_storage_buf;
    ht_p->ht_err              = JWE_NOERROR;

    return JWSHMF_OK;
}

const char *jwshmf_ht_slot_key(
    jwshmf_hash_table          *ht_p,
    const jwshmf_hash_slot     *slot_p
) {
    if (!ht_p || !slot_p) return NULL;
    ht_p->ht_err = JWE_NOERROR;
    if (
        slot_p < ht_p->ht_slot_arr ||
        slot_p >= ht_p->ht_slot_arr + ht_p->ht_used_slotc ||
        slot_p->hs_rec_off + _ht_align_off(slot_p->hs_key_len) >
            ht_p->ht_blob_arena_len
    ) {
        ht_p->ht_err = JWE_INVAL_OFF_OR_SIZE;
        return NULL;
    }

    return (char*)ht_p->ht_blob_arena_p + slot_p->hs_rec_off;
}


const void *jwshmf_ht_slot_value(
    jwshmf_hash_table         *ht_p,
    const jwshmf_hash_slot    *slot_p
) {
    if (!ht_p || !slot_p) return NULL;
    ht_p->ht_err = JWE_NOERROR;
    if (
        slot_p < ht_p->ht_slot_arr ||
        slot_p >= ht_p->ht_slot_arr + ht_p->ht_used_slotc ||
        slot_p->hs_rec_off +
            _ht_align_off(slot_p->hs_key_len) +
            _ht_align_off(slot_p->hs_val_len) >
            ht_p->ht_blob_arena_len
    ) {
        ht_p->ht_err = JWE_INVAL_OFF_OR_SIZE;
        return NULL;
    }

    return ht_p->ht_blob_arena_p +
        slot_p->hs_rec_off +
        _ht_blob_val_off(slot_p->hs_key_len);
}

jwshmf_hash_slot *
jwshmf_ht_slot_from_idx(
    jwshmf_hash_table  *ht_p,
    jwshmf_slot_idx     slot_idx
) {
    if (!ht_p || slot_idx >= ht_p->ht_used_slotc) return NULL;
    return ht_p->ht_slot_arr + slot_idx;
}

#include <zlib.h>

static void jw_cfile_cleanup(FILE **fpp) {
    if (!fpp) return;
    if (*fpp) {
        fclose(*fpp);
        *fpp = NULL;
    }
}

#define FILE_RAII FILE __attribute__((cleanup(jw_cfile_cleanup)))

int jwshmf_ht_dump(
    jwshmf_hash_table  *ht_p,
    const char         *filename
) {
    if (!ht_p || !filename) return JWE_NULLPTR;
    ht_p->ht_err = JWE_NOERROR;

    FILE_RAII *fp = fopen(filename, "wb");
    if (!fp) {
        ht_p->ht_err = JWE_FOPEN;
        goto failed;
    }

    uint32_t payload_size =
        _ht_arena_off(ht_p->ht_bucket_cnt, ht_p->ht_slot_cnt) +
        _ht_align_off(ht_p->ht_blob_arena_size);

    jwshmf_file_header fhdr = {
        .fh_magic           = JWSHMF_MAGIC,
        .fh_version         = JWSHMF_VERSION,
        .fh_align           = JWSHMF_ALIGN,
        .fh_bucketc         = ht_p->ht_bucket_cnt,
        .fh_slotc           = ht_p->ht_slot_cnt,
        .fh_used_slotc      = ht_p->ht_used_slotc,
        .fh_arena_len       = ht_p->ht_blob_arena_len,
        .fh_bucket_arr_off  = _ht_bucket_arr_off(),
        .fh_slot_arr_off    = _ht_slot_arr_off(ht_p->ht_bucket_cnt),
        .fh_arena_off       = _ht_arena_off(ht_p->ht_bucket_cnt, ht_p->ht_slot_cnt),
        .fh_payload_crc32   = crc32(0L, ht_p->_ht_storage_buf, payload_size),
        .fh_payload_len     = payload_size,
    };

    if (
        fwrite(&fhdr, 1, sizeof(fhdr), fp) != sizeof(fhdr) ||
        fwrite(ht_p->_ht_storage_buf, 1, payload_size, fp) != payload_size
    ) {
        ht_p->ht_err = JWE_FWRITE;
        goto failed;
    }

    return JWSHMF_OK;
failed:
    return ht_p->ht_err;
}


#include <sys/mman.h>
#include <sys/stat.h>


int jwshmf_mpr_open(
    jwshmf_mapper  *kvf_p,
    const char     *filename
) {
    if (!kvf_p || !filename) return JWE_NULLPTR;

    int err = JWE_NOERROR;
    FILE *fp = NULL;
    int fd = -1;
    struct stat st = {0};
    size_t filesize = 0UL;
    void *map_addr = NULL;

    fp = fopen(filename, "rb");
    if (!fp) {
        err = JWE_FOPEN;
        goto failed;
    }

    fd = fileno(fp);
    if (fstat(fd, &st) < 0) {
        err = JWE_FSTAT;
        goto failed;
    }
    
    filesize = st.st_size;
    map_addr = mmap(
        NULL,
        filesize,
        PROT_READ,
        MAP_SHARED | MAP_FILE,
        fd,
        0
    );

    if (map_addr == MAP_FAILED) {
        map_addr = NULL;
        err = JWE_MMAP;
        goto failed;
    }

    __auto_type fhdr_p = (jwshmf_file_header*)map_addr;
    if (
        filesize < sizeof(*fhdr_p) ||   // to make sure that fhdr is safe to deref
        fhdr_p->fh_magic    != JWSHMF_MAGIC    ||
        fhdr_p->fh_version  != JWSHMF_VERSION  ||
        fhdr_p->fh_align    != JWSHMF_ALIGN
    ) {
        err = JWE_BAD_FHDR;
        goto failed;
    }
    if (
        fhdr_p->fh_bucketc      < _HT_MIN_BUCKETC   ||
        fhdr_p->fh_slotc        < _HT_MIN_SLOTC     ||
        fhdr_p->fh_used_slotc   > fhdr_p->fh_slotc  ||
        fhdr_p->fh_bucket_arr_off != _ht_bucket_arr_off() ||
        fhdr_p->fh_slot_arr_off != _ht_slot_arr_off(fhdr_p->fh_bucketc) ||
        fhdr_p->fh_arena_off    != _ht_arena_off(fhdr_p->fh_bucketc, fhdr_p->fh_slotc) ||
        filesize < fhdr_p->fh_payload_len + sizeof(*fhdr_p)
    ) {
        err = JWE_INVAL_OFF_OR_SIZE;
        goto failed;
    }

    if (
        crc32(
            0UL,
            fhdr_p->fh_payload,
            fhdr_p->fh_payload_len
        ) != fhdr_p->fh_payload_crc32
    ) {
        err = JWE_BAD_CRC;
        goto failed;
    }

    kvf_p->mp_fp            = fp;
    kvf_p->mp_addr          = map_addr;
    kvf_p->mp_size          = filesize;
    kvf_p->mp_fhdr_p        = fhdr_p;
    kvf_p->mp_bucket_arr    = (jwshmf_hash_bucket*)(fhdr_p->fh_payload + fhdr_p->fh_bucket_arr_off);
    kvf_p->mp_slot_arr      = (jwshmf_hash_slot*)(fhdr_p->fh_payload + fhdr_p->fh_slot_arr_off);
    kvf_p->mp_arena_p       = fhdr_p->fh_payload + fhdr_p->fh_arena_off;
    kvf_p->mp_err           = JWE_NOERROR;

    return JWSHMF_OK;
failed:
    if (map_addr) munmap(map_addr, filesize);
    if (fp) fclose(fp);
    memset(kvf_p, 0, sizeof(*kvf_p));
    return err;
}

void jwshmf_mpr_close(
    jwshmf_mapper *kvf_p
) {
    if (!kvf_p) return;
    if (kvf_p->mp_addr) munmap(kvf_p->mp_addr, kvf_p->mp_size);
    if (kvf_p->mp_fp) fclose(kvf_p->mp_fp);
    memset(kvf_p, 0, sizeof(*kvf_p));
}

const jwshmf_hash_slot *
jwshmf_mpr_lookup(
    jwshmf_mapper  *mpr_p,
    const char     *key_p,
    uint32_t        key_len
) {
    if (!mpr_p || !key_p) return NULL;
    mpr_p->mp_err = JWE_NOERROR;

    uint32_t key_hash = hash32(key_p, key_len);
    __auto_type bucket_p = _ht_bucket_from_hash(
        mpr_p->mp_bucket_arr,
        mpr_p->mp_fhdr_p->fh_bucketc,
        key_hash
    );

    uint32_t slot_idx = _jwshmf_probe_chain(
        mpr_p->mp_slot_arr,
        key_p,
        key_len,
        key_hash,
        mpr_p->mp_arena_p,
        bucket_p
    );

    if (slot_idx == NULL_IDX32) {
        mpr_p->mp_err = JWE_KEY_NOT_FOUND;
        return NULL;
    }
    return mpr_p->mp_slot_arr + slot_idx;
}

const char *
jwshmf_mpr_slot_key(
    jwshmf_mapper          *mpr_p,
    const jwshmf_hash_slot *slot_p
) {
    if (!mpr_p || !slot_p) return NULL;
    mpr_p->mp_err = JWE_NOERROR;

    if (
        slot_p->hs_rec_off +
        _ht_align_off(slot_p->hs_key_len) >
        mpr_p->mp_fhdr_p->fh_arena_len
    ) {
        mpr_p->mp_err = JWE_INVAL_OFF_OR_SIZE;
        return NULL;
    }

    return (char*)mpr_p->mp_arena_p + slot_p->hs_rec_off;
}

const void *
jwshmf_mpr_slot_value(
    jwshmf_mapper          *mpr_p,
    const jwshmf_hash_slot *slot_p
) {
    if (!mpr_p || !slot_p) return NULL;
    mpr_p->mp_err = JWE_NOERROR;

    if (
        slot_p->hs_rec_off +
        _ht_align_off(slot_p->hs_key_len) +
        _ht_align_off(slot_p->hs_val_len) >
        mpr_p->mp_fhdr_p->fh_arena_len
    ) {
        mpr_p->mp_err = JWE_INVAL_OFF_OR_SIZE;
        return NULL;
    }

    return (char*)mpr_p->mp_arena_p +
        slot_p->hs_rec_off +
        _ht_blob_val_off(slot_p->hs_key_len);
}

const void *jwshmf_mpr_find(
    jwshmf_mapper  *mpr_p,
    const char     *key_p
) {
    if (!mpr_p || !key_p) return NULL;
    const jwshmf_hash_slot *slot_p = jwshmf_mpr_lookup(mpr_p, key_p, strlen(key_p));
    if (!slot_p) return NULL;
    return jwshmf_mpr_slot_value(mpr_p, slot_p);
}

int jwshmf_iter_init_from_ht(
    jwshmf_iter                *it_p,
    const jwshmf_hash_table    *ht_p
) {
    if (!it_p || !ht_p) return JWE_NULLPTR;
    it_p->it_slot_arr       = ht_p->ht_slot_arr;
    it_p->it_slot_used_cnt  = ht_p->ht_used_slotc;
    it_p->it_slot_idx       = 0u;

    return JWSHMF_OK;
}

int jwshmf_iter_init_from_mpr(
    jwshmf_iter            *it_p,
    const jwshmf_mapper    *mpr_p
) {
    if (!it_p || !mpr_p) return JWE_NULLPTR;
    it_p->it_slot_arr       = mpr_p->mp_slot_arr;
    it_p->it_slot_used_cnt  = mpr_p->mp_fhdr_p->fh_used_slotc;
    it_p->it_slot_idx       = NULL_IDX32;

    return JWSHMF_OK;
}

void jwshmf_iter_cleanup(jwshmf_iter *it_p) {
    if (!it_p) return;

    it_p->it_slot_arr       = NULL;
    it_p->it_slot_used_cnt  = 0u;
    it_p->it_slot_idx       = NULL_IDX32;
}

const jwshmf_hash_slot *
jwshmf_iter_next_slot(jwshmf_iter *it_p) {
    if (
        !it_p || !it_p->it_slot_arr ||
        (
            it_p->it_slot_idx != NULL_IDX32 &&
            it_p->it_slot_idx + 1 >= it_p->it_slot_used_cnt
        )
    ) return NULL;

    it_p->it_slot_idx = (it_p->it_slot_idx == NULL_IDX32)
        ? 0u :  it_p->it_slot_idx + 1;

    return it_p->it_slot_arr + it_p->it_slot_idx;
}
