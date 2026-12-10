#include <jwstrm1/txtstrm_iface.hxx>
#include <jwstrm1/stream_iface.h>
#include <utility>

namespace jwstrm {

template<typename _Adaptor>
struct _strm_common_base_adaptor {
    static int close(void *_this) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        ::delete strm_p;
        return JWSTRM_OK;
    }

    static int get_storage(
        void   *_this,
        void  **out_storage_pp
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);

        jwstrm::streambuf *sbufp = nullptr;
        if (strm_p->m_impl.get_storage(&sbufp)) return JWSTRM_ENOTSUP;
        if (out_storage_pp)
            *out_storage_pp = sbufp->_get_storage();

        return JWSTRM_OK;
    }

/*
    static int swap_strmbuf(
        void                   *_this,
        jwstrm_streambuf_t    **strmbuf_pp
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.swap_strmbuf(strmbuf_pp);
    }
*/
};

template<typename _Adaptor>
struct _istrm_only_adaptor {
    static int read(
        void       *_this,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.read(dest_p, count, out_count_p);
    }

    static int read_at(
        void       *_this,
        jw_uoff_t   uoffset,
        void       *dest_p,
        jw_size_t   count,
        jw_size_t  *out_count_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.read_at(uoffset, dest_p, count, out_count_p);
    }

    static int seek_rpos(
        void       *_this,
        jw_off_t    offset,
        int         origin,
        jw_uoff_t  *out_uoffset_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.seek_rpos(offset, origin, out_uoffset_p);
    }
};

template<typename _Adaptor>
struct _ostrm_only_adaptor {
    static int write(
        void *_this,
        const void         *src_p,
        jw_size_t           count,
        jw_size_t          *out_count_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.write(src_p, count, out_count_p);
    }

    static int write_at(
        void *_this,
        jw_uoff_t           uoffset,
        const void         *src_p,
        jw_size_t           count,
        jw_size_t          *out_count_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.write_at(uoffset, src_p, count, out_count_p);
    }

    static int seek_wpos(
        void *_this,
        jw_off_t            offset,
        int                 origin,
        jw_uoff_t          *out_uoffset_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.seek_wpos(offset, origin, out_uoffset_p);
    }

    static int truncate(
        void *_this,
        jw_size_t           length,
        jw_size_t          *out_length_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.truncate(length, out_length_p);
    }

    static int flush(void *_this) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.flush();
    }

    static int sync(void *_this) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.sync();
    }
};

template<typename _Adaptor>
struct _text_istrm_only_adaptor {
    static int peek(
        void           *_this,
        const char    **out_rembuf_pp,
        jw_size_t      *out_remlen_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.peek(out_rembuf_pp, out_remlen_p);
    }

    static int readln(
        void       *_this,
        char       *dest_p,
        jw_size_t   dest_len,
        int         delim_ch,
        jw_size_t  *out_count_p
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl.readln(dest_p, dest_len, delim_ch, out_count_p);
    }

    static int getline(
        void           *_this,
        jw_dynbuf_t    *dest_bufp,
        int             delim_ch
    ) noexcept {
        (void)_this;(void)dest_bufp;(void)delim_ch;
        return JWSTRM_ENOTSUP;
    };
};

template<typename _Adaptor>
struct _text_ostrm_only_adaptor {
    static int printf(
        void       *_this,
        const char *fmt,
        ... 
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        va_list args;
        va_start(args, fmt);
        int rc = strm_p->m_impl._vprintf(fmt, args);
        va_end(args);
        return rc;
    }

    static int _vprintf(
        void       *_this,
        const char *fmt,
        va_list     args
    ) noexcept {
        auto *strm_p = static_cast<_Adaptor*>(_this);
        return strm_p->m_impl._vprintf(fmt, args);
    }
};


template<typename _StrmImpl>
struct _istrm_adaptor :
    jw_input_stream_iface_t, 
    _strm_common_base_adaptor<_istrm_adaptor<_StrmImpl>>,
    _istrm_only_adaptor<_istrm_adaptor<_StrmImpl>>
{
    static jw_input_stream_vtbl_t   s_vtbl;
    _StrmImpl                       m_impl;

    template<typename... _Args>
    _istrm_adaptor(_Args &&...args_rref) noexcept :
        jw_input_stream_iface_t(),
        m_impl(std::forward<_Args>(args_rref)...)
    {
        this->vtbl_p = &s_vtbl;
    }
};

