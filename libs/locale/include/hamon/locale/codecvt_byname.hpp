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

namespace hamon
{

// 28.3.4.2.6 Class template codecvt_byname[locale.codecvt.byname]
template <typename internT, typename externT, typename stateT>
class codecvt_byname : public codecvt<internT, externT, stateT>
{
public:
	explicit codecvt_byname(char const*, hamon::size_t refs = 0);
	explicit codecvt_byname(hamon::string const&, hamon::size_t refs = 0);

protected:
	~codecvt_byname();
};

}	// namespace hamon

#endif // HAMON_LOCALE_CODECVT_BYNAME_HPP
