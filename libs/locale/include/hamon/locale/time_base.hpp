/**
 *	@file	time_base.hpp
 *
 *	@brief	time_base の定義
 */

#ifndef HAMON_LOCALE_TIME_BASE_HPP
#define HAMON_LOCALE_TIME_BASE_HPP

namespace hamon
{

// 28.3.4.6.2 Class template time_get[locale.time.get]
class time_base
{
public:
	enum dateorder { no_order, dmy, mdy, ymd, ydm };
};

}	// namespace hamon

#endif // HAMON_LOCALE_TIME_BASE_HPP
