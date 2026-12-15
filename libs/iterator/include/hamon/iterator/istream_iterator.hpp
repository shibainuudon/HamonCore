/**
 *	@file	istream_iterator.hpp
 *
 *	@brief	istream_iterator の定義
 */

#ifndef HAMON_ITERATOR_ISTREAM_ITERATOR_HPP
#define HAMON_ITERATOR_ISTREAM_ITERATOR_HPP

#include <hamon/iterator/default_sentinel_t.hpp>
#include <hamon/iterator/input_iterator_tag.hpp>
#include <hamon/concepts/detail/cpp17_default_constructible.hpp>
#include <hamon/concepts/detail/cpp17_copy_assignable.hpp>
#include <hamon/concepts/detail/cpp17_copy_constructible.hpp>
#include <hamon/cstddef/ptrdiff_t.hpp>
#include <hamon/detail/assert.hpp>
#include <hamon/istream/basic_istream.hpp>
#include <hamon/memory/addressof.hpp>
#include <hamon/string/char_traits.hpp>
#include <hamon/type_traits/is_nothrow_copy_constructible.hpp>
#include <hamon/type_traits/is_nothrow_default_constructible.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 24.6.2 Class template istream_iterator[istream.iterator]
template <
	typename T,
	typename charT = char,
	typename traits = std::char_traits<charT>,	// TODO
	typename Distance = hamon::ptrdiff_t
>
class istream_iterator
{
public:
	// [istream.iterator.general]/2
	static_assert(hamon::detail::cpp17_default_constructible<T>, "");
	static_assert(hamon::detail::cpp17_copy_constructible<T>, "");
	static_assert(hamon::detail::cpp17_copy_assignable<T>, "");

	using iterator_category = hamon::input_iterator_tag;
	using value_type        = T;
	using difference_type   = Distance;
	using pointer           = T const*;
	using reference         = T const&;
	using char_type         = charT;
	using traits_type       = traits;
	using istream_type      = hamon::basic_istream<charT, traits>;

	HAMON_CXX14_CONSTEXPR
	istream_iterator()
		HAMON_NOEXCEPT_IF(hamon::is_nothrow_default_constructible_v<T>)	// noexcept as an extension
		// [istream.iterator.cons]/1
		: in_stream(nullptr)
		, value()
	{}

	HAMON_CXX14_CONSTEXPR
	istream_iterator(hamon::default_sentinel_t)
		HAMON_NOEXCEPT_IF(hamon::is_nothrow_default_constructible_v<T>)	// noexcept as an extension
		// [istream.iterator.cons]/1
		: in_stream(nullptr)
		, value()
	{}

	istream_iterator(istream_type& s)
		// [istream.iterator.cons]/4
		: in_stream(hamon::addressof(s))
		, value()
	{
		this->operator++();
	}

	HAMON_CXX14_CONSTEXPR
	istream_iterator(istream_iterator const& x)
		HAMON_NOEXCEPT_IF(hamon::is_nothrow_copy_constructible_v<T>)	// [istream.iterator.cons]/6
		// [istream.iterator.cons]/5
		: in_stream(x.in_stream)
		, value(x.value)
	{}

	~istream_iterator() = default;
	istream_iterator& operator=(istream_iterator const&) = default;

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	T const& operator*() const HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [istream.iterator.ops]/1
		HAMON_ASSERT(in_stream != nullptr);

		// [istream.iterator.ops]/2
		return value;
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	T const* operator->() const HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [istream.iterator.ops]/3
		HAMON_ASSERT(in_stream != nullptr);

		// [istream.iterator.ops]/4
		return hamon::addressof(value);
	}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	istream_iterator& operator++()
	{
		// [istream.iterator.ops]/5
		HAMON_ASSERT(in_stream != nullptr);

		// [istream.iterator.ops]/6
		if (!(*in_stream >> value))
		{
			in_stream = nullptr;
		}

		// [istream.iterator.ops]/7
		return *this;
	}

#if 0	// C++29
	// TODO
	istream_iterator operator++(int) = default;
#else
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	istream_iterator operator++(int)
	{
		istream_iterator t(*this);
		++(*this);
		return t;
	}
#endif

	template <typename T2, typename charT2, typename traits2, typename Distance2>
	friend
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	bool operator==(
		istream_iterator<T2, charT2, traits2, Distance2> const& x,
		istream_iterator<T2, charT2, traits2, Distance2> const& y) HAMON_NOEXCEPT;	// noexcept as an extension

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	friend bool operator==(istream_iterator const& i, hamon::default_sentinel_t) HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [istream.iterator.ops]/9
		return !i.in_stream;
	}

#if !defined(HAMON_HAS_CXX20_THREE_WAY_COMPARISON)
	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	friend bool operator!=(istream_iterator const& x, hamon::default_sentinel_t y) HAMON_NOEXCEPT	// noexcept as an extension
	{
		return !(x == y);
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	friend bool operator==(hamon::default_sentinel_t x, istream_iterator const& y) HAMON_NOEXCEPT	// noexcept as an extension
	{
		return y == x;
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	friend bool operator!=(hamon::default_sentinel_t x, istream_iterator const& y) HAMON_NOEXCEPT	// noexcept as an extension
	{
		return !(x == y);
	}
#endif

private:
	hamon::basic_istream<charT, traits>* in_stream; // exposition only
	T value;                                // exposition only
};

template <typename T, typename charT, typename traits, typename Distance>
HAMON_NODISCARD	// nodiscard as an extension
HAMON_CXX14_CONSTEXPR	// constexpr as an extension
bool operator==(
	istream_iterator<T, charT, traits, Distance> const& x,
	istream_iterator<T, charT, traits, Distance> const& y) HAMON_NOEXCEPT	// noexcept as an extension
{
	// [istream.iterator.ops]/8
	return x.in_stream == y.in_stream;
}

#if !defined(HAMON_HAS_CXX20_THREE_WAY_COMPARISON)
template <typename T, typename charT, typename traits, typename Distance>
HAMON_NODISCARD	// nodiscard as an extension
HAMON_CXX14_CONSTEXPR	// constexpr as an extension
bool operator!=(
	istream_iterator<T, charT, traits, Distance> const& x,
	istream_iterator<T, charT, traits, Distance> const& y) HAMON_NOEXCEPT	// noexcept as an extension
{
	return !(x == y);
}
#endif

}	// namespace hamon

#endif // HAMON_ITERATOR_ISTREAM_ITERATOR_HPP
