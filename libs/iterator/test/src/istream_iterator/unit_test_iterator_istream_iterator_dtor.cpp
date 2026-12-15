/**
 *	@file	unit_test_iterator_istream_iterator_dtor.cpp
 *
 *	@brief	デストラクタのテスト
 *
 *	~istream_iterator() = default;
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/type_traits/is_destructible.hpp>
#include <hamon/type_traits/is_nothrow_destructible.hpp>
#include <hamon/type_traits/is_trivially_destructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace dtor_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

struct NonTrivial
{
	HAMON_CXX14_CONSTEXPR NonTrivial() {}
	HAMON_CXX20_CONSTEXPR ~NonTrivial() {}
};

HAMON_CXX14_CONSTEXPR bool test()
{
	{
		using Iterator = hamon::istream_iterator<int>;
		static_assert( hamon::is_destructible_v<Iterator>, "");
		static_assert( hamon::is_nothrow_destructible_v<Iterator>, "");
		static_assert( hamon::is_trivially_destructible_v<Iterator>, "");
	}
	{
		using Iterator = hamon::istream_iterator<NonTrivial>;
		static_assert( hamon::is_destructible_v<Iterator>, "");
		static_assert( hamon::is_nothrow_destructible_v<Iterator>, "");
		static_assert(!hamon::is_trivially_destructible_v<Iterator>, "");
	}
	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, DtorTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test());
}

}	// namespace dtor_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