template<typename _StrmImpl>
struct _ostrm_adaptor :
    jw_output_stream_iface_t, 
    _strm_common_base_adaptor<_ostrm_adaptor<_StrmImpl>>,
    _ostrm_only_adaptor<_ostrm_adaptor<_StrmImpl>>
{
    static jw_output_stream_vtbl_t  s_vtbl;
    _StrmImpl                       m_impl;

    template<typename... _Args>
    _ostrm_adaptor(_Args &&...args_rref) noexcept :
        jw_output_stream_iface_t(),
        m_impl(std::forward<_Args>(args_rref)...)
    {
        this->vtbl_p = &s_vtbl;
    }
};

template<typename _StrmImpl>
struct _strm_adaptor :
    jw_stream_iface_t, 
    _strm_common_base_adaptor<_strm_adaptor<_StrmImpl>>,
    _istrm_only_adaptor<_strm_adaptor<_StrmImpl>>,
    _ostrm_only_adaptor<_strm_adaptor<_StrmImpl>>
{
    static jw_stream_vtbl_t s_vtbl;
    _StrmImpl               m_impl;

    template<typename... _Args>
    _strm_adaptor(_Args &&...args_rref) noexcept :
        jw_stream_iface_t(),
        m_impl(std::forward<_Args>(args_rref)...)
    {
        this->vtbl_p = &s_vtbl;
    }
};

template<typename _StrmImpl>
struct _text_istrm_adaptor :
    jw_text_istream_iface_t, 
    _strm_common_base_adaptor<_text_istrm_adaptor<_StrmImpl>>,
    _istrm_only_adaptor<_text_istrm_adaptor<_StrmImpl>>,
    _text_istrm_only_adaptor<_text_istrm_adaptor<_StrmImpl>>
{
    static jw_text_istream_vtbl_t   s_vtbl;
    _StrmImpl                       m_impl;

    template<typename... _Args>
    _text_istrm_adaptor(_Args &&...args_rref) noexcept :
        jw_text_istream_iface_t(),
        m_impl(std::forward<_Args>(args_rref)...)
    {
        this->vtbl_p = &s_vtbl;
    }
};

template<typename _StrmImpl>
struct _text_ostrm_adaptor :
    jw_text_ostream_iface_t, 
    _strm_common_base_adaptor<_text_ostrm_adaptor<_StrmImpl>>,
    _ostrm_only_adaptor<_text_ostrm_adaptor<_StrmImpl>>,
    _text_ostrm_only_adaptor<_text_ostrm_adaptor<_StrmImpl>>
{
    static jw_text_ostream_vtbl_t   s_vtbl;
    _StrmImpl                       m_impl;

    template<typename... _Args>
    _text_ostrm_adaptor(_Args &&...args_rref) noexcept :
        jw_text_ostream_iface_t(),
        m_impl(std::forward<_Args>(args_rref)...)
    {
        this->vtbl_p = &s_vtbl;
    }
};

template<typename _StrmImpl>
struct _text_strm_adaptor :
    jw_text_stream_iface_t, 
    _strm_common_base_adaptor<_text_strm_adaptor<_StrmImpl>>,
    _istrm_only_adaptor<_text_strm_adaptor<_StrmImpl>>,
    _ostrm_only_adaptor<_text_strm_adaptor<_StrmImpl>>,
    _text_istrm_only_adaptor<_text_strm_adaptor<_StrmImpl>>,
    _text_ostrm_only_adaptor<_text_strm_adaptor<_StrmImpl>>
{
    static jw_text_stream_vtbl_t    s_vtbl;
    _StrmImpl                       m_impl;

    template<typename... _Args>
    _text_strm_adaptor(_Args &&...args_rref) noexcept :
        jw_text_stream_iface_t(),
        m_impl(std::forward<_Args>(args_rref)...)
    {
        this->vtbl_p = &s_vtbl;
    }

};


template<typename _StrmImpl>
jw_input_stream_vtbl_t _istrm_adaptor<_StrmImpl>::s_vtbl = {
    .close          = &_istrm_adaptor<_StrmImpl>::close,
    .get_storage    = &_istrm_adaptor<_StrmImpl>::get_storage,
    .read           = &_istrm_adaptor<_StrmImpl>::read,
    .read_at        = &_istrm_adaptor<_StrmImpl>::read_at,
    .seek_rpos      = &_istrm_adaptor<_StrmImpl>::seek_rpos,
};


template<typename _StrmImpl>
jw_output_stream_vtbl_t _ostrm_adaptor<_StrmImpl>::s_vtbl = {
    .close          = &_ostrm_adaptor<_StrmImpl>::close,
    .get_storage    = &_ostrm_adaptor<_StrmImpl>::get_storage,
    .write          = &_ostrm_adaptor<_StrmImpl>::write,
    .write_at       = &_ostrm_adaptor<_StrmImpl>::write_at,
    .seek_wpos      = &_ostrm_adaptor<_StrmImpl>::seek_wpos,
    .truncate       = &_ostrm_adaptor<_StrmImpl>::truncate,
    .flush          = &_ostrm_adaptor<_StrmImpl>::flush,
};

