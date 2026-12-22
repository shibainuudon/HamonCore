/**
 *	@file	unit_test_locale_locale_ctor_copy.cpp
 *
 *	@brief	コピーコンストラクタのテスト
 *
 *	locale(const locale& other) noexcept;
 */

#include <hamon/locale/locale.hpp>
#include <hamon/type_traits/is_copy_constructible.hpp>
#include <hamon/type_traits/is_nothrow_copy_constructible.hpp>
#include <hamon/type_traits/is_trivially_copy_constructible.hpp>
#include <hamon/type_traits/is_implicitly_copy_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"
#include "locale_test.hpp"

namespace hamon_locale_test
{

namespace ctor_copy_test
{

static_assert( hamon::is_copy_constructible_v<hamon::locale>, "");
static_assert( hamon::is_nothrow_copy_constructible_v<hamon::locale>, "");
static_assert(!hamon::is_trivially_copy_constructible_v<hamon::locale>, "");
static_assert( hamon::is_implicitly_copy_constructible_v<hamon::locale>, "");

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

inline HAMON_CXX20_CONSTEXPR bool test()
{
	hamon::locale loc;
	hamon::locale loc2 = loc;
	VERIFY(loc == loc2);
	VERIFY(has_facet_test(loc));
	VERIFY(has_facet_test(loc2));
	return true;
}

#undef VERIFY

GTEST_TEST(LocaleTest, CtorCopyTest)
{
	HAMON_CXX20_CONSTEXPR_EXPECT_TRUE(test());
}

}	// namespace ctor_copy_test

}	// namespace hamon_locale_test
