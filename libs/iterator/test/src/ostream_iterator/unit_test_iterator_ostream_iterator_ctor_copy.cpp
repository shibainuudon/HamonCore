/**
 *	@file	unit_test_iterator_ostream_iterator_ctor_copy.cpp
 *
 *	@brief	コピーコンストラクタのテスト
 *
 *	ostream_iterator(const ostream_iterator& x);
 */

#include <hamon/iterator/ostream_iterator.hpp>
#include <hamon/sstream/ostringstream.hpp>
#include <hamon/type_traits/is_copy_constructible.hpp>
#include <hamon/type_traits/is_nothrow_copy_constructible.hpp>
#include <hamon/type_traits/is_trivially_copy_constructible.hpp>
#include <hamon/type_traits/is_implicitly_copy_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostream_iterator_test {
namespace ctor_copy_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test()
{
	using Iterator = hamon::ostream_iterator<int>;
	using Stream = hamon::ostringstream;

	static_assert( hamon::is_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_nothrow_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_trivially_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_implicitly_copy_constructible_v<Iterator>, "");

	Stream ss;
	Iterator it1(ss);
	Iterator it2 = it1;
	VERIFY(ss.good());
	(void)it2;

	return true;
}

#undef VERIFY

GTEST_TEST(OStreamIteratorTest, CtorCopyTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test());
}

}	// namespace ctor_copy_test
}	// namespace ostream_iterator_test
}	// namespace hamon_iterator_test
