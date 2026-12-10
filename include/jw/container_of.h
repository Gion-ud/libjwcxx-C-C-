#pragma once

#define JW_STRUCT_MEMBER_TYPE(Type, member) __typeof__(((Type*)0)->member)
#define jw_container_of(ptr, ContainerType, member) ({\
    const JW_STRUCT_MEMBER_TYPE(ContainerType, member) *__mptr = (ptr);\
    (ContainerType*)((char*)__mptr - offsetof(ContainerType, member));\
})

