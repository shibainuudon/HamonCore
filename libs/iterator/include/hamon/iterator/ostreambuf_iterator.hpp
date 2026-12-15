/**
 *	@file	ostreambuf_iterator.hpp
 *
 *	@brief	ostreambuf_iterator の定義
 */

#ifndef HAMON_ITERATOR_OSTREAMBUF_ITERATOR_HPP
#define HAMON_ITERATOR_OSTREAMBUF_ITERATOR_HPP

#include <hamon/iterator/output_iterator_tag.hpp>
#include <hamon/cstddef/ptrdiff_t.hpp>
#include <hamon/ostream/basic_ostream.hpp>
#include <hamon/streambuf/basic_streambuf.hpp>
#include <hamon/string/char_traits.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 24.6.5 Class template ostreambuf_iterator[ostreambuf.iterator]
template <typename charT, typename traits = std::char_traits<charT>>
class ostreambuf_iterator
{
public:
	using iterator_category = hamon::output_iterator_tag;
	using value_type        = void;
	using difference_type   = hamon::ptrdiff_t;
	using pointer           = void;
	using reference         = void;
	using char_type         = charT;
	using traits_type       = traits;
	using streambuf_type    = hamon::basic_streambuf<charT, traits>;
	using ostream_type      = hamon::basic_ostream<charT, traits>;

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostreambuf_iterator(ostream_type& s) HAMON_NOEXCEPT
		// [ostreambuf.iter.cons]/2
		: sbuf_(s.rdbuf())
	{}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostreambuf_iterator(streambuf_type* s) HAMON_NOEXCEPT
		// [ostreambuf.iter.cons]/4
		: sbuf_(s)
	{}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostreambuf_iterator& operator=(charT c)
	{
		// [ostreambuf.iter.ops]/1
		if (sbuf_ && traits_type::eq_int_type(sbuf_->sputc(c), traits_type::eof()))
		{
			sbuf_ = nullptr;
		}

		// [ostreambuf.iter.ops]/2
		return *this;
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostreambuf_iterator& operator*() HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [ostreambuf.iter.ops]/3
		return *this;
	}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostreambuf_iterator& operator++() HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [ostreambuf.iter.ops]/4
		return *this;
	}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	ostreambuf_iterator& operator++(int) HAMON_NOEXCEPT	// noexcept as an extension
	{
		// [ostreambuf.iter.ops]/4
		return *this;
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	bool failed() const HAMON_NOEXCEPT
	{
		// [ostreambuf.iter.ops]/5
		return sbuf_ == nullptr;
	}

private:
	streambuf_type* sbuf_;              // exposition only
};

}	// namespace hamon

#endif // HAMON_ITERATOR_OSTREAMBUF_ITERATOR_HPP
