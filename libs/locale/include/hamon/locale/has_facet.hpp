/**
 *	@file	has_facet.hpp
 *
 *	@brief	has_facet の定義
 */

#ifndef HAMON_LOCALE_HAS_FACET_HPP
#define HAMON_LOCALE_HAS_FACET_HPP

#include <hamon/locale/locale.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.3.2 locale globals[locale.global.templates]
template <typename Facet>
HAMON_CXX20_CONSTEXPR
bool has_facet(locale const& loc) noexcept
{
	return loc.has_facet(Facet::id());
}

}	// namespace hamon

#endif // HAMON_LOCALE_HAS_FACET_HPP
