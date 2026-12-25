#pragma once
#include <stddef.h>
#include <utility>
#include <jwcxx/allocator.hxx>
#include <jwcxx/array.hxx>
#include <algorithm>
#include <string.h>
#include <jw/panic.h>
#include <iterator>

namespace jwcxx {
template<typename _Ty>
struct vector {
private:
    using allocator = jwcxx::allocator<_Ty>;

    static constexpr size_t S_INIT_CAP = 4UL;
    static allocator s_alloc;

    _Ty    *m_data      = nullptr;
    size_t  m_length    = 0UL;
    size_t  m_capacity  = 0UL;

    static inline _Ty *_create_array(size_t capacity) noexcept {
        return s_alloc.allocate(capacity);
    }

    static inline _Ty *_create_array(
        const _Ty  *src_arr,
        size_t      src_len,
        size_t      capacity
    ) noexcept {
        JW_PANIC_IF(src_len > capacity);
        JW_PANIC_IF(src_len && !src_arr);
        _Ty *arr = s_alloc.allocate(capacity);
        if (!arr) return nullptr;
        if (src_arr) {
            for (size_t i = 0UL; i != src_len; ++i)
                ::new (static_cast<void*>(arr + i)) _Ty(src_arr[i]);
        }
        return arr;
    }

    static inline void _array_cleanup(_Ty *arr, size_t arr_len) noexcept {
        if (!arr) return;
        for (size_t i = 0UL; i != arr_len; ++i)
            arr[i].~_Ty();
    }

    static inline void _destroy_array(
        _Ty    *arr,
        size_t  arr_len,
        size_t  arr_cap
    ) noexcept {
        if (!arr) return;
        _array_cleanup(arr, arr_len);
        s_alloc.deallocate(arr, arr_cap);
    }

public:
    vector() noexcept = default;
    ~vector() noexcept {
        if (!m_data) return;
        _destroy_array(m_data, m_length, m_capacity);        

        m_data      = nullptr;
        m_length    = 0UL;
        m_capacity  = 0UL;
    }
    bool reserve(size_t new_cap) noexcept {
        JW_PANIC_IF(m_length > m_capacity);
        JW_PANIC_IF(m_length && !m_data);
        if (new_cap <= m_capacity) return true;

        _Ty *new_arr = _create_array(std::move(m_data), m_length, new_cap);
        if (!new_arr) return false;
        _destroy_array(m_data, m_length, m_capacity);

        m_data      = new_arr;
        m_capacity  = new_cap;
        return true;
    }
    void clear() noexcept {
        JW_PANIC_IF(m_length > m_capacity);
        JW_PANIC_IF(m_length && !m_data);
        _array_cleanup(m_data, m_length);
        m_length = 0UL;
    }
    template<typename... Args>
    _Ty *emplace_back(Args &&...args_rr) noexcept {
        if (m_length < m_capacity) {
            if (m_length + 1 < m_length) return nullptr;
            return ::new (&m_data[m_length++]) _Ty(std::forward<Args>(args_rr)...);
        } else {
            if (m_capacity * 2 < m_capacity) return nullptr;
            size_t new_cap = (m_capacity) ? m_capacity * 2 : S_INIT_CAP;
            _Ty *new_arr = _create_array(std::move(m_data), m_length, new_cap);
            if (!new_arr) return nullptr;
            _Ty *ret_elem_p = ::new (&new_arr[m_length]) _Ty(std::forward<Args>(args_rr)...);
            _destroy_array(m_data, m_length, m_capacity);
            m_data = new_arr;
            m_capacity = new_cap;
            ++m_length;
            return ret_elem_p;
        }
    }
    _Ty *push_back(const _Ty &elem_r) noexcept {
        return this->emplace_back(elem_r);
    }
    _Ty *push_back(_Ty &&elem_rr) noexcept {
        return this->emplace_back(std::move(elem_rr));
    }
    void pop_back() noexcept {
        if (!m_length) return;
        m_data[--m_length].~_Ty();
    }
    size_t length() const noexcept { return m_length; }
    size_t capacity() const noexcept { return m_capacity; }
    _Ty *data() noexcept { return m_data; }
    const _Ty *data() const noexcept { return m_data; }

    _Ty &front() noexcept { return *m_data; }
    const _Ty &front() const noexcept { return *m_data; }
    _Ty &back() noexcept { return *(m_data + m_length - 1); }
    const _Ty &back() const noexcept { return *(m_data + m_length - 1); }
    
    _Ty *get(size_t idx) noexcept {
        return (idx >= m_length) ? nullptr : m_data + idx;
    }
    const _Ty *get(size_t idx) const noexcept {
        return (idx >= m_length) ? nullptr : m_data + idx;
    }
    _Ty &operator[](size_t idx) noexcept { return *(m_data + idx); }
    const _Ty &operator[](size_t idx) const noexcept { return *(m_data + idx); }

