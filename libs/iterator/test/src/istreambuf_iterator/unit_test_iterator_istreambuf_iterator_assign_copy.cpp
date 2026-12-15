/**
 *	@file	unit_test_iterator_istreambuf_iterator_assign_copy.cpp
 *
 *	@brief	コピー代入演算子のテスト
 *
 *	istreambuf_iterator& operator=(const istreambuf_iterator&) noexcept = default;
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/type_traits/is_copy_assignable.hpp>
#include <hamon/type_traits/is_nothrow_copy_assignable.hpp>
#include <hamon/type_traits/is_trivially_copy_assignable.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace assign_copy_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT>
HAMON_CXX14_CONSTEXPR bool test()
{
	using Iterator = hamon::istreambuf_iterator<charT>;

	static_assert( hamon::is_copy_assignable_v<Iterator>, "");
	static_assert( hamon::is_nothrow_copy_assignable_v<Iterator>, "");
	static_assert( hamon::is_trivially_copy_assignable_v<Iterator>, "");

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, AssignCopyTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<char>()));
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE((test<wchar_t>()));
}

}	// namespace assign_copy_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
