/**
 *	@file	unit_test_iterator_istream_iterator_dereference.cpp
 *
 *	@brief	operator* のテスト
 *
 *	const T& operator*() const;
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace dereference_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test()
{
	using Iterator = hamon::istream_iterator<int>;
	using Stream = hamon::istringstream;

	static_assert(hamon::is_same_v<int const&, decltype(hamon::declval<Iterator>().operator*())>, "");
	static_assert(noexcept(hamon::declval<Iterator>().operator*()), "");

	Stream ss(" 1 23");
	Iterator it(ss);

	VERIFY(*it == 1);
	VERIFY(*it == 1);

	++it;

	VERIFY(*it == 23);
	VERIFY(*it == 23);

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, DereferenceTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test());
}

}	// namespace dereference_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
