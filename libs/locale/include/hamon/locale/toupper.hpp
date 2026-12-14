/**
 *	@file	toupper.hpp
 *
 *	@brief	toupper の定義
 */

#ifndef HAMON_LOCALE_TOUPPER_HPP
#define HAMON_LOCALE_TOUPPER_HPP

#include <hamon/locale/ctype.hpp>
#include <hamon/locale/use_facet.hpp>

namespace hamon
{

// 28.3.3.3.2 Character conversions[conversions.character]
template <typename charT>
charT toupper(charT c, locale const& loc)
{
	// [conversions.character]/1
	return hamon::use_facet<hamon::ctype<charT>>(loc).toupper(c);
}

}	// namespace hamon

#endif // HAMON_LOCALE_TOUPPER_HPP
