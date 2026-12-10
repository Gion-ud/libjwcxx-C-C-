#pragma once
#include <stddef.h>
#include <stdint.h>
#include <jw/elfhash.h>
#include <jw/fnv1a_hash.h>
typedef uint32_t (*jwkv_hash32_fn)(const void *, size_t);

