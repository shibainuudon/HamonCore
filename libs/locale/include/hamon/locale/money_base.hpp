/**
 *	@file	money_base.hpp
 *
 *	@brief	money_base の定義
 */

#ifndef HAMON_LOCALE_MONEY_BASE_HPP
#define HAMON_LOCALE_MONEY_BASE_HPP

namespace hamon
{

// 28.3.4.7.4 Class template moneypunct[locale.moneypunct]
class money_base
{
public:
	enum part { none, space, symbol, sign, value };
	struct pattern { char field[4]; };
};

}	// namespace hamon

#endif // HAMON_LOCALE_MONEY_BASE_HPP
