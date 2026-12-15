/**
 *	@file	unit_test_iterator_istream_iterator_ctor_istream.cpp
 *
 *	@brief	istream_typeを引数に取るコンストラクタのテスト
 *
 *	istream_iterator(istream_type& s);
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/type_traits/is_constructible.hpp>
#include <hamon/type_traits/is_nothrow_constructible.hpp>
#include <hamon/type_traits/is_trivially_constructible.hpp>
#include <hamon/type_traits/is_implicitly_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace ctor_istream_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test()
{
	using Iterator = hamon::istream_iterator<int>;
	using Stream = hamon::istringstream;

	static_assert( hamon::is_constructible_v<Iterator, Stream&>, "");
	static_assert(!hamon::is_nothrow_constructible_v<Iterator, Stream&>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, Stream&>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, Stream&>, "");

	Stream ss(" 1 23");
	Iterator it(ss);
    VERIFY(it != Iterator());
    VERIFY(ss.peek() == ' ');
    VERIFY(ss.good());
    int j = 0;
    ss >> j;
    VERIFY(j == 23);

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, CtorIStreamTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test());
}

}	// namespace ctor_istream_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
