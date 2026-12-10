#pragma once
#define _JWARENA_IMPL
#include <jw/align.h>
#include <jw/arena.h>
#include <utility>

namespace jwcxx {

template<size_t _Align, typename _Derived>
struct arena_base : protected jw_arena_t {
    static_assert(jw_is_pow2(_Align), "");
private:
    _Derived *_get_derived() noexcept { return static_cast<_Derived*>(this); }
    const _Derived *_get_derived() const noexcept { return static_cast<const _Derived*>(this); }
protected:
    arena_base() noexcept : jw_arena_t{} {}
public:
    arena_base(const arena_base &) = delete;
    arena_base &operator=(const arena_base &) = delete;
    ~arena_base() noexcept = default;

    static constexpr size_t ALIGN = _Align;

    template<size_t _Align1 = ALIGN>
    void *allocate(
        size_t  size,
        size_t *out_off_p   = nullptr,
        size_t *out_size_p  = nullptr
    ) noexcept {
        static_assert(_Align1 >= ALIGN && jw_is_pow2(_Align1), "");
        return this->_get_derived()->
            template _allocate_impl<_Align1>(size, out_off_p, out_size_p);
    }

    bool reserve(size_t new_size) noexcept {
        return this->_get_derived()->_reserve_impl(new_size);
    }

    bool is_init() const noexcept { return this->_get_derived()->_is_init_impl(); }

    void reset() noexcept { jw_arena_reset(this); }

    template<typename _Ty>
    _Ty *allocate() noexcept {
        return this->allocate<alignof(_Ty)>(sizeof(_Ty));
    }

    template<typename _Ty, typename... Args>
    _Ty *create(Args &&...args_rr) noexcept {
        _Ty *ptr = this->allocate<_Ty>();
        return (!ptr) ? nullptr :
            ::new (ptr) _Ty(std::forward<Args>(args_rr)...);
    }

    ptrdiff_t get_ptr_off(const void *p) const noexcept {
        return jw_arena_get_ptr_off(this, p);
    }
    template<typename _Ty = void>
    _Ty *off_to_ptr(ptrdiff_t off) noexcept {
        return static_cast<_Ty*>(jw_arena_off_to_ptr(this, off));
    }
    template<typename _Ty = void>
    const _Ty *off_to_ptr(ptrdiff_t off) const noexcept {
        return static_cast<_Ty*>(jw_arena_off_to_ptr(this, off));
    }

    const void *data() const noexcept { return this->a_buf; }
    size_t length() const noexcept { return this->a_pos; }
    size_t capacity() const noexcept { return this->a_size; }
};

template<size_t _Align, typename _Derived>
using arena = arena_base<_Align, _Derived>;

template<size_t _Align = JWARENA_ALIGN_DEFAULT>
struct fixed_arena : public arena_base<_Align, fixed_arena<_Align>> {
    friend struct arena_base<_Align, fixed_arena<_Align>>;

    fixed_arena(void *buf_p, size_t size) noexcept :
        arena_base<_Align, fixed_arena<_Align>>()
    {
        jw_arena_init(this, buf_p, size, _Align);
    }

    fixed_arena(const fixed_arena &) = delete;
    fixed_arena &operator=(const fixed_arena &) = delete;
    ~fixed_arena() noexcept { jw_arena_cleanup(this); }

protected:
    static constexpr size_t _ALIGN_IMPL = _Align;

    template<size_t _Align1>
    void *_allocate_impl(
        size_t  size,
        size_t *out_off_p,
        size_t *out_size_p
    ) noexcept {
        static_assert(_Align1 >= _Align && jw_is_pow2(_Align1), "");
        return jw_arena_alloc_aligned(
            this,
            size,
            _Align1,
            out_size_p,
            out_off_p
        );
    }
    bool _reserve_impl(size_t new_size) noexcept {
        return (new_size <= this->capacity()) ? true : false;
    }
    bool _is_init_impl() const noexcept { return true; }
};

template<size_t _Align = JWARENA_ALIGN_DEFAULT>
struct dyn_arena : public arena_base<_Align, dyn_arena<_Align>> {
    friend struct arena_base<_Align, dyn_arena<_Align>>;
private:
    bool    m_is_init   = false;
public:
    static constexpr size_t DEFAULT_SIZE = 32UL;

    dyn_arena(size_t size = DEFAULT_SIZE) noexcept :
        arena_base<_Align, dyn_arena<_Align>>()
    {
        m_is_init = (!jw_dyn_arena_init(this, size, _Align));
    }

    dyn_arena(const dyn_arena &) = delete;
    dyn_arena &operator=(const dyn_arena &) = delete;
    ~dyn_arena() noexcept { jw_dyn_arena_cleanup(this); }

protected:
    static constexpr size_t _ALIGN_IMPL = _Align;

    template<size_t _Align1>
    void *_allocate_impl(
        size_t  size,
        size_t *out_off_p,
        size_t *out_size_p
    ) noexcept {
        static_assert(_Align1 >= _Align && jw_is_pow2(_Align1), "");
        auto rc = jw_dyn_arena_alloc_aligned(
            this,
            size,
            _Align1,
            out_size_p,
            out_off_p
        );
        JW_PANIC_IF(!rc);
        return rc;
    }
    bool _reserve_impl(size_t new_size) noexcept {
        return (jw_dyn_arena_reserve(this, new_size) == 0);
    }
    bool _is_init_impl() const noexcept { return m_is_init; }
};

}