#pragma once

#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Unsigned int types
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef size_t usize;

// Signed int types
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

// Floating point types
typedef float f32;
typedef double f64;

// Boolean types
typedef bool b8;

// Static assertions
#if defined(__clang__) || defined(__gcc__)
#define STATIC_ASSERT _Static_assert
#else
#define STATIC_ASSERT static_assert
#endif

#define true 1
#define false 0

#define INVALID_ID_32 4294967295ul
#define INVALID_ID_16 65535u
#define INVALID_ID_8 4294967295u

// Platform detection
#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#if defined(_WIN64)
#define PLATFORM_WINDOWS_64 1
#else
#define PLATFORM_WINDOWS_32 1
#endif
#elif defined(__linux__) || defined(__gnu_linux__)
#define PLATFORM_LINUX 1
#if defined(__ANDROID__)
#define PLATFORM_ANDROID 1
#endif
#elif defined(__unix__)
#define PLATFORM_UNIX 1
#elif defined(_POSIX_VERSION)
#define PLATFORM_POSIX 1
#elif __APPLE__
#define PLATFORM_APPLE 1
#include <TargetConditionals.h>
#if TARGET_IPHONE_SIMULATOR
#define PLATFORM_IOS 1
#define PLATFORM_IOS_SIMULATOR 1
#elif TARGET_OS_IPHONE
#define PLATFORM_IOS 1
#elif TARGET_OS_MAC
#else
#error "Unknown Apple platform"
#endif
#else
#error "Unknown platform!"
#endif

// Compiler detection
#if defined(_MSC_VER)
#define COMPILER_MSVC
#elif defined(__clang__)
#define COMPILER_CLANG
#elif defined(__GNUC__)
#define COMPILER_GCC
#else
#error "Unknown compiler!"
#endif

#ifdef DOEXPORT
#ifdef COMPILER_MSVC
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif
#else
#ifdef COMPILER_MSVC
#define EXPORT __declspec(dllimport)
#else
#define EXPORT
#endif
#endif

// Inlining
#ifdef COMPILER_MSVC
#define STATIC_INLINE __forceinline
#define NOINLINE __declspec(noinline)
#else
#define STATIC_INLINE static inline
#define NOINLINE
#endif

// Defining commonly used byte conversions
#define GIBIBYTES(amount) amount * 1024 * 1024 * 1024
#define MEBIBYTES(amount) amount * 1024 * 1024
#define KIBIBYTES(amount) amount * 1024

#define GIGABYTES(amount) amount * 1000 * 1000 * 1000
#define MEGABYTES(amount) amount * 1000 * 1000
#define KILOBYTES(amount) amount * 1000

// Format specifiers
#define FORMAT_I8 PRIi8
#define FORMAT_I16 PRIi16
#define FORMAT_I32 PRIi32
#define FORMAT_I64 PRIi64

#define FORMAT_U8 PRIu8
#define FORMAT_U16 PRIu16
#define FORMAT_U32 PRIu32
#define FORMAT_U64 "%lu"

#define FORMAT_F32 "%f"
#define FORMAT_F64 "%lf"

#define FORMAT_CHAR "%c"

#define FORMAT_STRING "%s"

#define FORMAT_PTR "%p"

#define ROT_L_32(x, hops) ((x << hops) | (x >> (32 - hops)))
#define ROT_R_32(x, hops) ((x >> hops) | (x << (32 - hops)))

#define ROT_L_64(x, hops) ((x << hops) | (x >> (64 - hops)))
#define ROT_R_64(x, hops) ((x >> hops) | (x << (64 - hops)))
