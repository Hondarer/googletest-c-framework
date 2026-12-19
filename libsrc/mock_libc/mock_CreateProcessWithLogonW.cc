#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_CreateProcessWithLogonW(const char *file, const int line, const char *func, LPCWSTR username,
                                           LPCWSTR domain, LPCWSTR password, DWORD logon_flags,
                                           LPCWSTR application_name, LPWSTR command_line, DWORD creation_flags,
                                           LPVOID environment, LPCWSTR current_directory, LPSTARTUPINFOW startup_info,
                                           LPPROCESS_INFORMATION process_information)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreateProcessWithLogonW(username, domain, password, logon_flags, application_name, command_line,
                                   creation_flags, environment, current_directory, startup_info, process_information);
}

BOOL mock_CreateProcessWithLogonW(const char *file, const int line, const char *func, LPCWSTR username, LPCWSTR domain,
                                  LPCWSTR password, DWORD logon_flags, LPCWSTR application_name, LPWSTR command_line,
                                  DWORD creation_flags, LPVOID environment, LPCWSTR current_directory,
                                  LPSTARTUPINFOW startup_info, LPPROCESS_INFORMATION process_information)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->CreateProcessWithLogonW(file, line, func, username, domain, password, logon_flags,
                                                          application_name, command_line, creation_flags, environment,
                                                          current_directory, startup_info, process_information);
    }
    else
    {
        mock_ret = delegate_real_CreateProcessWithLogonW(file, line, func, username, domain, password, logon_flags,
                                                         application_name, command_line, creation_flags, environment,
                                                         current_directory, startup_info, process_information);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreateProcessWithLogonW 0x%p, 0x%p, 0x%p", (const void *)username, (const void *)application_name,
               (void *)command_line);
        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %d\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
