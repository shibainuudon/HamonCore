/**
 *	@file	messages_base.hpp
 *
 *	@brief	messages_base の定義
 */

#ifndef HAMON_LOCALE_MESSAGES_BASE_HPP
#define HAMON_LOCALE_MESSAGES_BASE_HPP

#include <hamon/cstdint/intptr_t.hpp>

namespace hamon
{

// 28.3.4.8.2 Class template messages[locale.messages]
class messages_base
{
public:
	using catalog = hamon::intptr_t;//unspecified signed integer type;
};

}	// namespace hamon

#endif // HAMON_LOCALE_MESSAGES_BASE_HPP
