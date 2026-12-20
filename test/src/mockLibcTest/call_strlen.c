#include <string.h>

const char *caller_file(void);
int caller_line(void);
size_t call_strlen(const char *text);

const char *caller_file(void)
{
    return __FILE__;
}

/* 置換マクロを呼ぶ行と照合するため、2 つの定義を隣接させる。 */
// clang-format off
int caller_line(void) { return __LINE__ + 1; }
size_t call_strlen(const char *text) { return strlen(text); }

// clang-format on
