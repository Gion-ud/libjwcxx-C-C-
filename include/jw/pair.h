#pragma once

#define _JW_UNNAMED_PAIR_TYPE(T1, T2) \
    struct {        \
        T1  first;  \
        T2  second; \
    }

#define JW_DECL_PAIR_TYPE(T1, T2) \
    typedef _JW_UNNAMED_PAIR_TYPE(T1, T2) __jw_c_pair_type_##T1##_##T2

#define JW_PAIR_TYPEDEF(PairTypeName, T1, T2) \
    typedef _JW_UNNAMED_PAIR_TYPE(T1, T2) PairTypeName

#define jw_pair_type(T1, T2) _JW_UNNAMED_PAIR_TYPE(T1, T2)





