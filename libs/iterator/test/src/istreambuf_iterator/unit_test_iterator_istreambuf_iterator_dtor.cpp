/**
 *	@file	unit_test_iterator_istreambuf_iterator_dtor.cpp
 *
 *	@brief	デストラクタのテスト
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/type_traits/is_destructible.hpp>
#include <hamon/type_traits/is_nothrow_destructible.hpp>
#include <hamon/type_traits/is_trivially_destructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace dtor_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT>
HAMON_CXX14_CONSTEXPR bool test()
{
	using Iterator = hamon::istreambuf_iterator<charT>;

	static_assert( hamon::is_destructible_v<Iterator>, "");
	static_assert( hamon::is_nothrow_destructible_v<Iterator>, "");
	static_assert( hamon::is_trivially_destructible_v<Iterator>, "");

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, DtorTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<char>()));
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<wchar_t>()));
}

}	// namespace dtor_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
