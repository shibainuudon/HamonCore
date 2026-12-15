/**
 *	@file	unit_test_iterator_ostream_iterator_assign_t.cpp
 *
 *	@brief	operator= のテスト
 *
 *	ostream_iterator& operator=(const T& value);
 */

#include <hamon/iterator/ostream_iterator.hpp>
#include <hamon/sstream/ostringstream.hpp>
#include <hamon/sstream/wostringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostream_iterator_test {
namespace assign_t_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::ostream_iterator<int>;
	using Stream = hamon::ostringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(hamon::declval<Iterator>().operator=(hamon::declval<int>()))>, "");
	static_assert(!noexcept(hamon::declval<Iterator>().operator=(hamon::declval<int>())), "");

	Stream ss;
	Iterator it(ss);
	it = 2;
	VERIFY(ss.str() == "2");
	it = 3;
	VERIFY(ss.str() == "23");

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::ostream_iterator<double>;
	using Stream = hamon::ostringstream;

	Stream ss;
	Iterator it(ss, ", ");
	it = 2.4;
	VERIFY(ss.str() == "2.4, ");
	it = 3;
	VERIFY(ss.str() == "2.4, 3, ");

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test3()
{
	using Iterator = hamon::ostream_iterator<int, wchar_t>;
	using Stream = hamon::wostringstream;

	Stream ss;
	Iterator it(ss);
	it = 2;
	VERIFY(ss.str() == L"2");
	it = 3;
	VERIFY(ss.str() == L"23");

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test4()
{
	using Iterator = hamon::ostream_iterator<double, wchar_t>;
	using Stream = hamon::wostringstream;

	Stream ss;
	Iterator it(ss, L"*");
	it = 2.4;
	VERIFY(ss.str() == L"2.4*");
	it = 3;
	VERIFY(ss.str() == L"2.4*3*");

	return true;
}

#undef VERIFY

GTEST_TEST(OStreamIteratorTest, AssignTTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test3());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test4());
}

}	// namespace assign_t_test
}	// namespace ostream_iterator_test
}	// namespace hamon_iterator_test
