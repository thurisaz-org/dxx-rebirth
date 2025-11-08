#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <type_traits>

#if defined(_MSC_VER)
#include <intrin.h>

#ifndef __has_builtin
#define __has_builtin(x) 0
#endif

#ifndef __builtin_expect
#define __builtin_expect(expr, value) (expr)
#endif

#ifndef __builtin_unreachable
#define __builtin_unreachable() __assume(0)
#endif

#ifndef __builtin_trap
#define __builtin_trap() (__debugbreak(), __assume(0))
#endif

#ifndef __builtin_debugtrap
#define __builtin_debugtrap() __debugbreak()
#endif

#ifndef __builtin_FILE
#define __builtin_FILE() __FILE__
#endif

#ifndef __builtin_LINE
#define __builtin_LINE() __LINE__
#endif

#ifndef __builtin_FUNCTION
#define __builtin_FUNCTION() __func__
#endif

#ifndef __builtin_constant_p
#define __builtin_constant_p(...) 0
#endif

#ifndef __builtin_object_size
#define __builtin_object_size(PTR, TYPE) static_cast<std::size_t>(-1)
#endif

#ifndef __builtin_bswap16
#define __builtin_bswap16 _byteswap_ushort
#endif

#ifndef __builtin_bswap32
#define __builtin_bswap32 _byteswap_ulong
#endif

#ifndef __builtin_bswap64
#define __builtin_bswap64 _byteswap_uint64
#endif

#ifndef likely
#define likely(expr) (expr)
#endif

#ifndef unlikely
#define unlikely(expr) (expr)
#endif

#undef dxx_compiler_attribute_always_inline
#define dxx_compiler_attribute_always_inline() __forceinline

#undef dxx_compiler_attribute_cold
#define dxx_compiler_attribute_cold

#undef dxx_compiler_attribute_format_arg
#define dxx_compiler_attribute_format_arg(...)

#undef dxx_compiler_attribute_format_printf
#define dxx_compiler_attribute_format_printf(...)

#undef dxx_compiler_attribute_malloc
#define dxx_compiler_attribute_malloc()

#undef dxx_compiler_attribute_nonnull
#define dxx_compiler_attribute_nonnull(...)

#undef dxx_compiler_attribute_used
#define dxx_compiler_attribute_used

#undef dxx_compiler_attribute_unused
#define dxx_compiler_attribute_unused

#undef dxx_compiler_attribute_alloc_size
#define dxx_compiler_attribute_alloc_size(...)

#undef dxx_compiler_attribute_error
#define dxx_compiler_attribute_error(...)

namespace dxx::compiler {

template <typename T>
inline void assume_read(const T &value)
{
	if constexpr (std::is_pointer_v<T>)
	{
		auto ptr = reinterpret_cast<volatile const void * const *>(std::addressof(value));
		(void)*ptr;
	}
	else
	{
		auto *ptr = reinterpret_cast<volatile const unsigned char *>(std::addressof(value));
		(void)*ptr;
	}
}

template <typename T>
inline void assume_read_span(const T &value)
{
	auto *ptr = reinterpret_cast<volatile const unsigned char *>(std::addressof(value));
	for (std::size_t i = 0; i < sizeof(value); ++i)
	{
		(void)ptr[i];
	}
}

} // namespace dxx::compiler

#define DXX_COMPILER_ASSUME_READ(VALUE) ::dxx::compiler::assume_read(VALUE)
#define DXX_COMPILER_ASSUME_READ_SPAN(VALUE) ::dxx::compiler::assume_read_span(VALUE)

#else

namespace dxx::compiler {

template <typename T>
inline void assume_read(const T &value)
{
	asm("" :: "rm"(value));
}

template <typename T>
inline void assume_read_span(const T &value)
{
	constexpr std::size_t count = sizeof(value) / sizeof(unsigned char);
	const auto *ptr = reinterpret_cast<const unsigned char *>(std::addressof(value));
	for (std::size_t i = 0; i < count; ++i)
	{
		const unsigned char byte = ptr[i];
		asm("" :: "rm"(byte));
	}
}

} // namespace dxx::compiler

#define DXX_COMPILER_ASSUME_READ(VALUE) ::dxx::compiler::assume_read(VALUE)
#define DXX_COMPILER_ASSUME_READ_SPAN(VALUE) ::dxx::compiler::assume_read_span(VALUE)

#endif

