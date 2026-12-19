#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_CreateProcessWithTokenW(const char *file, const int line, const char *func, HANDLE token,
                                           DWORD logon_flags, LPCWSTR application_name, LPWSTR command_line,
                                           DWORD creation_flags, LPVOID environment, LPCWSTR current_directory,
                                           LPSTARTUPINFOW startup_info, LPPROCESS_INFORMATION process_information)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreateProcessWithTokenW(token, logon_flags, application_name, command_line, creation_flags, environment,
                                   current_directory, startup_info, process_information);
}

BOOL mock_CreateProcessWithTokenW(const char *file, const int line, const char *func, HANDLE token, DWORD logon_flags,
                                  LPCWSTR application_name, LPWSTR command_line, DWORD creation_flags,
                                  LPVOID environment, LPCWSTR current_directory, LPSTARTUPINFOW startup_info,
                                  LPPROCESS_INFORMATION process_information)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->CreateProcessWithTokenW(file, line, func, token, logon_flags, application_name,
                                                          command_line, creation_flags, environment, current_directory,
                                                          startup_info, process_information);
    }
    else
    {
        mock_ret = delegate_real_CreateProcessWithTokenW(file, line, func, token, logon_flags, application_name,
                                                         command_line, creation_flags, environment, current_directory,
                                                         startup_info, process_information);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreateProcessWithTokenW 0x%p, 0x%p, 0x%p", (void *)token, (const void *)application_name,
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
