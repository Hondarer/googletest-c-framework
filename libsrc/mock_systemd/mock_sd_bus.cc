#include <mock_systemd.h>
#include <mock_instance.h>

#ifndef _WIN32

int delegate_real_sd_bus_message_new_method_call(const char *file, const int line, const char *func, sd_bus *bus,
                                                 sd_bus_message **m, const char *destination, const char *path,
                                                 const char *interface, const char *member)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_new_method_call(bus, m, destination, path, interface, member);
}

int mock_sd_bus_message_new_method_call(const char *file, const int line, const char *func, sd_bus *bus,
                                        sd_bus_message **m, const char *destination, const char *path,
                                        const char *interface, const char *member)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_new_method_call(file, line, func, bus, m, destination, path, interface,
                                                                 member);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_new_method_call(file, line, func, bus, m, destination, path, interface,
                                                                member);
    }

    return mock_ret;
}

int delegate_real_sd_bus_message_append_basic(const char *file, const int line, const char *func, sd_bus_message *m,
                                              char type, const void *p)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_append_basic(m, type, p);
}

int mock_sd_bus_message_append_basic(const char *file, const int line, const char *func, sd_bus_message *m, char type,
                                     const void *p)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_append_basic(file, line, func, m, type, p);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_append_basic(file, line, func, m, type, p);
    }

    return mock_ret;
}

int delegate_real_sd_bus_message_read_basic(const char *file, const int line, const char *func, sd_bus_message *m,
                                            char type, void *p)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_read_basic(m, type, p);
}

int mock_sd_bus_message_read_basic(const char *file, const int line, const char *func, sd_bus_message *m, char type,
                                   void *p)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_read_basic(file, line, func, m, type, p);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_read_basic(file, line, func, m, type, p);
    }

    return mock_ret;
}

sd_bus_message *delegate_real_sd_bus_message_unref(const char *file, const int line, const char *func,
                                                   sd_bus_message *m)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_unref(m);
}

sd_bus_message *mock_sd_bus_message_unref(const char *file, const int line, const char *func, sd_bus_message *m)
{
    sd_bus_message *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_unref(file, line, func, m);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_unref(file, line, func, m);
    }

    return mock_ret;
}

int delegate_real_sd_bus_call(const char *file, const int line, const char *func, sd_bus *bus, sd_bus_message *m,
                              uint64_t usec, sd_bus_error *ret_error, sd_bus_message **reply)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_call(bus, m, usec, ret_error, reply);
}

int mock_sd_bus_call(const char *file, const int line, const char *func, sd_bus *bus, sd_bus_message *m, uint64_t usec,
                     sd_bus_error *ret_error, sd_bus_message **reply)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_call(file, line, func, bus, m, usec, ret_error, reply);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_call(file, line, func, bus, m, usec, ret_error, reply);
    }

    return mock_ret;
}

int delegate_real_sd_bus_call_async(const char *file, const int line, const char *func, sd_bus *bus, sd_bus_slot **slot,
                                    sd_bus_message *m, sd_bus_message_handler_t callback, void *userdata, uint64_t usec)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_call_async(bus, slot, m, callback, userdata, usec);
}

int mock_sd_bus_call_async(const char *file, const int line, const char *func, sd_bus *bus, sd_bus_slot **slot,
                           sd_bus_message *m, sd_bus_message_handler_t callback, void *userdata, uint64_t usec)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_call_async(file, line, func, bus, slot, m, callback, userdata, usec);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_call_async(file, line, func, bus, slot, m, callback, userdata, usec);
    }

    return mock_ret;
}

sd_bus_slot *delegate_real_sd_bus_slot_unref(const char *file, const int line, const char *func, sd_bus_slot *slot)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_slot_unref(slot);
}

sd_bus_slot *mock_sd_bus_slot_unref(const char *file, const int line, const char *func, sd_bus_slot *slot)
{
    sd_bus_slot *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_slot_unref(file, line, func, slot);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_slot_unref(file, line, func, slot);
    }

    return mock_ret;
}

void delegate_real_sd_bus_error_free(const char *file, const int line, const char *func, sd_bus_error *e)
{
    (void)file;
    (void)line;
    (void)func;
    sd_bus_error_free(e);
}

void mock_sd_bus_error_free(const char *file, const int line, const char *func, sd_bus_error *e)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_call->sd_bus_error_free(file, line, func, e);
    }
    else
    {
        delegate_real_sd_bus_error_free(file, line, func, e);
    }
}

int delegate_real_sd_bus_message_is_method_error(const char *file, const int line, const char *func, sd_bus_message *m,
                                                 const char *name)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_is_method_error(m, name);
}

int mock_sd_bus_message_is_method_error(const char *file, const int line, const char *func, sd_bus_message *m,
                                        const char *name)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_is_method_error(file, line, func, m, name);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_is_method_error(file, line, func, m, name);
    }

    return mock_ret;
}

