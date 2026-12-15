/**
 *	@file	unit_test_iterator_istream_iterator_assign_copy.cpp
 *
 *	@brief	コピー代入演算子のテスト
 *
 *	istream_iterator& operator=(const istream_iterator&) = default;
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/type_traits/is_copy_assignable.hpp>
#include <hamon/type_traits/is_nothrow_copy_assignable.hpp>
#include <hamon/type_traits/is_trivially_copy_assignable.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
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
	using Iterator = hamon::istream_iterator<int>;
	static_assert( hamon::is_copy_assignable_v<Iterator>, "");
	static_assert( hamon::is_nothrow_copy_assignable_v<Iterator>, "");
	static_assert( hamon::is_trivially_copy_assignable_v<Iterator>, "");

	return true;
}

HAMON_CXX14_CONSTEXPR bool test2()
{
	using Iterator = hamon::istream_iterator<ThrowOnCopy>;
	static_assert( hamon::is_copy_assignable_v<Iterator>, "");
	static_assert(!hamon::is_nothrow_copy_assignable_v<Iterator>, "");
	static_assert(!hamon::is_trivially_copy_assignable_v<Iterator>, "");

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test3()
{
	using Iterator = hamon::istream_iterator<int>;
	using Stream = hamon::istringstream;

	Stream ss(" 1 23 45");
	Iterator it1(ss);
	Iterator it2;
	VERIFY(it2 == Iterator());
	it2 = it1;
	VERIFY(it2 != Iterator());
	VERIFY(*it2 == 1);
	++it1;
	VERIFY(*it1 == 23);
	VERIFY(*it2 == 1);
	++it2;
	VERIFY(*it1 == 23);
	VERIFY(*it2 == 45);

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, AssignCopyTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test1());
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test2());
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test3());
}

}	// namespace assign_copy_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
