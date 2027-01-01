#include <mock_systemd.h>
#include <mock_instance.h>

#ifndef _WIN32

int delegate_real_sd_get_sessions(const char *file, const int line, const char *func, char ***sessions)
{
    (void)file;
    (void)line;
    (void)func;

    return sd_get_sessions(sessions);
}

int mock_sd_get_sessions(const char *file, const int line, const char *func, char ***sessions)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_get_sessions(file, line, func, sessions);
    }
    else
    {
        mock_ret = delegate_real_sd_get_sessions(file, line, func, sessions);
    }

    return mock_ret;
}

int delegate_real_sd_session_get_uid(const char *file, const int line, const char *func, const char *session,
                                     uid_t *uid)
{
    (void)file;
    (void)line;
    (void)func;

    return sd_session_get_uid(session, uid);
}

int mock_sd_session_get_uid(const char *file, const int line, const char *func, const char *session, uid_t *uid)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_session_get_uid(file, line, func, session, uid);
    }
    else
    {
        mock_ret = delegate_real_sd_session_get_uid(file, line, func, session, uid);
    }

    return mock_ret;
}

int delegate_real_sd_session_get_state(const char *file, const int line, const char *func, const char *session,
                                       char **state)
{
    (void)file;
    (void)line;
    (void)func;

    return sd_session_get_state(session, state);
}

int mock_sd_session_get_state(const char *file, const int line, const char *func, const char *session, char **state)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_session_get_state(file, line, func, session, state);
    }
    else
    {
        mock_ret = delegate_real_sd_session_get_state(file, line, func, session, state);
    }

    return mock_ret;
}

int delegate_real_sd_session_get_class(const char *file, const int line, const char *func, const char *session,
                                       char **clazz)
{
    (void)file;
    (void)line;
    (void)func;

    return sd_session_get_class(session, clazz);
}

int mock_sd_session_get_class(const char *file, const int line, const char *func, const char *session, char **clazz)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_session_get_class(file, line, func, session, clazz);
    }
    else
    {
        mock_ret = delegate_real_sd_session_get_class(file, line, func, session, clazz);
    }

    return mock_ret;
}

int delegate_real_sd_session_is_remote(const char *file, const int line, const char *func, const char *session)
{
    (void)file;
    (void)line;
    (void)func;

    return sd_session_is_remote(session);
}

int mock_sd_session_is_remote(const char *file, const int line, const char *func, const char *session)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_session_is_remote(file, line, func, session);
    }
    else
    {
        mock_ret = delegate_real_sd_session_is_remote(file, line, func, session);
    }

    return mock_ret;
}

int delegate_real_sd_session_get_display(const char *file, const int line, const char *func, const char *session,
                                         char **display)
{
    (void)file;
    (void)line;
    (void)func;

    return sd_session_get_display(session, display);
}

int mock_sd_session_get_display(const char *file, const int line, const char *func, const char *session, char **display)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_session_get_display(file, line, func, session, display);
    }
    else
    {
        mock_ret = delegate_real_sd_session_get_display(file, line, func, session, display);
    }

    return mock_ret;
}

int delegate_real_sd_seat_get_active(const char *file, const int line, const char *func, const char *seat,
                                     char **session, uid_t *uid)
{
    (void)file;
    (void)line;
    (void)func;

    return sd_seat_get_active(seat, session, uid);
}

int mock_sd_seat_get_active(const char *file, const int line, const char *func, const char *seat, char **session,
                            uid_t *uid)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_seat_get_active(file, line, func, seat, session, uid);
    }
    else
    {
        mock_ret = delegate_real_sd_seat_get_active(file, line, func, seat, session, uid);
    }

    return mock_ret;
}

#endif // _WIN32
