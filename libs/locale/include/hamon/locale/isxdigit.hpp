/**
 *	@file	isxdigit.hpp
 *
 *	@brief	isxdigit の定義
 */

#ifndef HAMON_LOCALE_ISXDIGIT_HPP
#define HAMON_LOCALE_ISXDIGIT_HPP

#include <hamon/locale/ctype.hpp>
#include <hamon/locale/ctype_base.hpp>
#include <hamon/locale/use_facet.hpp>

namespace hamon
{

// 28.3.3.3.1 Character classification[classification]
template <typename charT>
bool isxdigit(charT c, locale const& loc)
{
	// [classification]/1
	return hamon::use_facet<hamon::ctype<charT>>(loc).is(hamon::ctype_base::xdigit, c);
}

}	// namespace hamon

#endif // HAMON_LOCALE_ISXDIGIT_HPP
