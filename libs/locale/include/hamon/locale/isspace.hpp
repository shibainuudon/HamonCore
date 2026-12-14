/**
 *	@file	isspace.hpp
 *
 *	@brief	isspace の定義
 */

#ifndef HAMON_LOCALE_ISSPACE_HPP
#define HAMON_LOCALE_ISSPACE_HPP

#include <hamon/locale/ctype.hpp>
#include <hamon/locale/ctype_base.hpp>
#include <hamon/locale/use_facet.hpp>

namespace hamon
{

// 28.3.3.3.1 Character classification[classification]
template <typename charT>
bool isspace(charT c, locale const& loc)
{
	// [classification]/1
	return hamon::use_facet<hamon::ctype<charT>>(loc).is(hamon::ctype_base::space, c);
}

}	// namespace hamon

#endif // HAMON_LOCALE_ISSPACE_HPP
