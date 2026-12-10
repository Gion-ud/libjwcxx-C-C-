#pragma once
#include <jw/types.h>
#include <jw/fnv1a_hash.h>
#include <string.h>
#include <new>
#include <iostream>
#include <jwcxx/bufview.hxx>

namespace jwcxx {
    constexpr const auto hash32 = jw_fnv1a_hash32;
    template<size_t N>
    struct string_literal {
    private:
        const char *m_data;
    public:
        constexpr string_literal(const char (&cstr_ref)[N]) noexcept 
            : m_data{cstr_ref}
        {  
        }
        constexpr size_t length() const noexcept {
            return N - 1;
        }
        constexpr const char *data()  const noexcept {
            return this->m_data;
        }
        ~string_literal() noexcept = default;
    };

    template<size_t N>
    constexpr string_literal<N> make_string_literal(const char (&cstr_ref)[N]) {
        return string_literal<N>(cstr_ref);
    }

    struct string_view : public buffer_view {
    public:
        string_view() noexcept : buffer_view() {}
        string_view(const buffer_view &bv_r) noexcept : buffer_view(bv_r) {}
        string_view(const char *cstr) noexcept :
            buffer_view(
                static_cast<const char*>(cstr),
                (cstr) ? strlen(cstr) : 0UL
            )
        {}
        string_view(const void *data, size_t length) noexcept :
            buffer_view(static_cast<const char*>(data), length)
        {}
        template<size_t N>
        string_view(const string_literal<N> &strlit_r) noexcept :
            buffer_view(strlit_r.data(), strlit_r.length())
        {
        }
        void set(const char *cstr) noexcept {
            ::new (this) string_view(cstr);
        }
        const char *data() const noexcept {
            return reinterpret_cast<const char*>(this->buffer_view::data());
        }
        uint32_t hash32() const noexcept {
            return jwcxx::hash32(this->data(), this->length());
        }
    }; // struct string_view


    inline std::ostream &operator<<(
        std::ostream       &os_ref,
        const string_view  &strview_ref
    ) {
        return os_ref.write(strview_ref.data(), strview_ref.length());
    }
}
