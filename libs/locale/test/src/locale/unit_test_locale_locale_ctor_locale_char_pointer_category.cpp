/**
 *	@file	unit_test_locale_locale_ctor_locale_char_pointer_category.cpp
 *
 *	@brief	locale, char const*, category を引数に取るコンストラクタのテスト
 *
 *	locale(const locale& other, char const* std_name, category);
 */

#include <hamon/locale/locale.hpp>
#include <hamon/stdexcept/runtime_error.hpp>
#include <hamon/type_traits/is_constructible.hpp>
#include <hamon/type_traits/is_nothrow_constructible.hpp>
#include <hamon/type_traits/is_trivially_constructible.hpp>
#include <hamon/type_traits/is_implicitly_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"
#include "locale_test.hpp"

namespace hamon_locale_test
{

namespace ctor_locale_char_pointer_category_test
{

static_assert( hamon::is_constructible_v<hamon::locale, const hamon::locale&, char const*, hamon::locale::category>, "");
static_assert(!hamon::is_nothrow_constructible_v<hamon::locale, const hamon::locale&, char const*, hamon::locale::category>, "");
static_assert(!hamon::is_trivially_constructible_v<hamon::locale, const hamon::locale&, char const*, hamon::locale::category>, "");
static_assert( hamon::is_implicitly_constructible_v<hamon::locale, const hamon::locale&, char const*, hamon::locale::category>, "");

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

inline HAMON_CXX20_CONSTEXPR bool test()
{
	hamon::locale loc;
	hamon::locale loc2(loc, "C", hamon::locale::collate);
	VERIFY(loc2.name() == "C");
	VERIFY(has_facet_test(loc));
	VERIFY(has_facet_test(loc2));
	return true;
}

#undef VERIFY

GTEST_TEST(LocaleTest, CtorLocaleCharPointerCategoryTest)
{
	HAMON_CXX20_CONSTEXPR_EXPECT_TRUE(test());

#if !defined(HAMON_NO_EXCEPTIONS)
	{
		hamon::locale loc;
		EXPECT_THROW((void)hamon::locale(loc, nullptr,   hamon::locale::ctype),    hamon::runtime_error);
		EXPECT_THROW((void)hamon::locale(loc, "",        hamon::locale::monetary), hamon::runtime_error);
		EXPECT_THROW((void)hamon::locale(loc, "unknown", hamon::locale::numeric),  hamon::runtime_error);
	}
#endif
}

}	// namespace ctor_locale_char_pointer_category_test

}	// namespace hamon_locale_test
