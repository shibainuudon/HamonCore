/**
 *	@file	unit_test_iterator_istream_iterator_increment.cpp
 *
 *	@brief	operator++ のテスト
 *
 *	istream_iterator& operator++();
 *	istream_iterator  operator++(int) = default;
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace increment_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test()
{
	using Iterator = hamon::istream_iterator<int>;
	using Stream = hamon::istringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(++hamon::declval<Iterator>())>, "");
	static_assert(!noexcept(++hamon::declval<Iterator>()), "");

	static_assert(hamon::is_same_v<Iterator, decltype(hamon::declval<Iterator>()++)>, "");
	static_assert(!noexcept(hamon::declval<Iterator>()++), "");

	Stream ss(" 1 23 456  ");
	Iterator it1(ss);
	VERIFY(*it1 == 1);
	Iterator& it2 = ++it1;
	VERIFY(&it2 == &it1);
	VERIFY(*it1 == 23);
	VERIFY(*it2 == 23);
	Iterator it3 = it1++;
	VERIFY(it3 == it1);
	VERIFY(*it1 == 456);
	VERIFY(*it2 == 456);
	VERIFY(*it3 == 23);
	++it1;
	VERIFY(it1 == Iterator());

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, IncrementTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test());
}

}	// namespace increment_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
