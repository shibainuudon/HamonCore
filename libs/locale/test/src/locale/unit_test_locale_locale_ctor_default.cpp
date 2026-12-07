/**
 *	@file	unit_test_locale_locale_ctor_default.cpp
 *
 *	@brief	デフォルトコンストラクタのテスト
 */

#include <hamon/locale/locale.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_locale_test
{

namespace ctor_default_test
{

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

inline HAMON_CXX20_CONSTEXPR bool test()
{
	hamon::locale loc;
	VERIFY(loc.name() == "C");
	return true;
}

#undef VERIFY

GTEST_TEST(LocaleTest, CtorDefaultTest)
{
	HAMON_CXX20_CONSTEXPR_EXPECT_TRUE(test());
}

}	// namespace ctor_default_test

}	// namespace hamon_locale_test
