/**
 *	@file	use_facet.hpp
 *
 *	@brief	use_facet の定義
 */

#ifndef HAMON_LOCALE_USE_FACET_HPP
#define HAMON_LOCALE_USE_FACET_HPP

#include <hamon/locale/locale.hpp>

namespace hamon
{

// 28.3.3.2 locale globals[locale.global.templates]
template <typename Facet>
Facet const& use_facet(locale const& loc);

}	// namespace hamon

#endif // HAMON_LOCALE_USE_FACET_HPP
