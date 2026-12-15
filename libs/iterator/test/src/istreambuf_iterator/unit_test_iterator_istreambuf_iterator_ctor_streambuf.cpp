/**
 *	@file	unit_test_iterator_istreambuf_iterator_ctor_streambuf.cpp
 *
 *	@brief	streambuf_type* を引数に取るコンストラクタのテスト
 *
 *	istreambuf_iterator(streambuf_type* s) noexcept;
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/sstream/wistringstream.hpp>
#include <hamon/sstream/stringbuf.hpp>
#include <hamon/sstream/wstringbuf.hpp>
#include <hamon/type_traits/is_constructible.hpp>
#include <hamon/type_traits/is_nothrow_constructible.hpp>
#include <hamon/type_traits/is_trivially_constructible.hpp>
#include <hamon/type_traits/is_implicitly_constructible.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace ctor_streambuf_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::istreambuf_iterator<char>;
	using Stream = hamon::istringstream;
	using Streambuf = hamon::stringbuf;

	static_assert( hamon::is_constructible_v<Iterator, Streambuf*>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, Streambuf*>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, Streambuf*>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, Streambuf*>, "");

	{
		Iterator it(nullptr);
		VERIFY(it == Iterator());
	}
	{
		Stream str;
		Iterator it(str.rdbuf());
		VERIFY(it == Iterator());
	}
	{
		Stream str("a");
		Iterator it(str.rdbuf());
		VERIFY(it != Iterator());
	}

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::istreambuf_iterator<wchar_t>;
	using Stream = hamon::wistringstream;
	using Streambuf = hamon::wstringbuf;

	static_assert( hamon::is_constructible_v<Iterator, Streambuf*>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, Streambuf*>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, Streambuf*>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, Streambuf*>, "");

	{
		Iterator it(nullptr);
		VERIFY(it == Iterator());
	}
	{
		Stream str;
		Iterator it(str.rdbuf());
		VERIFY(it == Iterator());
	}
	{
		Stream str(L"a");
		Iterator it(str.rdbuf());
		VERIFY(it != Iterator());
	}

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, CtorStreambufTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace ctor_streambuf_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
