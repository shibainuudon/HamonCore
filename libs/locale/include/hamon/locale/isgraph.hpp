/**
 *	@file	isgraph.hpp
 *
 *	@brief	isgraph の定義
 */

#ifndef HAMON_LOCALE_ISGRAPH_HPP
#define HAMON_LOCALE_ISGRAPH_HPP

#include <hamon/locale/ctype.hpp>
#include <hamon/locale/ctype_base.hpp>
#include <hamon/locale/use_facet.hpp>

namespace hamon
{

// 28.3.3.3.1 Character classification[classification]
template <typename charT>
bool isgraph(charT c, locale const& loc)
{
	// [classification]/1
	return hamon::use_facet<hamon::ctype<charT>>(loc).is(hamon::ctype_base::graph, c);
}

}	// namespace hamon

#endif // HAMON_LOCALE_ISGRAPH_HPP
