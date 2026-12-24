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
#include <hamon/config.hpp>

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

	explicit HAMON_CXX20_CONSTEXPR
	numpunct_byname(char const* name, hamon::size_t refs = 0)
		: numpunct<charT>(refs)
	{
		(void)name;
	}

	explicit HAMON_CXX20_CONSTEXPR
	numpunct_byname(hamon::string const& name, hamon::size_t refs = 0)
		: numpunct_byname(name.c_str(), refs)
	{}

protected:
	HAMON_CXX20_CONSTEXPR
	~numpunct_byname() override
	{}
};

}	// namespace hamon

#endif // HAMON_LOCALE_NUMPUNCT_BYNAME_HPP
