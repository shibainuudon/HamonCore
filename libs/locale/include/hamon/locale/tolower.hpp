/**
 *	@file	tolower.hpp
 *
 *	@brief	tolower の定義
 */

#ifndef HAMON_LOCALE_TOLOWER_HPP
#define HAMON_LOCALE_TOLOWER_HPP

#include <hamon/locale/ctype.hpp>
#include <hamon/locale/use_facet.hpp>

namespace hamon
{

// 28.3.3.3.2 Character conversions[conversions.character]
template <typename charT>
charT tolower(charT c, locale const& loc)
{
	// [conversions.character]/2
	return hamon::use_facet<hamon::ctype<charT>>(loc).tolower(c);
}

}	// namespace hamon

#endif // HAMON_LOCALE_TOLOWER_HPP
