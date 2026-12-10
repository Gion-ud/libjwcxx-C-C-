#pragma once

#include <jwcxx/buffer.hxx>
#include <jw/panic.h>
#include <initializer_list>

namespace jwcxx {
    
struct _string_base {
protected:
    buffer *m_bufp = nullptr;

    _string_base() noexcept = default;
    void _init_impl(buffer *bufp) noexcept {
        m_bufp = bufp;
        m_bufp->reset();
        m_bufp->putc('\0');
    }
    ~_string_base() = default;
private:
    bool _append_impl(const jwcxx::buffer_view &bv_r) noexcept {
        if (!bv_r.length()) return true;
        m_bufp->popc();
        if (!m_bufp->append(bv_r)) {
            m_bufp->putc('\0');
            return false;
        }
        m_bufp->putc('\0');
        return true;
    }
public:
    buffer *getbuf() noexcept { return m_bufp; }
    const buffer *getbuf() const noexcept { return m_bufp; }

    const char *data() const noexcept { return m_bufp->data(); }
    char *data() noexcept { return m_bufp->data(); }
    const char *get_cstr() const noexcept { return m_bufp->data(); }

    size_t length() const noexcept {
        return (m_bufp->length()) ? m_bufp->length() - 1 : 0UL;
    }
    size_t capacity() const noexcept {
        return (m_bufp->capacity()) ? m_bufp->capacity() - 1 : 0UL;
    }

    bool reserve(size_t size) noexcept {
        return m_bufp->reserve(size + 1);
    }
    bool truncate(size_t length) noexcept {
        if (!m_bufp->truncate(length + 1)) return false;
        m_bufp->popc();
        m_bufp->putc('\0');
        return true;
    }

    bool append(const buffer_view &bv_r) noexcept {
        return this->_append_impl(bv_r);
    }
    bool append(const string_view &sv_r) noexcept {
        return this->_append_impl(sv_r);
    }
    bool append(const char *cstr) noexcept {
        return this->_append_impl(string_view(cstr));
    }
    bool append(const _string_base &str_r) noexcept {
        return this->_append_impl(string_view(str_r.get_cstr()));
    }

    bool append_bulk(const std::initializer_list<const char *> &cstr_list_ref, const char *delim_cstr = "") noexcept {
        for (const char *cstr : cstr_list_ref) {
            if (!this->_append_impl(string_view(cstr))) {
                return false;
            }
            if (!this->_append_impl(string_view(delim_cstr))) {
                return false;
            }
        }
        return true;
    }
    bool append_bulk(const std::initializer_list<string_view> &sv_list_ref, const char *delim_cstr = "") noexcept {
        for (const string_view &svr : sv_list_ref) {
            if (!this->_append_impl(svr))
                return false;

            if (!this->_append_impl(string_view(delim_cstr)))
                return false;
        }
        return true;
    }

    jw_char *begin() noexcept { return this->data(); }
    const jw_char *begin() const noexcept { return this->data(); }
    jw_char *end() noexcept { return this->data() + this->length(); }
    const jw_char *end() const noexcept { return this->data() + this->length(); }

    bool putc(int ch) noexcept {
        m_bufp->popc();
        m_bufp->putc(ch);
        if (!m_bufp->putc('\0')) {
            m_bufp->popc();
            m_bufp->putc('\0');
            return false;
        }
        return true;
    }

    int popc() noexcept {
        m_bufp->popc();
        int ch = m_bufp->popc();
        m_bufp->putc('\0');
        return ch;
    }

    string_view get_view() const noexcept { return buffer_view(this->data(), this->length()); }
    void reset() noexcept {
        m_bufp->reset();
        m_bufp->putc('\0');
    }

    int _append_vprintf(const char *fmt, va_list args) noexcept {
        va_list _args;
        va_copy(_args, args);
        int len = vsnprintf(nullptr, 0UL, fmt, _args);
        va_end(_args);
        if (len < 0) return len;
    
        jw_uoff_t dest_off = this->length();
        jw_size_t new_bufsz = dest_off + len + 1;
        if (!m_bufp->truncate(new_bufsz)) return -1;
        int ret = vsnprintf(this->begin() + dest_off, len + 1, fmt, args);
        return ret;
    }

    int append_printf(const char *fmt, ...) noexcept {
        va_list args;
        va_start(args, fmt);
        int ret = this->_append_vprintf(fmt, args);
        va_end(args);
        return ret;
    }
};

struct dyn_string : public _string_base
{
private:
    dyn_buffer m_buf_impl = {};
public:
    dyn_string() noexcept : _string_base() {
        this->_init_impl(&m_buf_impl);
    }
    dyn_string(const char *cstr) noexcept : _string_base() {
        this->_init_impl(&m_buf_impl);
        this->append(cstr);
    }
    dyn_string(const jwcxx::string_view &sv_r) noexcept : _string_base() {
        this->_init_impl(&m_buf_impl);
        this->append(sv_r);
    }
    ~dyn_string() noexcept = default;

    dyn_string(const dyn_string &other_r) noexcept : _string_base() {
        this->_init_impl(&m_buf_impl);
        this->append(other_r);
    }
    dyn_string &operator=(const dyn_string &rhs_r) noexcept {
        if (this == &rhs_r) return *this;
        this->~dyn_string();
        return *::new (this) dyn_string(rhs_r);
    }

    bool append_bulk(const std::initializer_list<dyn_string> &sv_list_ref, const char *delim_cstr = "") noexcept {
        for (const auto &str_ref : sv_list_ref) {
            if (!this->append(str_ref))
                return false;

            if (!this->append(delim_cstr))
                return false;
        }
        return true;
    }
};

using string = dyn_string;


}