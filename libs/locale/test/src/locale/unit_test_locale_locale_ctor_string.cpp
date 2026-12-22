/**
 *	@file	unit_test_locale_locale_ctor_string.cpp
 *
 *	@brief	string を引数に取るコンストラクタのテスト
 *
 *	explicit locale(const string& std_name);
 */

#include <hamon/locale/locale.hpp>
#include <hamon/stdexcept/runtime_error.hpp>
#include <hamon/string.hpp>
#include <hamon/type_traits/is_constructible.hpp>
#include <hamon/type_traits/is_nothrow_constructible.hpp>
#include <hamon/type_traits/is_trivially_constructible.hpp>
#include <hamon/type_traits/is_implicitly_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"
#include "locale_test.hpp"

namespace hamon_locale_test
{

namespace ctor_string_test
{

static_assert( hamon::is_constructible_v<hamon::locale, const hamon::string&>, "");
static_assert(!hamon::is_nothrow_constructible_v<hamon::locale, const hamon::string&>, "");
static_assert(!hamon::is_trivially_constructible_v<hamon::locale, const hamon::string&>, "");
static_assert(!hamon::is_implicitly_constructible_v<hamon::locale, const hamon::string&>, "");

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

inline HAMON_CXX20_CONSTEXPR bool test()
{
	hamon::string const name("C");
	hamon::locale loc(name);
	VERIFY(loc.name() == "C");
	VERIFY(has_facet_test(loc));
	return true;
}

#undef VERIFY

GTEST_TEST(LocaleTest, CtorStringTest)
{
	HAMON_CXX20_CONSTEXPR_EXPECT_TRUE(test());

#if !defined(HAMON_NO_EXCEPTIONS)
	EXPECT_THROW((void)hamon::locale(hamon::string("")),        hamon::runtime_error);
	EXPECT_THROW((void)hamon::locale(hamon::string("unknown")), hamon::runtime_error);
#endif
}

}	// namespace ctor_string_test

}	// namespace hamon_locale_test
