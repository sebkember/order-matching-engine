#ifndef _SBE_SBE_H_
#define _SBE_SBE_H_

#include <cstdint>
#include <limits>

// Byte-swap macros — x64 Windows is always little-endian, so little-endian encode is a no-op
#if defined(WIN32) || defined(_WIN32)
#  include <stdlib.h>
#  define SBE_BIG_ENDIAN_ENCODE_16(v)   _byteswap_ushort(v)
#  define SBE_BIG_ENDIAN_ENCODE_32(v)   _byteswap_ulong(v)
#  define SBE_BIG_ENDIAN_ENCODE_64(v)   _byteswap_uint64(v)
#  define SBE_LITTLE_ENDIAN_ENCODE_16(v) (v)
#  define SBE_LITTLE_ENDIAN_ENCODE_32(v) (v)
#  define SBE_LITTLE_ENDIAN_ENCODE_64(v) (v)
#elif __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#  define SBE_BIG_ENDIAN_ENCODE_16(v)   __builtin_bswap16(v)
#  define SBE_BIG_ENDIAN_ENCODE_32(v)   __builtin_bswap32(v)
#  define SBE_BIG_ENDIAN_ENCODE_64(v)   __builtin_bswap64(v)
#  define SBE_LITTLE_ENDIAN_ENCODE_16(v) (v)
#  define SBE_LITTLE_ENDIAN_ENCODE_32(v) (v)
#  define SBE_LITTLE_ENDIAN_ENCODE_64(v) (v)
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#  define SBE_LITTLE_ENDIAN_ENCODE_16(v) __builtin_bswap16(v)
#  define SBE_LITTLE_ENDIAN_ENCODE_32(v) __builtin_bswap32(v)
#  define SBE_LITTLE_ENDIAN_ENCODE_64(v) __builtin_bswap64(v)
#  define SBE_BIG_ENDIAN_ENCODE_16(v)   (v)
#  define SBE_BIG_ENDIAN_ENCODE_32(v)   (v)
#  define SBE_BIG_ENDIAN_ENCODE_64(v)   (v)
#else
#  error "Byte order not detected"
#endif

// Bounds check — on MSVC __builtin_expect is not available
#if defined(SBE_NO_BOUNDS_CHECK)
#  define SBE_BOUNDS_CHECK_EXPECT(exp, c) (false)
#elif defined(_MSC_VER)
#  define SBE_BOUNDS_CHECK_EXPECT(exp, c) (exp)
#else
#  define SBE_BOUNDS_CHECK_EXPECT(exp, c) (__builtin_expect(exp, c))
#endif

// Null values
#define SBE_NULLVALUE_INT8   (std::numeric_limits<std::int8_t>::min())
#define SBE_NULLVALUE_INT16  (std::numeric_limits<std::int16_t>::min())
#define SBE_NULLVALUE_INT32  (std::numeric_limits<std::int32_t>::min())
#define SBE_NULLVALUE_INT64  (std::numeric_limits<std::int64_t>::min())
#define SBE_NULLVALUE_UINT8  (std::numeric_limits<std::uint8_t>::max())
#define SBE_NULLVALUE_UINT16 (std::numeric_limits<std::uint16_t>::max())
#define SBE_NULLVALUE_UINT32 (std::numeric_limits<std::uint32_t>::max())
#define SBE_NULLVALUE_UINT64 (std::numeric_limits<std::uint64_t>::max())

namespace sbe {

struct MetaAttribute
{
    enum Attribute
    {
        EPOCH,
        TIME_UNIT,
        SEMANTIC_TYPE,
        PRESENCE
    };
};

union sbe_float_as_uint_t
{
    float    fp_value;
    std::uint32_t uint_value;
};

union sbe_double_as_uint_t
{
    double   fp_value;
    std::uint64_t uint_value;
};

}

#endif
