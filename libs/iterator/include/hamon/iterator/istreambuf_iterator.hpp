/**
 *	@file	istreambuf_iterator.hpp
 *
 *	@brief	istreambuf_iterator の定義
 */

#ifndef HAMON_ITERATOR_ISTREAMBUF_ITERATOR_HPP
#define HAMON_ITERATOR_ISTREAMBUF_ITERATOR_HPP

#include <hamon/iterator/input_iterator_tag.hpp>
#include <hamon/iterator/default_sentinel_t.hpp>
#include <hamon/istream/basic_istream.hpp>
#include <hamon/streambuf/basic_streambuf.hpp>
#include <hamon/string/char_traits.hpp>
#include <hamon/type_traits/is_nothrow_copy_constructible.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 24.6.4 Class template istreambuf_iterator[istreambuf.iterator]
template <typename charT, typename traits = std::char_traits<charT>>	// TODO
class istreambuf_iterator
{
public:
	using iterator_category = hamon::input_iterator_tag;
	using value_type        = charT;
	using difference_type   = typename traits::off_type;
	using pointer           = charT*;
	using reference         = charT;
	using char_type         = charT;
	using traits_type       = traits;
	using int_type          = typename traits::int_type;
	using streambuf_type    = hamon::basic_streambuf<charT, traits>;
	using istream_type      = hamon::basic_istream<charT, traits>;

private:
	// 24.6.4.2 Class istreambuf_iterator​::​proxy[istreambuf.iterator.proxy]
	class proxy
	{
		charT keep_;
		hamon::basic_streambuf<charT, traits>* sbuf_;

		HAMON_CXX14_CONSTEXPR	// constexpr as an extension
		proxy(charT c, hamon::basic_streambuf<charT, traits>* sbuf)
			HAMON_NOEXCEPT_IF(hamon::is_nothrow_copy_constructible_v<charT>)	// noexcept as an extension
			: keep_(c)
			, sbuf_(sbuf)
		{}

		friend class istreambuf_iterator;

	public:
		HAMON_NODISCARD	// nodiscard as an extension
		HAMON_CXX14_CONSTEXPR	// constexpr as an extension
		charT operator*() const
			HAMON_NOEXCEPT_IF(hamon::is_nothrow_copy_constructible_v<charT>)	// noexcept as an extension
		{
			return keep_;
		}
	};

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	bool is_eof() const
	{
		return sbuf_ == nullptr ||
			traits_type::eq_int_type(sbuf_->sgetc(), traits_type::eof());
	}

public:
	HAMON_CXX14_CONSTEXPR
	istreambuf_iterator() HAMON_NOEXCEPT
		// [istreambuf.iterator.cons]/2
		: sbuf_(nullptr)
	{}

	HAMON_CXX14_CONSTEXPR
	istreambuf_iterator(hamon::default_sentinel_t) HAMON_NOEXCEPT
		// [istreambuf.iterator.cons]/2
		: sbuf_(nullptr)
	{}

	istreambuf_iterator(istreambuf_iterator const&) HAMON_NOEXCEPT = default;
	~istreambuf_iterator() = default;

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	istreambuf_iterator(istream_type& s) HAMON_NOEXCEPT
		// [istreambuf.iterator.cons]/3
		: sbuf_(s.rdbuf())
	{}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	istreambuf_iterator(streambuf_type* s) HAMON_NOEXCEPT
		// [istreambuf.iterator.cons]/4
		: sbuf_(s)
	{}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	istreambuf_iterator(proxy const& p) HAMON_NOEXCEPT
		// [istreambuf.iterator.cons]/5
		: sbuf_(p.sbuf_)
	{}

	istreambuf_iterator& operator=(istreambuf_iterator const&) HAMON_NOEXCEPT = default;

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	charT operator*() const
	{
		// [istreambuf.iterator.ops]/1
		return static_cast<charT>(sbuf_->sgetc());
	}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	istreambuf_iterator& operator++()
	{
		// [istreambuf.iterator.ops]/2
		sbuf_->sbumpc();

		// [istreambuf.iterator.ops]/3
		return *this;
	}

	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	proxy operator++(int)
	{
		// [istreambuf.iterator.ops]/4
		return proxy(static_cast<charT>(sbuf_->sbumpc()), sbuf_);
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	bool equal(istreambuf_iterator const& b) const
	{
		return this->is_eof() == b.is_eof();
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	friend bool operator==(istreambuf_iterator const& i, hamon::default_sentinel_t s)
	{
		// [istreambuf.iterator.ops]/7
		return i.equal(s);
	}

#if !defined(HAMON_HAS_CXX20_THREE_WAY_COMPARISON)
	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	friend bool operator!=(istreambuf_iterator const& i, hamon::default_sentinel_t s)
	{
		return !(i == s);
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	friend bool operator==(hamon::default_sentinel_t i, istreambuf_iterator const& s)
	{
		return s == i;
	}

	HAMON_NODISCARD	// nodiscard as an extension
	HAMON_CXX14_CONSTEXPR	// constexpr as an extension
	friend bool operator!=(hamon::default_sentinel_t i, istreambuf_iterator const& s)
	{
		return !(i == s);
	}
#endif

private:
	streambuf_type* sbuf_;              // exposition only
};

template <typename charT, typename traits>
HAMON_NODISCARD	// nodiscard as an extension
HAMON_CXX14_CONSTEXPR	// constexpr as an extension
bool operator==(
	istreambuf_iterator<charT, traits> const& a,
	istreambuf_iterator<charT, traits> const& b)
{
	// [istreambuf.iterator.ops]/6
	return a.equal(b);
}

#if !defined(HAMON_HAS_CXX20_THREE_WAY_COMPARISON)
template <typename charT, typename traits>
HAMON_NODISCARD	// nodiscard as an extension
HAMON_CXX14_CONSTEXPR	// constexpr as an extension
bool operator!=(
	istreambuf_iterator<charT, traits> const& a,
	istreambuf_iterator<charT, traits> const& b)
{
	return !(a == b);
}
#endif

}	// namespace hamon

#endif // HAMON_ITERATOR_ISTREAMBUF_ITERATOR_HPP
