/**
 *	@file	unit_test_iterator_ostream_iterator_ctor_ostream.cpp
 *
 *	@brief	ostream_typeを引数に取るコンストラクタのテスト
 *
 *	ostream_iterator(ostream_type& s);
 */

#include <hamon/iterator/ostream_iterator.hpp>
#include <hamon/sstream/ostringstream.hpp>
#include <hamon/type_traits/is_constructible.hpp>
#include <hamon/type_traits/is_nothrow_constructible.hpp>
#include <hamon/type_traits/is_trivially_constructible.hpp>
#include <hamon/type_traits/is_implicitly_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostream_iterator_test {
namespace ctor_ostream_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test()
{
	using Iterator = hamon::ostream_iterator<int>;
	using Stream = hamon::ostringstream;

	static_assert( hamon::is_constructible_v<Iterator, Stream&>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, Stream&>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, Stream&>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, Stream&>, "");

	Stream ss;
	Iterator it(ss);
	VERIFY(ss.good());

	return true;
}

#undef VERIFY

GTEST_TEST(OStreamIteratorTest, CtorOStreamTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test());
}

}	// namespace ctor_ostream_test
}	// namespace ostream_iterator_test
}	// namespace hamon_iterator_test
