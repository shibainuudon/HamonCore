/**
 *	@file	facet_deleter.hpp
 *
 *	@brief	facet_deleter の定義
 */

#ifndef HAMON_LOCALE_DETAIL_FACET_DELETER_HPP
#define HAMON_LOCALE_DETAIL_FACET_DELETER_HPP

#include <hamon/config.hpp>

namespace hamon {
namespace detail {

struct facet_deleter
{
	template <typename Facet>
	HAMON_CXX14_CONSTEXPR
	void operator()(Facet* ptr) const
	{
		delete ptr;
	}
};

}	// namespace detail
}	// namespace hamon

#endif // HAMON_LOCALE_DETAIL_FACET_DELETER_HPP
