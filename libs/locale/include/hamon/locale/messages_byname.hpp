/**
 *	@file	messages_byname.hpp
 *
 *	@brief	messages_byname の定義
 */

#ifndef HAMON_LOCALE_MESSAGES_BYNAME_HPP
#define HAMON_LOCALE_MESSAGES_BYNAME_HPP

#include <hamon/locale/messages.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.8.3 Class template messages_byname[locale.messages.byname]
template <typename charT>
class messages_byname : public messages<charT>
{
public:
	using catalog = messages_base::catalog;
	using string_type = hamon::basic_string<charT>;

	explicit HAMON_CXX20_CONSTEXPR
	messages_byname(char const* name, hamon::size_t refs = 0)
		: messages<charT>(refs)
	{
		(void)name;
	}

	explicit HAMON_CXX20_CONSTEXPR
	messages_byname(hamon::string const& name, hamon::size_t refs = 0)
		: messages_byname(name.c_str(), refs)
	{}

protected:
	HAMON_CXX20_CONSTEXPR
	~messages_byname() override
	{}
};

}	// namespace hamon

#endif // HAMON_LOCALE_MESSAGES_BYNAME_HPP
