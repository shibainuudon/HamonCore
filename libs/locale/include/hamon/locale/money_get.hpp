/**
 *	@file	money_get.hpp
 *
 *	@brief	money_get の定義
 */

#ifndef HAMON_LOCALE_MONEY_GET_HPP
#define HAMON_LOCALE_MONEY_GET_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/ios/ios_base.hpp>
#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.7.2 Class template money_get[locale.money.get]
template <typename charT, typename InputIterator = hamon::istreambuf_iterator<charT>>
class money_get : public locale::facet
{
public:
	using char_type = charT;
	using iter_type = InputIterator;
	using string_type = hamon::basic_string<charT>;

	explicit HAMON_CXX20_CONSTEXPR
	money_get(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

	iter_type get(iter_type s, iter_type end, bool intl, hamon::ios_base& f, hamon::ios_base::iostate& err, long double& quant) const
	{
		// [locale.money.get.members]/1
		return do_get(s, end, intl, f, err, quant);
	}

	iter_type get(iter_type s, iter_type end, bool intl, hamon::ios_base& f, hamon::ios_base::iostate& err, string_type& quant) const
	{
		// [locale.money.get.members]/1
		return do_get(s, end, intl, f, err, quant);
	}

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<money_get>();
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~money_get() override
	{}

#if 0
	virtual iter_type do_get(iter_type, iter_type, bool, hamon::ios_base&, hamon::ios_base::iostate& err, long double& units) const;
	virtual iter_type do_get(iter_type, iter_type, bool, hamon::ios_base&, hamon::ios_base::iostate& err, string_type& digits) const;
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_MONEY_GET_HPP
