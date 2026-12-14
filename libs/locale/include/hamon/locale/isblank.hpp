/**
 *	@file	isblank.hpp
 *
 *	@brief	isblank の定義
 */

#ifndef HAMON_LOCALE_ISBLANK_HPP
#define HAMON_LOCALE_ISBLANK_HPP

#include <hamon/locale/ctype.hpp>
#include <hamon/locale/ctype_base.hpp>
#include <hamon/locale/use_facet.hpp>

namespace hamon
{

// 28.3.3.3.1 Character classification[classification]
template <typename charT>
bool isblank(charT c, locale const& loc)
{
	// [classification]/1
	return hamon::use_facet<hamon::ctype<charT>>(loc).is(hamon::ctype_base::blank, c);
}

}	// namespace hamon

#endif // HAMON_LOCALE_ISBLANK_HPP
