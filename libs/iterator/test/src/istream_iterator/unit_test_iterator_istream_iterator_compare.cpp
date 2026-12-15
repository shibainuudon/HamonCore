/**
 *	@file	unit_test_iterator_istream_iterator_compare.cpp
 *
 *	@brief	比較演算子のテスト
 *
 *	template<class T, class charT, class traits, class Distance>
 *	bool operator==(const istream_iterator<T,charT,traits,Distance>& x,
 *					const istream_iterator<T,charT,traits,Distance>& y);
 *
 *	friend bool operator==(const istream_iterator& i, default_sentinel_t);
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace compare_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

HAMON_CXX14_CONSTEXPR bool test1()
{
	using Iterator = hamon::istream_iterator<int>;

	Iterator it1;
	Iterator it2;

	static_assert(hamon::is_same_v<bool, decltype(it1 == it2)>, "");
	static_assert(hamon::is_same_v<bool, decltype(it1 != it2)>, "");
	static_assert(noexcept(it1 == it2), "");
	static_assert(noexcept(it1 != it2), "");

	VERIFY( (it1 == it2));
	VERIFY(!(it1 != it2));

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::istream_iterator<int>;
	using Stream = hamon::istringstream;

	Stream ss1("1 23");
	Stream ss2("1 23");
	Iterator it1(ss1);
	Iterator it2(ss1);
	Iterator it3(ss2);
	Iterator it4;
	Iterator it5;

	VERIFY( (it1 == it1));
	VERIFY( (it1 == it2));
	VERIFY(!(it1 == it3));
	VERIFY(!(it1 == it4));
	VERIFY(!(it1 == it5));

	VERIFY( (it2 == it2));
	VERIFY(!(it2 == it3));
	VERIFY(!(it2 == it4));
	VERIFY(!(it2 == it5));

	VERIFY( (it3 == it3));
	VERIFY(!(it3 == it4));
	VERIFY(!(it3 == it5));

	VERIFY( (it4 == it4));
	VERIFY( (it4 == it5));

	VERIFY( (it5 == it5));

	VERIFY(!(it1 != it1));
	VERIFY(!(it1 != it2));
	VERIFY( (it1 != it3));
	VERIFY( (it1 != it4));
	VERIFY( (it1 != it5));

	VERIFY(!(it2 != it2));
	VERIFY( (it2 != it3));
	VERIFY( (it2 != it4));
	VERIFY( (it2 != it5));

	VERIFY(!(it3 != it3));
	VERIFY( (it3 != it4));
	VERIFY( (it3 != it5));

	VERIFY(!(it4 != it4));
	VERIFY(!(it4 != it5));

	VERIFY(!(it5 != it5));

	return true;
}

HAMON_CXX14_CONSTEXPR bool test3()
{
	using Iterator = hamon::istream_iterator<int>;

	Iterator it1;
	Iterator it2(hamon::default_sentinel);

	static_assert(hamon::is_same_v<bool, decltype(it1 == hamon::default_sentinel)>, "");
	static_assert(hamon::is_same_v<bool, decltype(it1 != hamon::default_sentinel)>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::default_sentinel == it1)>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::default_sentinel != it1)>, "");
	static_assert(noexcept(it1 == hamon::default_sentinel), "");
	static_assert(noexcept(it1 != hamon::default_sentinel), "");
	static_assert(noexcept(hamon::default_sentinel == it1), "");
	static_assert(noexcept(hamon::default_sentinel != it1), "");

	VERIFY( (it1 == hamon::default_sentinel));
	VERIFY(!(it1 != hamon::default_sentinel));
	VERIFY( (hamon::default_sentinel == it1));
	VERIFY(!(hamon::default_sentinel != it1));

	VERIFY( (it2 == hamon::default_sentinel));
	VERIFY(!(it2 != hamon::default_sentinel));
	VERIFY( (hamon::default_sentinel == it2));
	VERIFY(!(hamon::default_sentinel != it2));

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test4()
{
	using Iterator = hamon::istream_iterator<int>;
	using Stream = hamon::istringstream;

	Stream ss("1 23");
	Iterator it(ss);

	VERIFY(!(it == hamon::default_sentinel));
	VERIFY( (it != hamon::default_sentinel));
	VERIFY(!(hamon::default_sentinel == it));
	VERIFY( (hamon::default_sentinel != it));

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, CompareTest)
{
	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test1());

	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());

	HAMON_CXX14_CONSTEXPR_EXPECT_TRUE(test3());

	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test4());
}

}	// namespace compare_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
