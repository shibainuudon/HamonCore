/**
 *	@file	unit_test_iterator_istream_iterator_ctor_default.cpp
 *
 *	@brief	デフォルトコンストラクタのテスト
 *
 *	constexpr istream_iterator();
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/type_traits/is_default_constructible.hpp>
#include <hamon/type_traits/is_nothrow_default_constructible.hpp>
#include <hamon/type_traits/is_trivially_default_constructible.hpp>
#include <hamon/type_traits/is_implicitly_default_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace ctor_default_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename T, typename charT>
HAMON_CXX14_CONSTEXPR bool test()
{
	using Iterator = hamon::istream_iterator<T, charT>;

	static_assert( hamon::is_default_constructible_v<Iterator>, "");
	static_assert( hamon::is_nothrow_default_constructible_v<Iterator>, "");
	static_assert(!hamon::is_trivially_default_constructible_v<Iterator>, "");
	static_assert( hamon::is_implicitly_default_constructible_v<Iterator>, "");

	Iterator it;
	VERIFY(it == Iterator());

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, CtorDefaultTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<int, char>()));
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<float, char>()));
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<short, wchar_t>()));
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<double, wchar_t>()));
}

}	// namespace ctor_default_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
