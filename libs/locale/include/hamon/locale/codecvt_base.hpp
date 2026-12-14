/**
 *	@file	codecvt_base.hpp
 *
 *	@brief	codecvt_base の定義
 */

#ifndef HAMON_LOCALE_CODECVT_BASE_HPP
#define HAMON_LOCALE_CODECVT_BASE_HPP

namespace hamon
{

// 28.3.4.2.5 Class template codecvt[locale.codecvt]
class codecvt_base
{
public:
	enum result { ok, partial, error, noconv };
};

}	// namespace hamon

#endif // HAMON_LOCALE_CODECVT_BASE_HPP
