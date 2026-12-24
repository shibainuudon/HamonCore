/**
 *	@file	locale_test.hpp
 *
 *	@brief
 */

#ifndef HAMON_LOCALE_TEST_HPP
#define HAMON_LOCALE_TEST_HPP

#include <hamon/locale/locale.hpp>
#include <hamon/locale/collate.hpp>
#include <hamon/locale/has_facet.hpp>
#include <hamon/config.hpp>

namespace hamon_locale_test
{

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT>
inline HAMON_CXX20_CONSTEXPR
bool has_facet_test_impl(hamon::locale const& loc)
{
	VERIFY(hamon::has_facet<hamon::collate<charT>>(loc));

	VERIFY(hamon::has_facet<hamon::ctype<charT>>(loc));

	VERIFY((hamon::has_facet<hamon::codecvt<charT, char, std::mbstate_t>>(loc)));

	VERIFY(hamon::has_facet<hamon::moneypunct<charT>>(loc));
	VERIFY(hamon::has_facet<hamon::money_get<charT>>(loc));
	VERIFY(hamon::has_facet<hamon::money_put<charT>>(loc));

	//VERIFY(hamon::has_facet<hamon::numpunct<charT>>(loc));
	//VERIFY(hamon::has_facet<hamon::num_get<charT>>(loc));
	//VERIFY(hamon::has_facet<hamon::num_put<charT>>(loc));

	//VERIFY(hamon::has_facet<hamon::time_get<charT>>(loc));
	//VERIFY(hamon::has_facet<hamon::time_put<charT>>(loc));

	//VERIFY(hamon::has_facet<hamon::messages<charT>>(loc));
	return true;
}

inline HAMON_CXX20_CONSTEXPR
bool has_facet_test(hamon::locale const& loc)
{
	VERIFY(has_facet_test_impl<char>(loc));
	VERIFY(has_facet_test_impl<wchar_t>(loc));

#if defined(HAMON_HAS_CXX11_CHAR16_T)
	VERIFY((hamon::has_facet<hamon::codecvt<char16_t, char, std::mbstate_t>>(loc)));
#endif
#if defined(HAMON_HAS_CXX11_CHAR16_T) && defined(HAMON_HAS_CXX20_CHAR8_T)
	VERIFY((hamon::has_facet<hamon::codecvt<char16_t, char8_t, std::mbstate_t>>(loc)));
#endif
#if defined(HAMON_HAS_CXX11_CHAR32_T)
	VERIFY((hamon::has_facet<hamon::codecvt<char32_t, char, std::mbstate_t>>(loc)));
#endif
#if defined(HAMON_HAS_CXX11_CHAR32_T) && defined(HAMON_HAS_CXX20_CHAR8_T)
	VERIFY((hamon::has_facet<hamon::codecvt<char32_t, char8_t, std::mbstate_t>>(loc)));
#endif

	return true;
}

#undef VERIFY

}	// namespace hamon_locale_test

#endif // HAMON_LOCALE_TEST_HPP
