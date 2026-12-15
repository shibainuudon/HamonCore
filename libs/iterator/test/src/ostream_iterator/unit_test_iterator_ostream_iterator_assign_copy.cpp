/**
 *	@file	unit_test_iterator_ostream_iterator_assign_copy.cpp
 *
 *	@brief	コピー代入演算子のテスト
 *
 *	ostream_iterator& operator=(const ostream_iterator&) = default;
 */

#include <hamon/iterator/ostream_iterator.hpp>
#include <hamon/type_traits/is_copy_assignable.hpp>
#include <hamon/type_traits/is_nothrow_copy_assignable.hpp>
#include <hamon/type_traits/is_trivially_copy_assignable.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostream_iterator_test {
namespace assign_copy_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

struct ThrowOnCopy
{
	constexpr ThrowOnCopy() {}
	constexpr ThrowOnCopy(ThrowOnCopy const&) noexcept(false) {}
	constexpr ThrowOnCopy& operator=(ThrowOnCopy const&) noexcept(false) {return *this;}
};

HAMON_CXX14_CONSTEXPR bool test1()
{
	using Iterator = hamon::ostream_iterator<int>;
	static_assert( hamon::is_copy_assignable_v<Iterator>, "");
	static_assert( hamon::is_nothrow_copy_assignable_v<Iterator>, "");
	static_assert( hamon::is_trivially_copy_assignable_v<Iterator>, "");

	return true;
}

HAMON_CXX14_CONSTEXPR bool test2()
{
	using Iterator = hamon::ostream_iterator<ThrowOnCopy>;
	static_assert( hamon::is_copy_assignable_v<Iterator>, "");
	static_assert( hamon::is_nothrow_copy_assignable_v<Iterator>, "");
	static_assert( hamon::is_trivially_copy_assignable_v<Iterator>, "");

	return true;
}

#undef VERIFY

GTEST_TEST(OStreamIteratorTest, AssignCopyTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test1());
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test2());
}

}	// namespace assign_copy_test
}	// namespace ostream_iterator_test
}	// namespace hamon_iterator_test
