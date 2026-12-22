/**
 *	@file	ctype_byname.hpp
 *
 *	@brief	ctype_byname の定義
 */

#ifndef HAMON_LOCALE_CTYPE_BYNAME_HPP
#define HAMON_LOCALE_CTYPE_BYNAME_HPP

#include <hamon/locale/ctype.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.2.3 Class template ctype_byname[locale.ctype.byname]
template <typename charT>
class ctype_byname;

template <>
class ctype_byname<char> : public ctype<char>
{
public:
	using mask = typename ctype<char>::mask;

	explicit HAMON_CXX20_CONSTEXPR
	ctype_byname(char const* name, hamon::size_t refs = 0)
		: ctype<char>(nullptr, false, refs)
	{
		(void)name;
	}

	explicit HAMON_CXX20_CONSTEXPR
	ctype_byname(hamon::string const& name, hamon::size_t refs = 0)
		: ctype_byname(name.c_str(), refs)
	{}

protected:
	HAMON_CXX20_CONSTEXPR
	~ctype_byname() override
	{}
};

template <>
class ctype_byname<wchar_t> : public ctype<wchar_t>
{
public:
	using mask = typename ctype<wchar_t>::mask;

	explicit HAMON_CXX20_CONSTEXPR
	ctype_byname(char const* name, hamon::size_t refs = 0)
		: ctype<wchar_t>(refs)
	{
		(void)name;
	}

	explicit HAMON_CXX20_CONSTEXPR
	ctype_byname(hamon::string const& name, hamon::size_t refs = 0)
		: ctype_byname(name.c_str(), refs)
	{}

protected:
	HAMON_CXX20_CONSTEXPR
	~ctype_byname() override
	{}
};

}	// namespace hamon

#endif // HAMON_LOCALE_CTYPE_BYNAME_HPP
