#pragma once
#include <jw/getline.h>
#include <jwcxx/buffer.hxx>
#include <jwcxx/string.hxx>

namespace jwcxx {

static inline bool buf_getline(
    buffer *bufp,
    FILE   *strmp
) noexcept {
    if (!bufp || !strmp) return false;
    const size_t chunksz = _JW_GETLINE_CHUNK_SIZE;
    if (!bufp->reserve(chunksz)) return false;
    bufp->reset();

    size_t line_len = 0UL;
    int idx = 1;
    while (fgets(bufp->data() + line_len, chunksz, strmp) != NULL) {
        size_t nread = strlen(bufp->data() + line_len);
        line_len += nread;
        if (line_len && *(bufp->data() + line_len - 1) == '\n') break;
        if (!bufp->reserve((++idx) * chunksz)) return false;
    }
    bufp->truncate(line_len);

    return (!!bufp->length());
}

static inline bool getline(
    string *strp,
    FILE   *strmp
) noexcept {
    if (!strp || !strmp) return false;
    strp->reset();
    return (
        buf_getline(strp->getbuf(), strmp) &&
        strp->getbuf()->putc('\0') &&
        !!strp->length()
    );
}

}