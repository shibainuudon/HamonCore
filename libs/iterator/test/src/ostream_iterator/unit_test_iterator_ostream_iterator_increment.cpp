/**
 *	@file	unit_test_iterator_ostream_iterator_increment.cpp
 *
 *	@brief	operator++ のテスト
 *
 *	ostream_iterator& operator++();
 *	ostream_iterator& operator++(int);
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
namespace increment_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test()
{
	using Iterator = hamon::ostream_iterator<int>;
	using Stream = hamon::ostringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(hamon::declval<Iterator>()++)>, "");
	static_assert(noexcept(hamon::declval<Iterator>()++), "");

	static_assert(hamon::is_same_v<Iterator&, decltype(++hamon::declval<Iterator>())>, "");
	static_assert(noexcept(++hamon::declval<Iterator>()), "");

	Stream ss;
	Iterator it(ss);
	Iterator& it2 = ++it;
	VERIFY(&it2 == &it);
	Iterator& it3 = it++;
	VERIFY(&it3 == &it);

	return true;
}

#undef VERIFY

GTEST_TEST(OStreamIteratorTest, IncrementTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test());
}

}	// namespace increment_test
}	// namespace ostream_iterator_test
}	// namespace hamon_iterator_test
