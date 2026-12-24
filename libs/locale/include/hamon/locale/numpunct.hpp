/**
 *	@file	numpunct.hpp
 *
 *	@brief	numpunct の定義
 */

#ifndef HAMON_LOCALE_NUMPUNCT_HPP
#define HAMON_LOCALE_NUMPUNCT_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.4.1 Class template numpunct[locale.numpunct]
template <typename charT>
class numpunct : public locale::facet
{
public:
	using char_type = charT;
	using string_type = hamon::basic_string<charT>;

	explicit HAMON_CXX20_CONSTEXPR
	numpunct(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

#if 0
	char_type decimal_point() const
	{
		// [facet.numpunct.members]/1
		return do_decimal_point();
	}

	char_type thousands_sep() const
	{
		// [facet.numpunct.members]/2
		return do_thousands_sep();
	}

	hamon::string grouping() const
	{
		// [facet.numpunct.members]/3
		return do_grouping();
	}

	string_type truename() const
	{
		// [facet.numpunct.members]/4
		return do_truename();
	}

	string_type falsename() const
	{
		// [facet.numpunct.members]/4
		return do_falsename();
	}
#endif

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<numpunct>();
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~numpunct() override
	{}

#if 0
	virtual char_type     do_decimal_point() const;
	virtual char_type     do_thousands_sep() const;
	virtual hamon::string do_grouping()      const;
	virtual string_type   do_truename()      const;               // for bool
	virtual string_type   do_falsename()     const;               // for bool
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_NUMPUNCT_HPP
