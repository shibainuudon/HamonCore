/**
 *	@file	unit_test_iterator_istream_iterator_ctor_default_sentinel.cpp
 *
 *	@brief	default_sentinel_tを引数に取るコンストラクタのテスト
 *
 *	constexpr istream_iterator(default_sentinel_t);
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/iterator/default_sentinel_t.hpp>
#include <hamon/type_traits/is_constructible.hpp>
#include <hamon/type_traits/is_nothrow_constructible.hpp>
#include <hamon/type_traits/is_trivially_constructible.hpp>
#include <hamon/type_traits/is_implicitly_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace ctor_default_sentinel_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename T, typename charT>
HAMON_CXX14_CONSTEXPR bool test()
{
	using Iterator = hamon::istream_iterator<T, charT>;

	static_assert( hamon::is_constructible_v<Iterator, hamon::default_sentinel_t>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, hamon::default_sentinel_t>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, hamon::default_sentinel_t>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, hamon::default_sentinel_t>, "");

	Iterator it(hamon::default_sentinel);
	VERIFY(it == Iterator());

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, CtorDefaultSentinelTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<int, char>()));
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<float, char>()));
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<short, wchar_t>()));
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<double, wchar_t>()));
}

}	// namespace ctor_default_sentinel_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
