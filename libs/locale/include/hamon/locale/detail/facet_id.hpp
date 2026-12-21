/**
 *	@file	facet_id.hpp
 *
 *	@brief	facet_id の定義
 */

#ifndef HAMON_LOCALE_DETAIL_FACET_ID_HPP
#define HAMON_LOCALE_DETAIL_FACET_ID_HPP

namespace hamon {
namespace detail {

enum class facet_id_enum
{
	collate_char,
	collate_wchar_t,
	ctype_char,
	ctype_wchar_t,
	codecvt_char_char,
	codecvt_wchar_t_char,
	codecvt_char16_t_char,
	codecvt_char32_t_char,
	codecvt_char16_t_char8_t,
	codecvt_char32_t_char8_t,
	moneypunct_char_false,
	moneypunct_char_true,
	moneypunct_wchar_t_false,
	moneypunct_wchar_t_true,
	money_get_char,
	money_get_wchar_t,
	money_put_char,
	money_put_wchar_t,
	numpunct_char,
	numpunct_wchar_t,
	num_get_char,
	num_get_wchar_t,
	num_put_char,
	num_put_wchar_t,
	time_get_char,
	time_get_wchar_t,
	time_put_char,
	time_put_wchar_t,
	messages_char,
	messages_wchar_t,
	dynamic_start,
	invalid = -1,
};

template <typename Facet>
struct get_facet_id;

}	// namespace detail
}	// namespace hamon

#endif // HAMON_LOCALE_DETAIL_FACET_ID_HPP
