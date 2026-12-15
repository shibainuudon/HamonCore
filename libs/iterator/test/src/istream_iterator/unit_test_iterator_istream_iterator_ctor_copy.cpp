/**
 *	@file	unit_test_iterator_istream_iterator_ctor_copy.cpp
 *
 *	@brief	コピーコンストラクタのテスト
 *
 *	constexpr istream_iterator(const istream_iterator& x) noexcept(see below);
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/type_traits/is_copy_constructible.hpp>
#include <hamon/type_traits/is_nothrow_copy_constructible.hpp>
#include <hamon/type_traits/is_trivially_copy_constructible.hpp>
#include <hamon/type_traits/is_implicitly_copy_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace ctor_copy_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

struct ThrowOnCopy
{
	constexpr ThrowOnCopy() {}
	constexpr ThrowOnCopy(ThrowOnCopy const&) noexcept(false) {}
};

HAMON_CXX14_CONSTEXPR bool test1()
{
	using Iterator = hamon::istream_iterator<int>;
	static_assert( hamon::is_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_nothrow_copy_constructible_v<Iterator>, "");
	static_assert(!hamon::is_trivially_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_implicitly_copy_constructible_v<Iterator>, "");

	Iterator it1;
	Iterator it2(it1);
	VERIFY(it2 == Iterator());

	return true;
}

HAMON_CXX14_CONSTEXPR bool test2()
{
	using Iterator = hamon::istream_iterator<ThrowOnCopy>;
	static_assert( hamon::is_copy_constructible_v<Iterator>, "");
	static_assert(!hamon::is_nothrow_copy_constructible_v<Iterator>, "");
	static_assert(!hamon::is_trivially_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_implicitly_copy_constructible_v<Iterator>, "");

	Iterator it1;
	Iterator it2(it1);
	VERIFY(it2 == Iterator());

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test3()
{
	using Iterator = hamon::istream_iterator<int>;
	using Stream = hamon::istringstream;

	Stream ss(" 1 23");
	Iterator it1(ss);
	Iterator it2(it1);
	VERIFY(it2 != Iterator());
	int i = *it2;
	VERIFY(i == 1);

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, CtorCopyTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test1());
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test2());

	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test3());
}

}	// namespace ctor_copy_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
