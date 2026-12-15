/**
 *	@file	unit_test_iterator_istreambuf_iterator_ctor_default.cpp
 *
 *	@brief	デフォルトコンストラクタのテスト
 *
 *	constexpr istreambuf_iterator() noexcept;
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/type_traits/is_default_constructible.hpp>
#include <hamon/type_traits/is_nothrow_default_constructible.hpp>
#include <hamon/type_traits/is_trivially_default_constructible.hpp>
#include <hamon/type_traits/is_implicitly_default_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace ctor_default_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT>
HAMON_CXX14_CONSTEXPR bool test()
{
	using Iterator = hamon::istreambuf_iterator<charT>;

	static_assert( hamon::is_default_constructible_v<Iterator>, "");
	static_assert( hamon::is_nothrow_default_constructible_v<Iterator>, "");
	static_assert(!hamon::is_trivially_default_constructible_v<Iterator>, "");
	static_assert( hamon::is_implicitly_default_constructible_v<Iterator>, "");

	Iterator it;
	VERIFY(it == Iterator());

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, CtorDefaultTest)
{
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE((test<char>()));
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE((test<wchar_t>()));
}

}	// namespace ctor_default_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