template<typename _StrmImpl>
jw_stream_vtbl_t _strm_adaptor<_StrmImpl>::s_vtbl = {
    .close          = &_strm_adaptor<_StrmImpl>::close,
    .get_storage    = &_strm_adaptor<_StrmImpl>::get_storage,
    .read           = &_strm_adaptor<_StrmImpl>::read,
    .read_at        = &_strm_adaptor<_StrmImpl>::read_at,
    .seek_rpos      = &_strm_adaptor<_StrmImpl>::seek_rpos,
    .write          = &_strm_adaptor<_StrmImpl>::write,
    .write_at       = &_strm_adaptor<_StrmImpl>::write_at,
    .seek_wpos      = &_strm_adaptor<_StrmImpl>::seek_wpos,
    .truncate       = &_strm_adaptor<_StrmImpl>::truncate,
    .flush          = &_strm_adaptor<_StrmImpl>::flush,
    .sync           = &_strm_adaptor<_StrmImpl>::sync,
};

template<typename _StrmImpl>
jw_text_istream_vtbl_t _text_istrm_adaptor<_StrmImpl>::s_vtbl = {
    .close          = &_text_istrm_adaptor<_StrmImpl>::close,
    .get_storage    = &_text_istrm_adaptor<_StrmImpl>::get_storage,
    .read           = &_text_istrm_adaptor<_StrmImpl>::read,
    .read_at        = &_text_istrm_adaptor<_StrmImpl>::read_at,
    .seek_rpos      = &_text_istrm_adaptor<_StrmImpl>::seek_rpos,
    .peek           = &_text_istrm_adaptor<_StrmImpl>::peek,
    .readln         = &_text_istrm_adaptor<_StrmImpl>::readln,
    .getline        = &_text_istrm_adaptor<_StrmImpl>::getline,
};


template<typename _StrmImpl>
jw_text_ostream_vtbl_t _text_ostrm_adaptor<_StrmImpl>::s_vtbl = {
    .close          = &_text_ostrm_adaptor<_StrmImpl>::close,
    .get_storage    = &_text_ostrm_adaptor<_StrmImpl>::get_storage,
    .write          = &_text_ostrm_adaptor<_StrmImpl>::write,
    .write_at       = &_text_ostrm_adaptor<_StrmImpl>::write_at,
    .seek_wpos      = &_text_ostrm_adaptor<_StrmImpl>::seek_wpos,
    .truncate       = &_text_ostrm_adaptor<_StrmImpl>::truncate,
    .flush          = &_text_ostrm_adaptor<_StrmImpl>::flush,
    .sync           = &_text_ostrm_adaptor<_StrmImpl>::sync,
    .printf         = &_text_ostrm_adaptor<_StrmImpl>::printf,
    ._vprintf       = &_text_ostrm_adaptor<_StrmImpl>::_vprintf,
};

template<typename _StrmImpl>
jw_text_stream_vtbl_t _text_strm_adaptor<_StrmImpl>::s_vtbl = {
    .close          = &_text_strm_adaptor<_StrmImpl>::close,
    .get_storage    = &_text_strm_adaptor<_StrmImpl>::get_storage,
    .read           = &_text_strm_adaptor<_StrmImpl>::read,
    .read_at        = &_text_strm_adaptor<_StrmImpl>::read_at,
    .seek_rpos      = &_text_strm_adaptor<_StrmImpl>::seek_rpos,
    .write          = &_text_strm_adaptor<_StrmImpl>::write,
    .write_at       = &_text_strm_adaptor<_StrmImpl>::write_at,
    .seek_wpos      = &_text_strm_adaptor<_StrmImpl>::seek_wpos,
    .truncate       = &_text_strm_adaptor<_StrmImpl>::truncate,
    .flush          = &_text_strm_adaptor<_StrmImpl>::flush,
    .sync           = &_text_strm_adaptor<_StrmImpl>::sync,
    .peek           = &_text_strm_adaptor<_StrmImpl>::peek,
    .readln         = &_text_strm_adaptor<_StrmImpl>::readln,
    .getline        = &_text_strm_adaptor<_StrmImpl>::getline,
    .printf         = &_text_strm_adaptor<_StrmImpl>::printf,
    ._vprintf       = &_text_strm_adaptor<_StrmImpl>::_vprintf,
};


}