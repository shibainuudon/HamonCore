/**
 *	@file	numpunct_byname.hpp
 *
 *	@brief	numpunct_byname の定義
 */

#ifndef HAMON_LOCALE_NUMPUNCT_BYNAME_HPP
#define HAMON_LOCALE_NUMPUNCT_BYNAME_HPP

#include <hamon/locale/numpunct.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.4.4.2 Class template numpunct_byname[locale.numpunct.byname]
template <typename charT>
class numpunct_byname : public numpunct<charT>
{
	// this class is specialized for char and wchar_t.
public:
	using char_type = charT;
	using string_type = hamon::basic_string<charT>;

	explicit numpunct_byname(char const*, hamon::size_t refs = 0);
	explicit numpunct_byname(hamon::string const&, hamon::size_t refs = 0);

protected:
	~numpunct_byname();
};

}	// namespace hamon

#endif // HAMON_LOCALE_NUMPUNCT_BYNAME_HPP
