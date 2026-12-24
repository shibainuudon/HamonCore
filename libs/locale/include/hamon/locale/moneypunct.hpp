/**
 *	@file	moneypunct.hpp
 *
 *	@brief	moneypunct の定義
 */

#ifndef HAMON_LOCALE_MONEYPUNCT_HPP
#define HAMON_LOCALE_MONEYPUNCT_HPP

#include <hamon/locale/money_base.hpp>
#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.7.4 Class template moneypunct[locale.moneypunct]
template <typename charT, bool International = false>
class moneypunct : public locale::facet, public money_base
{
public:
	using char_type = charT;
	using string_type = hamon::basic_string<charT>;

	explicit HAMON_CXX20_CONSTEXPR
	moneypunct(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

#if 0
	charT decimal_point() const
	{
		// [locale.moneypunct.members]/1
		return do_decimal_point();
	}

	charT thousands_sep() const
	{
		// [locale.moneypunct.members]/1
		return do_thousands_sep();
	}

	hamon::string grouping() const
	{
		// [locale.moneypunct.members]/1
		return do_grouping();
	}

	string_type curr_symbol() const
	{
		// [locale.moneypunct.members]/1
		return do_curr_symbol();
	}

	string_type positive_sign() const
	{
		// [locale.moneypunct.members]/1
		return do_positive_sign();
	}

	string_type negative_sign() const
	{
		// [locale.moneypunct.members]/1
		return do_negative_sign();
	}

	int frac_digits() const
	{
		// [locale.moneypunct.members]/1
		return do_frac_digits();
	}

	pattern pos_format() const
	{
		// [locale.moneypunct.members]/1
		return do_pos_format();
	}

	pattern neg_format() const
	{
		// [locale.moneypunct.members]/1
		return do_neg_format();
	}
#endif

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<moneypunct>();
	}

	static const bool intl = International;

protected:
	HAMON_CXX20_CONSTEXPR
	~moneypunct() override
	{}

#if 0
	virtual charT         do_decimal_point() const;
	virtual charT         do_thousands_sep() const;
	virtual hamon::string do_grouping()      const;
	virtual string_type   do_curr_symbol()   const;
	virtual string_type   do_positive_sign() const;
	virtual string_type   do_negative_sign() const;
	virtual int           do_frac_digits()   const;
	virtual pattern       do_pos_format()    const;
	virtual pattern       do_neg_format()    const;
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_MONEYPUNCT_HPP
