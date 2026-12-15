/**
 *	@file	unit_test_iterator_istreambuf_iterator_equal.cpp
 *
 *	@brief	equal のテスト
 *
 *	bool equal(const istreambuf_iterator& b) const;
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
namespace equal_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::istreambuf_iterator<char>;
	using Stream = hamon::istringstream;

	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>().equal(hamon::declval<Iterator>()))>, "");
	static_assert(!noexcept(hamon::declval<Iterator>().equal(hamon::declval<Iterator>())), "");

	Stream inf1("abc");
	Stream inf2("def");
	Iterator i1(inf1);
	Iterator i2(inf2);
	Iterator i3;
	Iterator i4;
	Iterator i5(nullptr);

	VERIFY( i1.equal(i1));
	VERIFY( i1.equal(i2));
	VERIFY(!i1.equal(i3));
	VERIFY(!i1.equal(i4));
	VERIFY(!i1.equal(i5));

	VERIFY( i2.equal(i1));
	VERIFY( i2.equal(i2));
	VERIFY(!i2.equal(i3));
	VERIFY(!i2.equal(i4));
	VERIFY(!i2.equal(i5));

	VERIFY(!i3.equal(i1));
	VERIFY(!i3.equal(i2));
	VERIFY( i3.equal(i3));
	VERIFY( i3.equal(i4));
	VERIFY( i3.equal(i5));

	VERIFY(!i4.equal(i1));
	VERIFY(!i4.equal(i2));
	VERIFY( i4.equal(i3));
	VERIFY( i4.equal(i4));
	VERIFY( i4.equal(i5));

	VERIFY(!i5.equal(i1));
	VERIFY(!i5.equal(i2));
	VERIFY( i5.equal(i3));
	VERIFY( i5.equal(i4));
	VERIFY( i5.equal(i5));

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::istreambuf_iterator<wchar_t>;
	using Stream = hamon::wistringstream;

	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>().equal(hamon::declval<Iterator>()))>, "");
	static_assert(!noexcept(hamon::declval<Iterator>().equal(hamon::declval<Iterator>())), "");

	Stream inf1(L"abc");
	Stream inf2(L"def");
	Iterator i1(inf1);
	Iterator i2(inf2);
	Iterator i3;
	Iterator i4;
	Iterator i5(nullptr);

	VERIFY( i1.equal(i1));
	VERIFY( i1.equal(i2));
	VERIFY(!i1.equal(i3));
	VERIFY(!i1.equal(i4));
	VERIFY(!i1.equal(i5));

	VERIFY( i2.equal(i1));
	VERIFY( i2.equal(i2));
	VERIFY(!i2.equal(i3));
	VERIFY(!i2.equal(i4));
	VERIFY(!i2.equal(i5));

	VERIFY(!i3.equal(i1));
	VERIFY(!i3.equal(i2));
	VERIFY( i3.equal(i3));
	VERIFY( i3.equal(i4));
	VERIFY( i3.equal(i5));

	VERIFY(!i4.equal(i1));
	VERIFY(!i4.equal(i2));
	VERIFY( i4.equal(i3));
	VERIFY( i4.equal(i4));
	VERIFY( i4.equal(i5));

	VERIFY(!i5.equal(i1));
	VERIFY(!i5.equal(i2));
	VERIFY( i5.equal(i3));
	VERIFY( i5.equal(i4));
	VERIFY( i5.equal(i5));

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, EqualTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace equal_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
