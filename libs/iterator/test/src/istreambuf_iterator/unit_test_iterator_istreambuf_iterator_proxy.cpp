/**
 *	@file	unit_test_iterator_istreambuf_iterator_proxy.cpp
 *
 *	@brief	proxy のテスト
 *
 *	template<class charT, class traits>
 *	class istreambuf_iterator<charT, traits>::proxy { // exposition only
 *		charT keep_;
 *		basic_streambuf<charT,traits>* sbuf_;
 *		proxy(charT c, basic_streambuf<charT,traits>* sbuf)
 *		: keep_(c), sbuf_(sbuf) { }
 *	public:
 *		charT operator*() { return keep_; }
 *	};
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/sstream/wistringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/type_traits/is_default_constructible.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace proxy_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::istreambuf_iterator<char>;
	using Stream = hamon::istringstream;
	using Proxy = decltype(hamon::declval<Iterator>()++);
	static_assert(!hamon::is_same_v<Proxy, Iterator&>, "");
	static_assert(!hamon::is_default_constructible_v<Proxy>, "");

	static_assert(hamon::is_same_v<char, decltype(hamon::declval<Proxy>().operator*())>, "");
	static_assert(noexcept(hamon::declval<Proxy>().operator*()), "");

	Stream str("abc");
	Iterator it(str);
	Proxy proxy = it++;
	VERIFY(*proxy == 'a');

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::istreambuf_iterator<wchar_t>;
	using Stream = hamon::wistringstream;
	using Proxy = decltype(hamon::declval<Iterator>()++);
	static_assert(!hamon::is_same_v<Proxy, Iterator&>, "");
	static_assert(!hamon::is_default_constructible_v<Proxy>, "");

	static_assert(hamon::is_same_v<wchar_t, decltype(hamon::declval<Proxy>().operator*())>, "");
	static_assert(noexcept(hamon::declval<Proxy>().operator*()), "");

	Stream str(L"abc");
	Iterator it(str);
	Proxy proxy = it++;
	VERIFY(*proxy == L'a');

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, ProxyTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace proxy_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
