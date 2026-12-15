/**
 *	@file	unit_test_iterator_ostream_iterator_ctor_ostream_delim.cpp
 *
 *	@brief	ostream_typeとdelimiterを引数に取るコンストラクタのテスト
 *
 *	ostream_iterator(ostream_type& s, const charT* delimiter);
 */

#include <hamon/iterator/ostream_iterator.hpp>
#include <hamon/sstream/ostringstream.hpp>
#include <hamon/sstream/wostringstream.hpp>
#include <hamon/type_traits/is_constructible.hpp>
#include <hamon/type_traits/is_nothrow_constructible.hpp>
#include <hamon/type_traits/is_trivially_constructible.hpp>
#include <hamon/type_traits/is_implicitly_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostream_iterator_test {
namespace ctor_ostream_delim_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::ostream_iterator<int>;
	using Stream = hamon::ostringstream;

	static_assert( hamon::is_constructible_v<Iterator, Stream&, char const*>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, Stream&, char const*>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, Stream&, char const*>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, Stream&, char const*>, "");

	Stream ss;
	Iterator it(ss, ", ");
	VERIFY(ss.good());

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::ostream_iterator<double, wchar_t>;
	using Stream = hamon::wostringstream;

	static_assert( hamon::is_constructible_v<Iterator, Stream&, wchar_t const*>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, Stream&, wchar_t const*>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, Stream&, wchar_t const*>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, Stream&, wchar_t const*>, "");

	Stream ss;
	Iterator it(ss, L", ");
	VERIFY(ss.good());

	return true;
}

#undef VERIFY

GTEST_TEST(OStreamIteratorTest, CtorOStreamDelimTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace ctor_ostream_delim_test
}	// namespace ostream_iterator_test
}	// namespace hamon_iterator_test
