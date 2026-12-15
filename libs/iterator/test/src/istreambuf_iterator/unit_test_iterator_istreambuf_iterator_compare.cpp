/**
 *	@file	unit_test_iterator_istreambuf_iterator_compare.cpp
 *
 *	@brief	比較演算子のテスト
 *
 *	template<class charT, class traits>
 *	bool operator==(
 *		const istreambuf_iterator<charT,traits>& a,
 *		const istreambuf_iterator<charT,traits>& b);
 *
 *	friend bool operator==(const istreambuf_iterator& i, default_sentinel_t s);
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/sstream/wistringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace compare_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::istreambuf_iterator<char>;
	using Stream = hamon::istringstream;

	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>() == hamon::declval<Iterator>())>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>() != hamon::declval<Iterator>())>, "");
	static_assert(!noexcept(hamon::declval<Iterator>() == hamon::declval<Iterator>()), "");
	static_assert(!noexcept(hamon::declval<Iterator>() != hamon::declval<Iterator>()), "");

	Stream inf1("abc");
	Stream inf2("def");
	Iterator i1(inf1);
	Iterator i2(inf2);
	Iterator i3;
	Iterator i4;
	Iterator i5(nullptr);

	VERIFY( (i1 == i1));
	VERIFY( (i1 == i2));
	VERIFY(!(i1 == i3));
	VERIFY(!(i1 == i4));
	VERIFY(!(i1 == i5));

	VERIFY( (i2 == i1));
	VERIFY( (i2 == i2));
	VERIFY(!(i2 == i3));
	VERIFY(!(i2 == i4));
	VERIFY(!(i2 == i5));

	VERIFY(!(i3 == i1));
	VERIFY(!(i3 == i2));
	VERIFY( (i3 == i3));
	VERIFY( (i3 == i4));
	VERIFY( (i3 == i5));

	VERIFY(!(i4 == i1));
	VERIFY(!(i4 == i2));
	VERIFY( (i4 == i3));
	VERIFY( (i4 == i4));
	VERIFY( (i4 == i5));

	VERIFY(!(i5 == i1));
	VERIFY(!(i5 == i2));
	VERIFY( (i5 == i3));
	VERIFY( (i5 == i4));
	VERIFY( (i5 == i5));

	VERIFY(!(i1 != i1));
	VERIFY(!(i1 != i2));
	VERIFY( (i1 != i3));
	VERIFY( (i1 != i4));
	VERIFY( (i1 != i5));

	VERIFY(!(i2 != i1));
	VERIFY(!(i2 != i2));
	VERIFY( (i2 != i3));
	VERIFY( (i2 != i4));
	VERIFY( (i2 != i5));

	VERIFY( (i3 != i1));
	VERIFY( (i3 != i2));
	VERIFY(!(i3 != i3));
	VERIFY(!(i3 != i4));
	VERIFY(!(i3 != i5));

	VERIFY( (i4 != i1));
	VERIFY( (i4 != i2));
	VERIFY(!(i4 != i3));
	VERIFY(!(i4 != i4));
	VERIFY(!(i4 != i5));

	VERIFY( (i5 != i1));
	VERIFY( (i5 != i2));
	VERIFY(!(i5 != i3));
	VERIFY(!(i5 != i4));
	VERIFY(!(i5 != i5));

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::istreambuf_iterator<wchar_t>;
	using Stream = hamon::wistringstream;

	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>() == hamon::declval<Iterator>())>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>() != hamon::declval<Iterator>())>, "");
	static_assert(!noexcept(hamon::declval<Iterator>() == hamon::declval<Iterator>()), "");
	static_assert(!noexcept(hamon::declval<Iterator>() != hamon::declval<Iterator>()), "");

	Stream inf1(L"abc");
	Stream inf2(L"def");
	Iterator i1(inf1);
	Iterator i2(inf2);
	Iterator i3;
	Iterator i4;
	Iterator i5(nullptr);

	VERIFY( (i1 == i1));
	VERIFY( (i1 == i2));
	VERIFY(!(i1 == i3));
	VERIFY(!(i1 == i4));
	VERIFY(!(i1 == i5));

	VERIFY( (i2 == i1));
	VERIFY( (i2 == i2));
	VERIFY(!(i2 == i3));
	VERIFY(!(i2 == i4));
	VERIFY(!(i2 == i5));

	VERIFY(!(i3 == i1));
	VERIFY(!(i3 == i2));
	VERIFY( (i3 == i3));
	VERIFY( (i3 == i4));
	VERIFY( (i3 == i5));

	VERIFY(!(i4 == i1));
	VERIFY(!(i4 == i2));
	VERIFY( (i4 == i3));
	VERIFY( (i4 == i4));
	VERIFY( (i4 == i5));

	VERIFY(!(i5 == i1));
	VERIFY(!(i5 == i2));
	VERIFY( (i5 == i3));
	VERIFY( (i5 == i4));
	VERIFY( (i5 == i5));

	VERIFY(!(i1 != i1));
	VERIFY(!(i1 != i2));
	VERIFY( (i1 != i3));
	VERIFY( (i1 != i4));
	VERIFY( (i1 != i5));

	VERIFY(!(i2 != i1));
	VERIFY(!(i2 != i2));
	VERIFY( (i2 != i3));
	VERIFY( (i2 != i4));
	VERIFY( (i2 != i5));

	VERIFY( (i3 != i1));
	VERIFY( (i3 != i2));
	VERIFY(!(i3 != i3));
	VERIFY(!(i3 != i4));
	VERIFY(!(i3 != i5));

	VERIFY( (i4 != i1));
	VERIFY( (i4 != i2));
	VERIFY(!(i4 != i3));
	VERIFY(!(i4 != i4));
	VERIFY(!(i4 != i5));

	VERIFY( (i5 != i1));
	VERIFY( (i5 != i2));
	VERIFY(!(i5 != i3));
	VERIFY(!(i5 != i4));
	VERIFY(!(i5 != i5));

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test3()
{
	using Iterator = hamon::istreambuf_iterator<char>;
	using Stream = hamon::istringstream;

	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>() == hamon::default_sentinel)>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>() != hamon::default_sentinel)>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::default_sentinel == hamon::declval<Iterator>())>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::default_sentinel != hamon::declval<Iterator>())>, "");
	static_assert(!noexcept(hamon::declval<Iterator>() == hamon::default_sentinel), "");
	static_assert(!noexcept(hamon::declval<Iterator>() != hamon::default_sentinel), "");
	static_assert(!noexcept(hamon::default_sentinel == hamon::declval<Iterator>()), "");
	static_assert(!noexcept(hamon::default_sentinel != hamon::declval<Iterator>()), "");

	Stream stream(" 1 23");
	Iterator i1;
	Iterator i2(hamon::default_sentinel);
	Iterator i3(stream);

	VERIFY( (i1 == hamon::default_sentinel));
	VERIFY(!(i1 != hamon::default_sentinel));
	VERIFY( (hamon::default_sentinel == i1));
	VERIFY(!(hamon::default_sentinel != i1));

	VERIFY( (i2 == hamon::default_sentinel));
	VERIFY(!(i2 != hamon::default_sentinel));
	VERIFY( (hamon::default_sentinel == i2));
	VERIFY(!(hamon::default_sentinel != i2));

	VERIFY(!(i3 == hamon::default_sentinel));
	VERIFY( (i3 != hamon::default_sentinel));
	VERIFY(!(hamon::default_sentinel == i3));
	VERIFY( (hamon::default_sentinel != i3));

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test4()
{
	using Iterator = hamon::istreambuf_iterator<wchar_t>;
	using Stream = hamon::wistringstream;

	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>() == hamon::default_sentinel)>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>() != hamon::default_sentinel)>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::default_sentinel == hamon::declval<Iterator>())>, "");
	static_assert(hamon::is_same_v<bool, decltype(hamon::default_sentinel != hamon::declval<Iterator>())>, "");
	static_assert(!noexcept(hamon::declval<Iterator>() == hamon::default_sentinel), "");
	static_assert(!noexcept(hamon::declval<Iterator>() != hamon::default_sentinel), "");
	static_assert(!noexcept(hamon::default_sentinel == hamon::declval<Iterator>()), "");
	static_assert(!noexcept(hamon::default_sentinel != hamon::declval<Iterator>()), "");

	Stream stream(L" 1 23");
	Iterator i1;
	Iterator i2(hamon::default_sentinel);
	Iterator i3(stream);

	VERIFY( (i1 == hamon::default_sentinel));
	VERIFY(!(i1 != hamon::default_sentinel));
	VERIFY( (hamon::default_sentinel == i1));
	VERIFY(!(hamon::default_sentinel != i1));

	VERIFY( (i2 == hamon::default_sentinel));
	VERIFY(!(i2 != hamon::default_sentinel));
	VERIFY( (hamon::default_sentinel == i2));
	VERIFY(!(hamon::default_sentinel != i2));

	VERIFY(!(i3 == hamon::default_sentinel));
	VERIFY( (i3 != hamon::default_sentinel));
	VERIFY(!(hamon::default_sentinel == i3));
	VERIFY( (hamon::default_sentinel != i3));

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, CompareTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test3());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test4());
}

}	// namespace compare_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
