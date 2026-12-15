/**
 *	@file	unit_test_iterator_istreambuf_iterator_ctor_copy.cpp
 *
 *	@brief	コピーコンストラクタのテスト
 *
 *	istreambuf_iterator(const istreambuf_iterator&) noexcept = default;
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/type_traits/is_copy_constructible.hpp>
#include <hamon/type_traits/is_nothrow_copy_constructible.hpp>
#include <hamon/type_traits/is_trivially_copy_constructible.hpp>
#include <hamon/type_traits/is_implicitly_copy_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace ctor_copy_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT>
HAMON_CXX14_CONSTEXPR bool test()
{
	using Iterator = hamon::istreambuf_iterator<charT>;

	static_assert( hamon::is_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_nothrow_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_trivially_copy_constructible_v<Iterator>, "");
	static_assert( hamon::is_implicitly_copy_constructible_v<Iterator>, "");

	Iterator it1;
	Iterator it2(it1);
	VERIFY(it2 == Iterator());

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, CtorCopyTest)
{
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE((test<char>()));
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE((test<wchar_t>()));
}

}	// namespace ctor_copy_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
