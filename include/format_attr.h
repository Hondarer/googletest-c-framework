#ifndef FORMAT_ATTR_H
#define FORMAT_ATTR_H

#if defined(_WIN32)
    #include <sal.h>
    #define TESTFW_PRINTF_FORMAT_STRING                _Printf_format_string_
    #define TESTFW_PRINTF_FORMAT(fmt_index, first_arg) /* none on MSVC */
    #define TESTFW_SCANF_FORMAT_STRING                 _Scanf_format_string_
    #define TESTFW_SCANF_FORMAT(fmt_index, first_arg)  /* none on MSVC */
#else                                         // _WIN32
    #define TESTFW_PRINTF_FORMAT_STRING
    #define TESTFW_PRINTF_FORMAT(fmt_index, first_arg) __attribute__((format(printf, fmt_index, first_arg)))
    #define TESTFW_SCANF_FORMAT_STRING
    #define TESTFW_SCANF_FORMAT(fmt_index, first_arg) __attribute__((format(scanf, fmt_index, first_arg)))
#endif // _WIN32

#endif // FORMAT_ATTR_H
