/**
 *	@file	ostream_iterator.hpp
 *
 *	@brief	ostream_iterator の定義
 */

#ifndef HAMON_ITERATOR_OSTREAM_ITERATOR_HPP
#define HAMON_ITERATOR_OSTREAM_ITERATOR_HPP

#include <hamon/iterator/output_iterator_tag.hpp>
#include <hamon/cstddef/ptrdiff_t.hpp>
#include <hamon/memory/addressof.hpp>
#include <hamon/ostream/basic_ostream.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 24.6.3 Class template ostream_iterator[ostream.iterator]
template <
	typename T,
	typename charT = char,
	typename traits = std::char_traits<charT>	// TODO
>
class ostream_iterator
{
public:
	using iterator_category = hamon::output_iterator_tag;
	using value_type        = void;
	using difference_type   = hamon::ptrdiff_t;
	using pointer           = void;
	using reference         = void;
	using char_type         = charT;
	using traits_type       = traits;
	using ostream_type      = hamon::basic_ostream<charT, traits>;

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostream_iterator(ostream_type& s) HAMON_NOEXCEPT	// noexcept as an extension
		// [ostream.iterator.cons.des]/1
		: out_stream(hamon::addressof(s))
		, delim(nullptr)
	{}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostream_iterator(ostream_type& s, charT const* delimiter) HAMON_NOEXCEPT	// noexcept as an extension
		// [ostream.iterator.cons.des]/2
		: out_stream(hamon::addressof(s))
		, delim(delimiter)
	{}

	ostream_iterator(ostream_iterator const& x) = default;

	~ostream_iterator() = default;

	ostream_iterator& operator=(ostream_iterator const&) = default;

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostream_iterator& operator=(T const& value)
	{
		// [ostream.iterator.ops]/1
		*out_stream << value;
		if (delim)
		{
			*out_stream << delim;
		}
		return *this;
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostream_iterator& operator*() HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [ostream.iterator.ops]/2
		return *this;
	}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostream_iterator& operator++() HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [ostream.iterator.ops]/3
		return *this;
	}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostream_iterator& operator++(int) HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [ostream.iterator.ops]/3
		return *this;
	}

private:
	hamon::basic_ostream<charT, traits>* out_stream;    // exposition only
	charT const* delim;                                 // exposition only
};

}	// namespace hamon

#endif // HAMON_ITERATOR_OSTREAM_ITERATOR_HPP
