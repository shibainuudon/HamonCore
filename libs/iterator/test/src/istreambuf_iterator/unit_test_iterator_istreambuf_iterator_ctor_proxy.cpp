/**
 *	@file	unit_test_iterator_istreambuf_iterator_ctor_proxy.cpp
 *
 *	@brief	const proxy& を引数に取るコンストラクタのテスト
 *
 *	istreambuf_iterator(const proxy& p) noexcept;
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
namespace ctor_proxy_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::istreambuf_iterator<char>;
	using Stream = hamon::istringstream;
	using Proxy = decltype(hamon::declval<Iterator>()++);

	static_assert( hamon::is_constructible_v<Iterator, const Proxy&>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, const Proxy&>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, const Proxy&>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, const Proxy&>, "");

	{
		Stream inf("abc");
		Iterator j(inf);
		Iterator i = j++;
		VERIFY(i != Iterator());
		VERIFY(*i == 'b');
	}

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::istreambuf_iterator<wchar_t>;
	using Stream = hamon::wistringstream;
	using Proxy = decltype(hamon::declval<Iterator>()++);

	static_assert( hamon::is_constructible_v<Iterator, const Proxy&>, "");
	static_assert( hamon::is_nothrow_constructible_v<Iterator, const Proxy&>, "");
	static_assert(!hamon::is_trivially_constructible_v<Iterator, const Proxy&>, "");
	static_assert( hamon::is_implicitly_constructible_v<Iterator, const Proxy&>, "");

	{
		Stream inf(L"abc");
		Iterator j(inf);
		Iterator i = j++;
		VERIFY(i != Iterator());
		VERIFY(*i == L'b');
	}

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, CtorProxyTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace ctor_proxy_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
