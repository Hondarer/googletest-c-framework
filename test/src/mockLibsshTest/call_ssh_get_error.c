#include <libssh/libssh.h>

const char *caller_file(void);
int caller_line(void);
const char *call_ssh_get_error(void *error);

const char *caller_file(void)
{
    return __FILE__;
}

/* 置換マクロを呼ぶ行と照合するため、2 つの定義を隣接させる。 */
// clang-format off
int caller_line(void) { return __LINE__ + 1; }
const char *call_ssh_get_error(void *error) { return ssh_get_error(error); }

// clang-format on
