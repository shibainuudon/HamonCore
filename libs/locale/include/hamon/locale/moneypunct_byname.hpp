/**
 *	@file	moneypunct_byname.hpp
 *
 *	@brief	moneypunct_byname の定義
 */

#ifndef HAMON_LOCALE_MONEYPUNCT_BYNAME_HPP
#define HAMON_LOCALE_MONEYPUNCT_BYNAME_HPP

#include <hamon/locale/moneypunct.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.7.5 Class template moneypunct_byname[locale.moneypunct.byname]
template <typename charT, bool Intl = false>
class moneypunct_byname : public moneypunct<charT, Intl>
{
public:
	using pattern = money_base::pattern;
	using string_type = hamon::basic_string<charT>;

	explicit HAMON_CXX20_CONSTEXPR
	moneypunct_byname(char const* name, hamon::size_t refs = 0)
		: moneypunct<charT, Intl>(refs)
	{
		(void)name;
	}

	explicit HAMON_CXX20_CONSTEXPR
	moneypunct_byname(hamon::string const& name, hamon::size_t refs = 0)
		: moneypunct_byname(name.c_str(), refs)
	{}

protected:
	HAMON_CXX20_CONSTEXPR
	~moneypunct_byname() override
	{}
};

}	// namespace hamon

#endif // HAMON_LOCALE_MONEYPUNCT_BYNAME_HPP