    using iterator = _Ty *;
    using const_iterator = const _Ty *;
    iterator begin() noexcept { return (m_data) ? m_data : nullptr; }
    iterator end() noexcept { return (m_data) ? m_data + m_length : nullptr; }
    const_iterator begin() const noexcept { return m_data; }
    const_iterator end() const noexcept { return m_data + m_length; }

    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    reverse_iterator rbegin() noexcept { return std::make_reverse_iterator(this->end()); }
    reverse_iterator rend() noexcept { return std::make_reverse_iterator(this->begin()); }
    const_reverse_iterator rbegin() const noexcept { return std::make_reverse_iterator(this->end()); }
    const_reverse_iterator rend() const noexcept { return std::make_reverse_iterator(this->begin()); }

    vector(const vector &) = delete;
    vector &operator=(const vector &) = delete;
    vector(vector &&other_rr) noexcept :
        m_data(other_rr.m_data),
        m_length(other_rr.m_length),
        m_capacity(other_rr.m_capacity)
    {
        other_rr.m_data     = nullptr;
        other_rr.m_length   = 0UL;
        other_rr.m_capacity = 0UL;
    } 
};
template<typename _Ty>
typename vector<_Ty>::allocator s_alloc = {};


template<typename _Ty>
struct fixed_vector {
private:
    _Ty    *m_data      = nullptr;
    size_t  m_length    = 0UL;
    size_t  m_capacity  = 0UL;

    static inline void _array_cleanup(_Ty *arr, size_t arr_len) noexcept {
        if (!arr) return;
        for (size_t i = 0UL; i != arr_len; ++i)
            arr[i].~_Ty();
    }

public:
    fixed_vector(_Ty *arrp, size_t arrsz) noexcept :
        m_data(arrp), m_capacity(arrsz) {}

    template<size_t _N>
    fixed_vector(array<_Ty, _N> &arr_ref) noexcept :
        m_data(arr_ref), m_capacity(_N) {}

    ~fixed_vector() noexcept {
        if (!m_data) return;
        _array_cleanup(m_data, m_length);
    }

    bool reserve(size_t new_cap) noexcept {
        JW_PANIC_IF(m_length > m_capacity);
        JW_PANIC_IF(m_length && !m_data);
        return (new_cap <= m_capacity);
    }
    void clear() noexcept {
        JW_PANIC_IF(m_length > m_capacity);
        JW_PANIC_IF(m_length && !m_data);
        _array_cleanup(m_data, m_length);
        m_length = 0UL;
    }
    template<typename... Args>
    _Ty *emplace_back(Args &&...args_rr) noexcept {
        if (m_length + 1 < m_length || m_length >= m_capacity) return nullptr;
        return ::new (&m_data[m_length++]) _Ty(std::forward<Args>(args_rr)...);
    }
    _Ty *push_back(const _Ty &elem_r) noexcept {
        return this->emplace_back(elem_r);
    }
    _Ty *push_back(_Ty &&elem_rr) noexcept {
        return this->emplace_back(std::move(elem_rr));
    }
    void pop_back() noexcept {
        if (!m_length) return;
        m_data[--m_length].~_Ty();
    }
    size_t length() const noexcept { return m_length; }
    size_t capacity() const noexcept { return m_capacity; }
    _Ty *data() noexcept { return m_data; }
    const _Ty *data() const noexcept { return m_data; }

    _Ty &front() noexcept { return *m_data; }
    const _Ty &front() const noexcept { return *m_data; }
    _Ty &back() noexcept { return *(m_data + m_length - 1); }
    const _Ty &back() const noexcept { return *(m_data + m_length - 1); }
    
    _Ty *get(size_t idx) noexcept {
        return (idx >= m_length) ? nullptr : m_data + idx;
    }
    const _Ty *get(size_t idx) const noexcept {
        return (idx >= m_length) ? nullptr : m_data + idx;
    }
    _Ty &operator[](size_t idx) noexcept { return *(m_data + idx); }
    const _Ty &operator[](size_t idx) const noexcept { return *(m_data + idx); }

    using iterator = _Ty *;
    using const_iterator = const _Ty *;
    iterator begin() noexcept { return (m_data) ? m_data : nullptr; }
    iterator end() noexcept { return (m_data) ? m_data + m_length : nullptr; }
    const_iterator begin() const noexcept { return m_data; }
    const_iterator end() const noexcept { return m_data + m_length; }

    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    reverse_iterator rbegin() noexcept { return std::make_reverse_iterator(this->end()); }
    reverse_iterator rend() noexcept { return std::make_reverse_iterator(this->begin()); }
    const_reverse_iterator rbegin() const noexcept { return std::make_reverse_iterator(this->end()); }
    const_reverse_iterator rend() const noexcept { return std::make_reverse_iterator(this->begin()); }

    fixed_vector(const fixed_vector &) = delete;
    fixed_vector &operator=(const fixed_vector &) = delete;
    fixed_vector(fixed_vector &&other_rr) noexcept :
        m_data(other_rr.m_data),
        m_length(other_rr.m_length),
        m_capacity(other_rr.m_capacity)
    {
        other_rr.m_data     = nullptr;
        other_rr.m_length   = 0UL;
        other_rr.m_capacity = 0UL;
    } 
};

}