const sd_bus_error *delegate_real_sd_bus_message_get_error(const char *file, const int line, const char *func,
                                                           sd_bus_message *m)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_get_error(m);
}

const sd_bus_error *mock_sd_bus_message_get_error(const char *file, const int line, const char *func, sd_bus_message *m)
{
    const sd_bus_error *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_get_error(file, line, func, m);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_get_error(file, line, func, m);
    }

    return mock_ret;
}

int delegate_real_sd_bus_open_system(const char *file, const int line, const char *func, sd_bus **ret)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_open_system(ret);
}

int mock_sd_bus_open_system(const char *file, const int line, const char *func, sd_bus **ret)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_open_system(file, line, func, ret);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_open_system(file, line, func, ret);
    }

    return mock_ret;
}

int delegate_real_sd_bus_match_signal(const char *file, const int line, const char *func, sd_bus *bus,
                                      sd_bus_slot **ret, const char *sender, const char *path, const char *interface,
                                      const char *member, sd_bus_message_handler_t callback, void *userdata)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_match_signal(bus, ret, sender, path, interface, member, callback, userdata);
}

int mock_sd_bus_match_signal(const char *file, const int line, const char *func, sd_bus *bus, sd_bus_slot **ret,
                             const char *sender, const char *path, const char *interface, const char *member,
                             sd_bus_message_handler_t callback, void *userdata)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_match_signal(file, line, func, bus, ret, sender, path, interface, member,
                                                      callback, userdata);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_match_signal(file, line, func, bus, ret, sender, path, interface, member,
                                                     callback, userdata);
    }

    return mock_ret;
}

int delegate_real_sd_bus_attach_event(const char *file, const int line, const char *func, sd_bus *bus, sd_event *e,
                                      int priority)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_attach_event(bus, e, priority);
}

int mock_sd_bus_attach_event(const char *file, const int line, const char *func, sd_bus *bus, sd_event *e, int priority)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_attach_event(file, line, func, bus, e, priority);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_attach_event(file, line, func, bus, e, priority);
    }

    return mock_ret;
}

sd_bus *delegate_real_sd_bus_flush_close_unref(const char *file, const int line, const char *func, sd_bus *bus)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_flush_close_unref(bus);
}

sd_bus *mock_sd_bus_flush_close_unref(const char *file, const int line, const char *func, sd_bus *bus)
{
    sd_bus *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_flush_close_unref(file, line, func, bus);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_flush_close_unref(file, line, func, bus);
    }

    return mock_ret;
}

const char *delegate_real_sd_bus_message_get_path(const char *file, const int line, const char *func, sd_bus_message *m)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_get_path(m);
}

const char *mock_sd_bus_message_get_path(const char *file, const int line, const char *func, sd_bus_message *m)
{
    const char *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_get_path(file, line, func, m);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_get_path(file, line, func, m);
    }

    return mock_ret;
}

int delegate_real_sd_bus_path_decode(const char *file, const int line, const char *func, const char *path,
                                     const char *prefix, char **ret_external_id)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_path_decode(path, prefix, ret_external_id);
}

int mock_sd_bus_path_decode(const char *file, const int line, const char *func, const char *path, const char *prefix,
                            char **ret_external_id)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_path_decode(file, line, func, path, prefix, ret_external_id);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_path_decode(file, line, func, path, prefix, ret_external_id);
    }

    return mock_ret;
}

int delegate_real_sd_bus_message_enter_container(const char *file, const int line, const char *func, sd_bus_message *m,
                                                 char type, const char *contents)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_enter_container(m, type, contents);
}

int mock_sd_bus_message_enter_container(const char *file, const int line, const char *func, sd_bus_message *m,
                                        char type, const char *contents)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_enter_container(file, line, func, m, type, contents);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_enter_container(file, line, func, m, type, contents);
    }

    return mock_ret;
}

int delegate_real_sd_bus_message_exit_container(const char *file, const int line, const char *func, sd_bus_message *m)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_exit_container(m);
}

int mock_sd_bus_message_exit_container(const char *file, const int line, const char *func, sd_bus_message *m)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_exit_container(file, line, func, m);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_exit_container(file, line, func, m);
    }

    return mock_ret;
}

int delegate_real_sd_bus_message_skip(const char *file, const int line, const char *func, sd_bus_message *m,
                                      const char *types)
{
    (void)file;
    (void)line;
    (void)func;
    return sd_bus_message_skip(m, types);
}

int mock_sd_bus_message_skip(const char *file, const int line, const char *func, sd_bus_message *m, const char *types)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_systemd); mock_call)
    {
        mock_ret = mock_call->sd_bus_message_skip(file, line, func, m, types);
    }
    else
    {
        mock_ret = delegate_real_sd_bus_message_skip(file, line, func, m, types);
    }

    return mock_ret;
}

#endif // _WIN32
