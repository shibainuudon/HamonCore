/**
 *	@file	money_put.hpp
 *
 *	@brief	money_put の定義
 */

#ifndef HAMON_LOCALE_MONEY_PUT_HPP
#define HAMON_LOCALE_MONEY_PUT_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/ios/ios_base.hpp>
#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.7.3 Class template money_put[locale.money.put]
template <typename charT, typename OutputIterator = hamon::ostreambuf_iterator<charT>>
class money_put : public locale::facet
{
public:
	using char_type = charT;
	using iter_type = OutputIterator;
	using string_type = hamon::basic_string<charT>;

	explicit HAMON_CXX20_CONSTEXPR
	money_put(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

	iter_type put(iter_type s, bool intl, hamon::ios_base& f, char_type fill, long double quant) const
	{
		// [locale.money.put.members]/1
		return do_put(s, intl, f, fill, quant);
	}

	iter_type put(iter_type s, bool intl, hamon::ios_base& f, char_type fill, string_type const& quant) const
	{
		// [locale.money.put.members]/1
		return do_put(s, intl, f, fill, quant);
	}

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<money_put>();
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~money_put() override
	{}

#if 0
	virtual iter_type do_put(iter_type, bool, hamon::ios_base&, char_type fill, long double units) const;
	virtual iter_type do_put(iter_type, bool, hamon::ios_base&, char_type fill, string_type const& digits) const;
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_MONEY_PUT_HPP
