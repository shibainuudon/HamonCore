/**
 *	@file	codecvt_byname.hpp
 *
 *	@brief	codecvt_byname の定義
 */

#ifndef HAMON_LOCALE_CODECVT_BYNAME_HPP
#define HAMON_LOCALE_CODECVT_BYNAME_HPP

#include <hamon/locale/codecvt.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.2.6 Class template codecvt_byname[locale.codecvt.byname]
template <typename internT, typename externT, typename stateT>
class codecvt_byname : public codecvt<internT, externT, stateT>
{
public:
	explicit HAMON_CXX20_CONSTEXPR
	codecvt_byname(char const* name, hamon::size_t refs = 0)
		: codecvt<internT, externT, stateT>(refs)
	{
		(void)name;
	}

	explicit HAMON_CXX20_CONSTEXPR
	codecvt_byname(hamon::string const& name, hamon::size_t refs = 0)
		: codecvt_byname(name.c_str(), refs)
	{}

protected:
	HAMON_CXX20_CONSTEXPR
	~codecvt_byname() override
	{}
};

}	// namespace hamon

#endif // HAMON_LOCALE_CODECVT_BYNAME_HPP
