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
#include "locale_test.hpp"

namespace hamon_locale_test
{

namespace ctor_default_test
{

static_assert( hamon::is_default_constructible_v<hamon::locale>, "");
static_assert( hamon::is_nothrow_default_constructible_v<hamon::locale>, "");
static_assert(!hamon::is_trivially_default_constructible_v<hamon::locale>, "");
static_assert( hamon::is_implicitly_default_constructible_v<hamon::locale>, "");

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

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
