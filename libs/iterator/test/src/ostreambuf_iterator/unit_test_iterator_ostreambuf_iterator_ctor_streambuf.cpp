/**
 *	@file	unit_test_iterator_ostreambuf_iterator_ctor_streambuf.cpp
 *
 *	@brief	streambuf_type* を引数に取るコンストラクタのテスト
 *
 *	ostreambuf_iterator(streambuf_type* s) noexcept;
 */

#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/sstream/ostringstream.hpp>
#include <hamon/sstream/wostringstream.hpp>
#include <hamon/sstream/stringbuf.hpp>
#include <hamon/sstream/wstringbuf.hpp>
#include <hamon/type_traits/is_constructible.hpp>
#include <hamon/type_traits/is_nothrow_constructible.hpp>
#include <hamon/type_traits/is_trivially_constructible.hpp>
#include <hamon/type_traits/is_implicitly_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostreambuf_iterator_test {
namespace ctor_streambuf_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::ostreambuf_iterator<char>;
	using Stream = hamon::ostringstream;
	using Streambuf = hamon::stringbuf;

	static_assert( hamon::is_constructible_v<Iterator, Streambuf*>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, Streambuf*>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, Streambuf*>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, Streambuf*>, "");

	Stream str;
	Iterator it(str.rdbuf());
	VERIFY(!it.failed());

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::ostreambuf_iterator<wchar_t>;
	using Stream = hamon::wostringstream;
	using Streambuf = hamon::wstringbuf;

	static_assert( hamon::is_constructible_v<Iterator, Streambuf*>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, Streambuf*>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, Streambuf*>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, Streambuf*>, "");

	Stream str;
	Iterator it(str.rdbuf());
	VERIFY(!it.failed());

	return true;
}

#undef VERIFY

GTEST_TEST(OStreambufIteratorTest, CtorStreambufTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace ctor_streambuf_test
}	// namespace ostreambuf_iterator_test
}	// namespace hamon_iterator_test
