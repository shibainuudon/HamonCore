/**
 *	@file	unit_test_locale_locale_ctor_default.cpp
 *
 *	@brief	デフォルトコンストラクタのテスト
 *
 *	locale() noexcept;
 */

#include <hamon/locale/locale.hpp>
#include <hamon/locale/has_facet.hpp>
#include <hamon/type_traits/is_default_constructible.hpp>
#include <hamon/type_traits/is_nothrow_default_constructible.hpp>
#include <hamon/type_traits/is_trivially_default_constructible.hpp>
#include <hamon/type_traits/is_implicitly_default_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_locale_test
{

namespace ctor_default_test
{

static_assert( hamon::is_default_constructible_v<hamon::locale>, "");
static_assert( hamon::is_nothrow_default_constructible_v<hamon::locale>, "");
static_assert(!hamon::is_trivially_default_constructible_v<hamon::locale>, "");
static_assert( hamon::is_implicitly_default_constructible_v<hamon::locale>, "");

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT>
inline HAMON_CXX20_CONSTEXPR
bool has_facet_test_impl(hamon::locale const& loc)
{
	VERIFY(hamon::has_facet<hamon::collate<charT> >(loc));

	//VERIFY(hamon::has_facet<hamon::ctype<charT> >(loc));

	//VERIFY((hamon::has_facet<hamon::codecvt<charT, char, hamon::mbstate_t> >(loc)));

	//VERIFY(hamon::has_facet<hamon::moneypunct<charT> >(loc));
	//VERIFY(hamon::has_facet<hamon::money_get<charT> >(loc));
	//VERIFY(hamon::has_facet<hamon::money_put<charT> >(loc));

	//VERIFY(hamon::has_facet<hamon::numpunct<charT> >(loc));
	//VERIFY(hamon::has_facet<hamon::num_get<charT> >(loc));
	//VERIFY(hamon::has_facet<hamon::num_put<charT> >(loc));

	//VERIFY(hamon::has_facet<hamon::time_get<charT> >(loc));
	//VERIFY(hamon::has_facet<hamon::time_put<charT> >(loc));

	//VERIFY(hamon::has_facet<hamon::messages<charT> >(loc));
	return true;
}

inline HAMON_CXX20_CONSTEXPR
bool has_facet_test(hamon::locale const& loc)
{
	VERIFY(has_facet_test_impl<char>(loc));
	VERIFY(has_facet_test_impl<wchar_t>(loc));

	//VERIFY((hamon::has_facet<hamon::codecvt<char16_t, char, hamon::mbstate_t>>(loc)));
	//VERIFY((hamon::has_facet<hamon::codecvt<char32_t, char, hamon::mbstate_t>>(loc)));
	//VERIFY((hamon::has_facet<hamon::codecvt<char16_t, char8_t, hamon::mbstate_t>>(loc)));
	//VERIFY((hamon::has_facet<hamon::codecvt<char32_t, char8_t, hamon::mbstate_t>>(loc)));

	return true;
}

inline HAMON_CXX20_CONSTEXPR bool test()
{
	hamon::locale loc;
	VERIFY(loc.name() == "C");
	VERIFY(has_facet_test(loc));
	return true;
}

#undef VERIFY

GTEST_TEST(LocaleTest, CtorDefaultTest)
{
	HAMON_CXX20_CONSTEXPR_EXPECT_TRUE(test());
}

}	// namespace ctor_default_test

}	// namespace hamon_locale_test
