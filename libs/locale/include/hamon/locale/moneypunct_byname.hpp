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

namespace hamon
{

// 28.3.4.7.5 Class template moneypunct_byname[locale.moneypunct.byname]
template <typename charT, bool Intl = false>
class moneypunct_byname : public moneypunct<charT, Intl>
{
public:
	using pattern = money_base::pattern;
	using string_type = hamon::basic_string<charT>;

	explicit moneypunct_byname(char const*, hamon::size_t refs = 0);
	explicit moneypunct_byname(hamon::string const&, hamon::size_t refs = 0);

protected:
	~moneypunct_byname();
};

}	// namespace hamon

#endif // HAMON_LOCALE_MONEYPUNCT_BYNAME_HPP
