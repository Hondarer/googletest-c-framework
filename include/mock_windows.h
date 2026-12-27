#ifdef _WIN32

    #ifndef _MOCK_WINDOWS_H
        #define _MOCK_WINDOWS_H

        /* winsock2.h を windows.h より先に取り込み、winsock.h との衝突を防ぐ。 */
        #ifndef WIN32_LEAN_AND_MEAN
            #define WIN32_LEAN_AND_MEAN
        #endif /* WIN32_LEAN_AND_MEAN */
        #include <winsock2.h>
        #include <ws2tcpip.h>
        #include <windows.h>
        #include <evntrace.h>
        #include <winsvc.h> /* WIN32_LEAN_AND_MEAN では取り込まれないため */
        #ifdef byte
            #undef byte /* C++17 std::byte と Windows SDK byte typedef の競合を解消 */
        #endif          /* byte */

        #ifdef __cplusplus
extern "C"
{
        #endif

    extern ULONGLONG mock_GetTickCount64(const char *, const int, const char *);
    extern BOOL mock_QueryPerformanceFrequency(const char *, const int, const char *, LARGE_INTEGER *);
    extern BOOL mock_QueryPerformanceCounter(const char *, const int, const char *, LARGE_INTEGER *);
    extern void mock_GetSystemTimeAsFileTime(const char *, const int, const char *, LPFILETIME);
    extern void mock_GetSystemTimePreciseAsFileTime(const char *, const int, const char *, LPFILETIME);
    extern void mock_QueryUnbiasedInterruptTimePrecise(const char *, const int, const char *, PULONGLONG);
    extern HANDLE mock_GetStdHandle(const char *, const int, const char *, DWORD);
    extern BOOL mock_GetConsoleMode(const char *, const int, const char *, HANDLE, LPDWORD);
    extern BOOL mock_GetConsoleScreenBufferInfo(const char *, const int, const char *, HANDLE,
                                                PCONSOLE_SCREEN_BUFFER_INFO);
    extern BOOL mock_SetConsoleMode(const char *, const int, const char *, HANDLE, DWORD);
    extern DWORD mock_WaitForSingleObject(const char *, const int, const char *, HANDLE, DWORD);
    extern BOOL mock_ReadConsoleW(const char *, const int, const char *, HANDLE, LPVOID, DWORD, LPDWORD,
                                  PCONSOLE_READCONSOLE_CONTROL);
    extern BOOL mock_WriteConsoleW(const char *, const int, const char *, HANDLE, const VOID *, DWORD, LPDWORD, LPVOID);
    extern BOOL mock_ReadFile(const char *, const int, const char *, HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);
    extern BOOL mock_WriteFile(const char *, const int, const char *, HANDLE, LPCVOID, DWORD, LPDWORD, LPOVERLAPPED);
    extern HANDLE mock_CreateFileMappingA(const char *, const int, const char *, HANDLE, LPSECURITY_ATTRIBUTES, DWORD,
                                          DWORD, DWORD, LPCSTR);
    extern LPVOID mock_MapViewOfFile(const char *, const int, const char *, HANDLE, DWORD, DWORD, DWORD, SIZE_T);
    extern BOOL mock_UnmapViewOfFile(const char *, const int, const char *, LPCVOID);
    extern BOOL mock_FlushViewOfFile(const char *, const int, const char *, LPCVOID, SIZE_T);
    extern BOOL mock_FlushFileBuffers(const char *, const int, const char *, HANDLE);
    extern BOOL mock_GetFileTime(const char *, const int, const char *, HANDLE, LPFILETIME, LPFILETIME, LPFILETIME);
    extern BOOL mock_SetFileTime(const char *, const int, const char *, HANDLE, const FILETIME *, const FILETIME *,
                                 const FILETIME *);
    extern BOOL mock_CloseHandle(const char *, const int, const char *, HANDLE);
    extern DWORD mock_GetLastError(const char *, const int, const char *);
    extern DWORD mock_GetModuleFileNameW(const char *, const int, const char *, HMODULE, LPWSTR, DWORD);
    extern BOOL mock_GetComputerNameExW(const char *, const int, const char *, COMPUTER_NAME_FORMAT, LPWSTR, LPDWORD);
    extern BOOL mock_GetUserPreferredUILanguages(const char *, const int, const char *, DWORD, PULONG, PZZWSTR, PULONG);
    extern int mock_GetUserDefaultLocaleName(const char *, const int, const char *, LPWSTR, int);
    extern BOOL mock_GetExitCodeProcess(const char *, const int, const char *, HANDLE, LPDWORD);
    extern BOOL mock_TerminateProcess(const char *, const int, const char *, HANDLE, UINT);
    extern BOOL mock_InitializeProcThreadAttributeList(const char *, const int, const char *,
                                                       LPPROC_THREAD_ATTRIBUTE_LIST, DWORD, DWORD, PSIZE_T);
    extern BOOL mock_UpdateProcThreadAttribute(const char *, const int, const char *, LPPROC_THREAD_ATTRIBUTE_LIST,
                                               DWORD, DWORD_PTR, PVOID, SIZE_T, PVOID, PSIZE_T);
    extern void mock_DeleteProcThreadAttributeList(const char *, const int, const char *, LPPROC_THREAD_ATTRIBUTE_LIST);
    extern BOOL mock_CreateProcessW(const char *, const int, const char *, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES,
                                    LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW,
                                    LPPROCESS_INFORMATION);
    extern HANDLE mock_GetCurrentProcess(const char *, const int, const char *);
    extern DWORD mock_GetCurrentProcessId(const char *, const int, const char *);
    extern BOOL mock_DuplicateHandle(const char *, const int, const char *, HANDLE, HANDLE, HANDLE, LPHANDLE, DWORD,
                                     BOOL, DWORD);
    extern HANDLE mock_OpenProcess(const char *, const int, const char *, DWORD, BOOL, DWORD);
    extern HANDLE mock_OpenThread(const char *, const int, const char *, DWORD, BOOL, DWORD);
    extern BOOL mock_SetPriorityClass(const char *, const int, const char *, HANDLE, DWORD);
    extern HANDLE mock_CreateJobObjectW(const char *, const int, const char *, LPSECURITY_ATTRIBUTES, LPCWSTR);
    extern BOOL mock_AssignProcessToJobObject(const char *, const int, const char *, HANDLE, HANDLE);
    extern BOOL mock_TerminateJobObject(const char *, const int, const char *, HANDLE, UINT);
    extern BOOL mock_GenerateConsoleCtrlEvent(const char *, const int, const char *, DWORD, DWORD);
    extern DWORD mock_ResumeThread(const char *, const int, const char *, HANDLE);
    extern BOOL mock_CreatePipe(const char *, const int, const char *, PHANDLE, PHANDLE, LPSECURITY_ATTRIBUTES, DWORD);
    extern UINT mock_GetSystemDirectoryW(const char *, const int, const char *, LPWSTR, UINT);
    extern HANDLE mock_CreateEventW(const char *, const int, const char *, LPSECURITY_ATTRIBUTES, BOOL, BOOL, LPCWSTR);
    extern DWORD mock_WaitForMultipleObjects(const char *, const int, const char *, DWORD, const HANDLE *, BOOL, DWORD);
    extern HANDLE mock_CreateWaitableTimerExW(const char *, const int, const char *, LPSECURITY_ATTRIBUTES, LPCWSTR,
                                              DWORD, DWORD);
    extern BOOL mock_SetWaitableTimer(const char *, const int, const char *, HANDLE, const LARGE_INTEGER *, LONG,
                                      PTIMERAPCROUTINE, LPVOID, BOOL);
    extern void mock_Sleep(const char *, const int, const char *, DWORD);
    extern BOOL mock_SystemParametersInfoW(const char *, const int, const char *, UINT, UINT, PVOID, UINT);
    extern DWORD mock_GetPriorityClass(const char *, const int, const char *, HANDLE);
    extern BOOL mock_SetProcessInformation(const char *, const int, const char *, HANDLE, PROCESS_INFORMATION_CLASS,
                                           LPVOID, DWORD);
    extern BOOL mock_GetProcessInformation(const char *, const int, const char *, HANDLE, PROCESS_INFORMATION_CLASS,
                                           LPVOID, DWORD);
    extern BOOL mock_SetProcessPriorityBoost(const char *, const int, const char *, HANDLE, BOOL);
    extern BOOL mock_GetProcessPriorityBoost(const char *, const int, const char *, HANDLE, PBOOL);
    extern BOOL mock_SetThreadPriority(const char *, const int, const char *, HANDLE, int);
    extern int mock_GetThreadPriority(const char *, const int, const char *, HANDLE);
    extern BOOL mock_SetStdHandle(const char *, const int, const char *, DWORD, HANDLE);
    extern DWORD mock_GetFileType(const char *, const int, const char *, HANDLE);
    extern HANDLE mock_CreateFileW(const char *, const int, const char *, LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES,
                                   DWORD, DWORD, HANDLE);
    extern BOOL mock_GetFileInformationByHandleEx(const char *, const int, const char *, HANDLE,
                                                  FILE_INFO_BY_HANDLE_CLASS, LPVOID, DWORD);
    extern BOOL mock_SetFileInformationByHandle(const char *, const int, const char *, HANDLE,
                                                FILE_INFO_BY_HANDLE_CLASS, LPVOID, DWORD);
    extern BOOL mock_GetFileInformationByHandle(const char *, const int, const char *, HANDLE,
                                                LPBY_HANDLE_FILE_INFORMATION);
    extern DWORD mock_GetFullPathNameW(const char *, const int, const char *, LPCWSTR, DWORD, LPWSTR, LPWSTR *);
    extern BOOL mock_MoveFileExW(const char *, const int, const char *, LPCWSTR, LPCWSTR, DWORD);
    extern BOOL mock_DeleteFileW(const char *, const int, const char *, LPCWSTR);
    extern BOOL mock_GetFileAttributesExW(const char *, const int, const char *, LPCWSTR, GET_FILEEX_INFO_LEVELS,
                                          LPVOID);
    extern BOOL mock_GetDiskFreeSpaceExW(const char *, const int, const char *, LPCWSTR, PULARGE_INTEGER,
                                         PULARGE_INTEGER, PULARGE_INTEGER);
    extern BOOL mock_SetServiceStatus(const char *, const int, const char *, SERVICE_STATUS_HANDLE, LPSERVICE_STATUS);
    extern BOOL mock_SetConsoleCtrlHandler(const char *, const int, const char *, PHANDLER_ROUTINE, BOOL);
    extern UINT mock_GetConsoleCP(const char *, const int, const char *);
    extern UINT mock_GetConsoleOutputCP(const char *, const int, const char *);
    extern BOOL mock_SetConsoleCP(const char *, const int, const char *, UINT);
    extern BOOL mock_SetConsoleOutputCP(const char *, const int, const char *, UINT);
    extern BOOL mock_AttachConsole(const char *, const int, const char *, DWORD);
    extern BOOL mock_FreeConsole(const char *, const int, const char *);
    extern int mock_MultiByteToWideChar(const char *, const int, const char *, UINT, DWORD, LPCCH, int, LPWSTR, int);
    extern int mock_WideCharToMultiByte(const char *, const int, const char *, UINT, DWORD, LPCWCH, int, LPSTR, int,
                                        LPCCH, LPBOOL);
    extern void mock_OutputDebugStringW(const char *, const int, const char *, LPCWSTR);
    extern BOOL mock_SetHandleInformation(const char *, const int, const char *, HANDLE, DWORD, DWORD);
    extern BOOL mock_SetEvent(const char *, const int, const char *, HANDLE);
    extern BOOL mock_ResetEvent(const char *, const int, const char *, HANDLE);
    extern BOOL mock_CancelIoEx(const char *, const int, const char *, HANDLE, LPOVERLAPPED);
    extern BOOL mock_GetOverlappedResult(const char *, const int, const char *, HANDLE, LPOVERLAPPED, LPDWORD, BOOL);
    extern BOOL mock_GetTokenInformation(const char *, const int, const char *, HANDLE, TOKEN_INFORMATION_CLASS, LPVOID,
                                         DWORD, PDWORD);
    extern BOOL mock_OpenProcessToken(const char *, const int, const char *, HANDLE, DWORD, PHANDLE);
    extern BOOL mock_OpenThreadToken(const char *, const int, const char *, HANDLE, DWORD, BOOL, PHANDLE);
    extern BOOL mock_DuplicateTokenEx(const char *, const int, const char *, HANDLE, DWORD, LPSECURITY_ATTRIBUTES,
                                      SECURITY_IMPERSONATION_LEVEL, TOKEN_TYPE, PHANDLE);
    extern BOOL mock_SetTokenInformation(const char *, const int, const char *, HANDLE, TOKEN_INFORMATION_CLASS, LPVOID,
                                         DWORD);
    extern BOOL mock_LookupAccountNameW(const char *, const int, const char *, LPCWSTR, LPCWSTR, PSID, LPDWORD, LPWSTR,
                                        LPDWORD, PSID_NAME_USE);
    extern BOOL mock_LookupAccountSidW(const char *, const int, const char *, LPCWSTR, PSID, LPWSTR, LPDWORD, LPWSTR,
                                       LPDWORD, PSID_NAME_USE);
    extern BOOL mock_LogonUserW(const char *, const int, const char *, LPCWSTR, LPCWSTR, LPCWSTR, DWORD, DWORD,
                                PHANDLE);
    extern BOOL mock_CreateProcessAsUserW(const char *, const int, const char *, HANDLE, LPCWSTR, LPWSTR,
                                          LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID, LPCWSTR,
                                          LPSTARTUPINFOW, LPPROCESS_INFORMATION);
    extern BOOL mock_CreateProcessWithTokenW(const char *, const int, const char *, HANDLE, DWORD, LPCWSTR, LPWSTR,
                                             DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION);
    extern BOOL mock_CreateProcessWithLogonW(const char *, const int, const char *, LPCWSTR, LPCWSTR, LPCWSTR, DWORD,
                                             LPCWSTR, LPWSTR, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW,
                                             LPPROCESS_INFORMATION);
    extern BOOL mock_AllocateLocallyUniqueId(const char *, const int, const char *, PLUID);
    extern BOOL mock_ProcessIdToSessionId(const char *, const int, const char *, DWORD, DWORD *);
    extern BOOL mock_GetNamedPipeClientProcessId(const char *, const int, const char *, HANDLE, PULONG);
    extern BOOL mock_GetNamedPipeServerProcessId(const char *, const int, const char *, HANDLE, PULONG);
    extern BOOL mock_GetQueuedCompletionStatus(const char *, const int, const char *, HANDLE, LPDWORD, PULONG_PTR,
                                               LPOVERLAPPED *, DWORD);
    extern BOOL mock_PostQueuedCompletionStatus(const char *, const int, const char *, HANDLE, DWORD, ULONG_PTR,
                                                LPOVERLAPPED);
    extern BOOL mock_ConnectNamedPipe(const char *, const int, const char *, HANDLE, LPOVERLAPPED);
    extern BOOL mock_DisconnectNamedPipe(const char *, const int, const char *, HANDLE);
    extern DWORD mock_GetTempPathW(const char *, const int, const char *, DWORD, LPWSTR);
    extern UINT mock_GetTempFileNameW(const char *, const int, const char *, LPCWSTR, LPCWSTR, UINT, LPWSTR);
    extern HMODULE mock_GetModuleHandleW(const char *, const int, const char *, LPCWSTR);
    extern FARPROC mock_GetProcAddress(const char *, const int, const char *, HMODULE, LPCSTR);
    extern int mock_CompareStringOrdinal(const char *, const int, const char *, LPCWCH, int, LPCWCH, int, BOOL);
    extern ULONG mock_StartTraceW(const char *, const int, const char *, CONTROLTRACE_ID *, LPCWSTR,
                                  PEVENT_TRACE_PROPERTIES);
    extern ULONG mock_ControlTraceW(const char *, const int, const char *, CONTROLTRACE_ID, LPCWSTR,
                                    PEVENT_TRACE_PROPERTIES, ULONG);
    extern ULONG mock_EnableTraceEx2(const char *, const int, const char *, CONTROLTRACE_ID, LPCGUID, ULONG, UCHAR,
                                     ULONGLONG, ULONGLONG, ULONG, PENABLE_TRACE_PARAMETERS);
    extern PROCESSTRACE_HANDLE mock_OpenTraceW(const char *, const int, const char *, PEVENT_TRACE_LOGFILEW);
    extern ULONG mock_ProcessTrace(const char *, const int, const char *, PROCESSTRACE_HANDLE *, ULONG, LPFILETIME,
                                   LPFILETIME);
    extern ULONG mock_CloseTrace(const char *, const int, const char *, PROCESSTRACE_HANDLE);
    extern BOOL mock_ChangeServiceConfig2W(const char *, const int, const char *, SC_HANDLE, DWORD, LPVOID);
    extern BOOL mock_StartServiceCtrlDispatcherW(const char *, const int, const char *, const SERVICE_TABLE_ENTRYW *);
    extern DWORD mock_WTSGetActiveConsoleSessionId(const char *, const int, const char *);
    extern HANDLE mock_CreateNamedPipeW(const char *, const int, const char *, LPCWSTR, DWORD, DWORD, DWORD, DWORD,
                                        DWORD, DWORD, LPSECURITY_ATTRIBUTES);
    extern BOOL mock_GetNamedPipeInfo(const char *, const int, const char *, HANDLE, LPDWORD, LPDWORD, LPDWORD,
                                      LPDWORD);
    extern BOOL mock_ImpersonateNamedPipeClient(const char *, const int, const char *, HANDLE);
    extern BOOL mock_RevertToSelf(const char *, const int, const char *);
    extern BOOL mock_SetThreadToken(const char *, const int, const char *, PHANDLE, HANDLE);
    extern BOOL mock_CreateWellKnownSid(const char *, const int, const char *, WELL_KNOWN_SID_TYPE, PSID, PSID,
                                        LPDWORD);
    extern BOOL mock_InitializeAcl(const char *, const int, const char *, PACL, DWORD, DWORD);
    extern BOOL mock_AddAccessAllowedAce(const char *, const int, const char *, PACL, DWORD, DWORD, PSID);
    extern BOOL mock_SetSecurityDescriptorDacl(const char *, const int, const char *, PSECURITY_DESCRIPTOR, BOOL, PACL,
                                               BOOL);
    extern BOOL mock_SetSecurityDescriptorControl(const char *, const int, const char *, PSECURITY_DESCRIPTOR,
                                                  SECURITY_DESCRIPTOR_CONTROL, SECURITY_DESCRIPTOR_CONTROL);
    extern BOOL mock_SetSecurityDescriptorOwner(const char *, const int, const char *, PSECURITY_DESCRIPTOR, PSID,
                                                BOOL);
    extern BOOL mock_GetSecurityDescriptorControl(const char *, const int, const char *, PSECURITY_DESCRIPTOR,
                                                  PSECURITY_DESCRIPTOR_CONTROL, LPDWORD);
    extern BOOL mock_GetAce(const char *, const int, const char *, PACL, DWORD, LPVOID *);
    extern HLOCAL mock_LocalFree(const char *, const int, const char *, HLOCAL);
    extern HANDLE mock_RegisterEventSourceW(const char *, const int, const char *, LPCWSTR, LPCWSTR);
    extern BOOL mock_ReportEventW(const char *, const int, const char *, HANDLE, WORD, WORD, DWORD, PSID, WORD, DWORD,
                                  LPCWSTR *, LPVOID);
    extern BOOL mock_DeregisterEventSource(const char *, const int, const char *, HANDLE);
    extern LSTATUS mock_RegCreateKeyExW(const char *, const int, const char *, HKEY, LPCWSTR, DWORD, LPWSTR, DWORD,
                                        REGSAM, const LPSECURITY_ATTRIBUTES, PHKEY, LPDWORD);
    extern LSTATUS mock_RegSetValueExW(const char *, const int, const char *, HKEY, LPCWSTR, DWORD, DWORD, const BYTE *,
                                       DWORD);
    extern LSTATUS mock_RegGetValueW(const char *, const int, const char *, HKEY, LPCWSTR, LPCWSTR, DWORD, LPDWORD,
                                     PVOID, LPDWORD);
    extern LSTATUS mock_RegCloseKey(const char *, const int, const char *, HKEY);
    extern void mock_RaiseFailFastException(const char *, const int, const char *, PEXCEPTION_RECORD, PCONTEXT, DWORD);

        #ifdef __cplusplus
}
        #endif

        #ifdef _IN_OVERRIDE_HEADER_WINDOWS_H

            #define GetTickCount64() mock_GetTickCount64(__FILE__, __LINE__, __func__)
            #define QueryPerformanceFrequency(frequency) \
                mock_QueryPerformanceFrequency(__FILE__, __LINE__, __func__, frequency)
            #define QueryPerformanceCounter(counter) mock_QueryPerformanceCounter(__FILE__, __LINE__, __func__, counter)
            #define GetSystemTimeAsFileTime(file_time) \
                mock_GetSystemTimeAsFileTime(__FILE__, __LINE__, __func__, file_time)
            #define GetSystemTimePreciseAsFileTime(file_time) \
                mock_GetSystemTimePreciseAsFileTime(__FILE__, __LINE__, __func__, file_time)
            #define QueryUnbiasedInterruptTimePrecise(interrupt_time) \
                mock_QueryUnbiasedInterruptTimePrecise(__FILE__, __LINE__, __func__, interrupt_time)
            #define GetStdHandle(std_handle) mock_GetStdHandle(__FILE__, __LINE__, __func__, std_handle)
            #define GetConsoleMode(console_handle, mode) \
                mock_GetConsoleMode(__FILE__, __LINE__, __func__, console_handle, mode)
            #define GetConsoleScreenBufferInfo(console_handle, info) \
                mock_GetConsoleScreenBufferInfo(__FILE__, __LINE__, __func__, console_handle, info)
            #define SetConsoleMode(console_handle, mode) \
                mock_SetConsoleMode(__FILE__, __LINE__, __func__, console_handle, mode)
            #define WaitForSingleObject(handle, milliseconds) \
                mock_WaitForSingleObject(__FILE__, __LINE__, __func__, handle, milliseconds)
            #define ReadConsoleW(handle, buffer, count, read, control) \
                mock_ReadConsoleW(__FILE__, __LINE__, __func__, handle, buffer, count, read, control)
            #define WriteConsoleW(console_output, buffer, chars_to_write, chars_written, reserved) \
                mock_WriteConsoleW(__FILE__, __LINE__, __func__, console_output, buffer, chars_to_write, \
                                   chars_written, reserved)
            #define ReadFile(file_handle, buffer, bytes_to_read, bytes_read, overlapped) \
                mock_ReadFile(__FILE__, __LINE__, __func__, file_handle, buffer, bytes_to_read, bytes_read, overlapped)
            #define WriteFile(file_handle, buffer, bytes_to_write, bytes_written, overlapped) \
                mock_WriteFile(__FILE__, __LINE__, __func__, file_handle, buffer, bytes_to_write, bytes_written, \
                               overlapped)
            #define CreateFileMappingA(file, attributes, protect, size_high, size_low, name) \
                mock_CreateFileMappingA(__FILE__, __LINE__, __func__, file, attributes, protect, size_high, size_low, \
                                        name)
            #define MapViewOfFile(mapping, access, offset_high, offset_low, bytes) \
                mock_MapViewOfFile(__FILE__, __LINE__, __func__, mapping, access, offset_high, offset_low, bytes)
            #define UnmapViewOfFile(address)        mock_UnmapViewOfFile(__FILE__, __LINE__, __func__, address)
            #define FlushViewOfFile(address, bytes) mock_FlushViewOfFile(__FILE__, __LINE__, __func__, address, bytes)
            #define FlushFileBuffers(file)          mock_FlushFileBuffers(__FILE__, __LINE__, __func__, file)
            #define GetFileTime(file_handle, creation, last_access, last_write) \
                mock_GetFileTime(__FILE__, __LINE__, __func__, file_handle, creation, last_access, last_write)
            #define SetFileTime(file_handle, creation, last_access, last_write) \
                mock_SetFileTime(__FILE__, __LINE__, __func__, file_handle, creation, last_access, last_write)
            #define CloseHandle(handle) mock_CloseHandle(__FILE__, __LINE__, __func__, handle)
            #define GetLastError()      mock_GetLastError(__FILE__, __LINE__, __func__)
            #define GetModuleFileNameW(module, filename, size) \
                mock_GetModuleFileNameW(__FILE__, __LINE__, __func__, module, filename, size)
            #define GetComputerNameExW(name_type, buffer, size) \
                mock_GetComputerNameExW(__FILE__, __LINE__, __func__, name_type, buffer, size)
            #define GetUserPreferredUILanguages(flags, language_count, languages, language_size) \
                mock_GetUserPreferredUILanguages(__FILE__, __LINE__, __func__, flags, language_count, languages, \
                                                 language_size)
            #define GetUserDefaultLocaleName(locale_name, locale_name_count) \
                mock_GetUserDefaultLocaleName(__FILE__, __LINE__, __func__, locale_name, locale_name_count)
            #define GetExitCodeProcess(process, exit_code) \
                mock_GetExitCodeProcess(__FILE__, __LINE__, __func__, process, exit_code)
            #define TerminateProcess(process, exit_code) \
                mock_TerminateProcess(__FILE__, __LINE__, __func__, process, exit_code)
            #define InitializeProcThreadAttributeList(attribute_list, attribute_count, flags, size) \
                mock_InitializeProcThreadAttributeList(__FILE__, __LINE__, __func__, attribute_list, attribute_count, \
                                                       flags, size)
            #define UpdateProcThreadAttribute(attribute_list, flags, attribute, value, size, previous, return_size) \
                mock_UpdateProcThreadAttribute(__FILE__, __LINE__, __func__, attribute_list, flags, attribute, value, \
                                               size, previous, return_size)
            #define DeleteProcThreadAttributeList(attribute_list) \
                mock_DeleteProcThreadAttributeList(__FILE__, __LINE__, __func__, attribute_list)
            #define CreateProcessW(application_name, command_line, process_attributes, thread_attributes, \
                                   inherit_handles, creation_flags, environment, current_directory, startup_info, \
                                   process_information) \
                mock_CreateProcessW(__FILE__, __LINE__, __func__, application_name, command_line, process_attributes, \
                                    thread_attributes, inherit_handles, creation_flags, environment, \
                                    current_directory, startup_info, process_information)
            #define GetCurrentProcess()   mock_GetCurrentProcess(__FILE__, __LINE__, __func__)
            #define GetCurrentProcessId() mock_GetCurrentProcessId(__FILE__, __LINE__, __func__)
            #define DuplicateHandle(source_process, source_handle, target_process, target_handle, desired_access, \
                                    inherit_handle, options) \
                mock_DuplicateHandle(__FILE__, __LINE__, __func__, source_process, source_handle, target_process, \
                                     target_handle, desired_access, inherit_handle, options)
            #define OpenProcess(desired_access, inherit_handle, process_id) \
                mock_OpenProcess(__FILE__, __LINE__, __func__, desired_access, inherit_handle, process_id)
            #define OpenThread(desired_access, inherit_handle, thread_id) \
                mock_OpenThread(__FILE__, __LINE__, __func__, desired_access, inherit_handle, thread_id)
            #define SetPriorityClass(process, priority_class) \
                mock_SetPriorityClass(__FILE__, __LINE__, __func__, process, priority_class)
            #define CreateJobObjectW(attributes, name) \
                mock_CreateJobObjectW(__FILE__, __LINE__, __func__, attributes, name)
            #define AssignProcessToJobObject(job, process) \
                mock_AssignProcessToJobObject(__FILE__, __LINE__, __func__, job, process)
            #define TerminateJobObject(job, exit_code) \
                mock_TerminateJobObject(__FILE__, __LINE__, __func__, job, exit_code)
            #define GenerateConsoleCtrlEvent(ctrl_event, process_group_id) \
                mock_GenerateConsoleCtrlEvent(__FILE__, __LINE__, __func__, ctrl_event, process_group_id)
            #define ResumeThread(thread) mock_ResumeThread(__FILE__, __LINE__, __func__, thread)
            #define CreatePipe(read_pipe, write_pipe, attributes, size) \
                mock_CreatePipe(__FILE__, __LINE__, __func__, read_pipe, write_pipe, attributes, size)
            #define GetSystemDirectoryW(buffer, size) \
                mock_GetSystemDirectoryW(__FILE__, __LINE__, __func__, buffer, size)
            #define CreateEventW(attributes, manual_reset, initial_state, name) \
                mock_CreateEventW(__FILE__, __LINE__, __func__, attributes, manual_reset, initial_state, name)
            #define WaitForMultipleObjects(count, handles, wait_all, milliseconds) \
                mock_WaitForMultipleObjects(__FILE__, __LINE__, __func__, count, handles, wait_all, milliseconds)
            #define CreateWaitableTimerExW(attributes, name, flags, desired_access) \
                mock_CreateWaitableTimerExW(__FILE__, __LINE__, __func__, attributes, name, flags, desired_access)
            #define SetWaitableTimer(timer, due_time, period, routine, routine_arg, resume) \
                mock_SetWaitableTimer(__FILE__, __LINE__, __func__, timer, due_time, period, routine, routine_arg, \
                                      resume)
            #define Sleep(milliseconds) mock_Sleep(__FILE__, __LINE__, __func__, milliseconds)
            #define SystemParametersInfoW(action, param, pv_param, win_ini) \
                mock_SystemParametersInfoW(__FILE__, __LINE__, __func__, action, param, pv_param, win_ini)
            #define GetPriorityClass(process) mock_GetPriorityClass(__FILE__, __LINE__, __func__, process)
            #define SetProcessInformation(process, information_class, information, information_size) \
                mock_SetProcessInformation(__FILE__, __LINE__, __func__, process, information_class, information, \
                                           information_size)
            #define GetProcessInformation(process, information_class, information, information_size) \
                mock_GetProcessInformation(__FILE__, __LINE__, __func__, process, information_class, information, \
                                           information_size)
            #define SetProcessPriorityBoost(process, disable_priority_boost) \
                mock_SetProcessPriorityBoost(__FILE__, __LINE__, __func__, process, disable_priority_boost)
            #define GetProcessPriorityBoost(process, disable_priority_boost) \
                mock_GetProcessPriorityBoost(__FILE__, __LINE__, __func__, process, disable_priority_boost)
            #define SetThreadPriority(thread, priority) \
                mock_SetThreadPriority(__FILE__, __LINE__, __func__, thread, priority)
            #define GetThreadPriority(thread)        mock_GetThreadPriority(__FILE__, __LINE__, __func__, thread)
            #define SetStdHandle(std_handle, handle) mock_SetStdHandle(__FILE__, __LINE__, __func__, std_handle, handle)
            #define GetFileType(file_handle)         mock_GetFileType(__FILE__, __LINE__, __func__, file_handle)
            #define CreateFileW(file_name, desired_access, share_mode, security_attributes, creation_disposition, \
                                flags_and_attributes, template_file) \
                mock_CreateFileW(__FILE__, __LINE__, __func__, file_name, desired_access, share_mode, \
                                 security_attributes, creation_disposition, flags_and_attributes, template_file)
            #define GetFileInformationByHandleEx(file_handle, information_class, information, buffer_size) \
                mock_GetFileInformationByHandleEx(__FILE__, __LINE__, __func__, file_handle, information_class, \
                                                  information, buffer_size)
            #define SetFileInformationByHandle(file_handle, information_class, information, buffer_size) \
                mock_SetFileInformationByHandle(__FILE__, __LINE__, __func__, file_handle, information_class, \
                                                information, buffer_size)
            #define GetFileInformationByHandle(file_handle, file_information) \
                mock_GetFileInformationByHandle(__FILE__, __LINE__, __func__, file_handle, file_information)
            #define GetFullPathNameW(file_name, buffer_length, buffer, file_part) \
                mock_GetFullPathNameW(__FILE__, __LINE__, __func__, file_name, buffer_length, buffer, file_part)
            #define MoveFileExW(existing_file_name, new_file_name, flags) \
                mock_MoveFileExW(__FILE__, __LINE__, __func__, existing_file_name, new_file_name, flags)
            #define DeleteFileW(file_name) mock_DeleteFileW(__FILE__, __LINE__, __func__, file_name)
            #define GetFileAttributesExW(file_name, info_level_id, file_information) \
                mock_GetFileAttributesExW(__FILE__, __LINE__, __func__, file_name, info_level_id, file_information)
            #define GetDiskFreeSpaceExW(directory_name, free_bytes_available, total_bytes, total_free_bytes) \
                mock_GetDiskFreeSpaceExW(__FILE__, __LINE__, __func__, directory_name, free_bytes_available, \
                                         total_bytes, total_free_bytes)
            #define SetServiceStatus(service_status_handle, service_status) \
                mock_SetServiceStatus(__FILE__, __LINE__, __func__, service_status_handle, service_status)
            #define SetConsoleCtrlHandler(handler_routine, add) \
                mock_SetConsoleCtrlHandler(__FILE__, __LINE__, __func__, handler_routine, add)
            #define GetConsoleCP()                   mock_GetConsoleCP(__FILE__, __LINE__, __func__)
            #define GetConsoleOutputCP()             mock_GetConsoleOutputCP(__FILE__, __LINE__, __func__)
            #define SetConsoleCP(code_page_id)       mock_SetConsoleCP(__FILE__, __LINE__, __func__, code_page_id)
            #define SetConsoleOutputCP(code_page_id) mock_SetConsoleOutputCP(__FILE__, __LINE__, __func__, code_page_id)
            #define AttachConsole(process_id)        mock_AttachConsole(__FILE__, __LINE__, __func__, process_id)
            #define FreeConsole()                    mock_FreeConsole(__FILE__, __LINE__, __func__)
            #define MultiByteToWideChar(code_page, flags, multi_byte_str, multi_byte_count, wide_char_str, \
                                        wide_char_count) \
                mock_MultiByteToWideChar(__FILE__, __LINE__, __func__, code_page, flags, multi_byte_str, \
                                         multi_byte_count, wide_char_str, wide_char_count)
            #define WideCharToMultiByte(code_page, flags, wide_char_str, wide_char_count, multi_byte_str, \
                                        multi_byte_count, default_char, used_default_char) \
                mock_WideCharToMultiByte(__FILE__, __LINE__, __func__, code_page, flags, wide_char_str, \
                                         wide_char_count, multi_byte_str, multi_byte_count, default_char, \
                                         used_default_char)
            #define OutputDebugStringW(output_string) \
                mock_OutputDebugStringW(__FILE__, __LINE__, __func__, output_string)
            #define SetHandleInformation(object, mask, flags) \
                mock_SetHandleInformation(__FILE__, __LINE__, __func__, object, mask, flags)
            #define SetEvent(event)   mock_SetEvent(__FILE__, __LINE__, __func__, event)
            #define ResetEvent(event) mock_ResetEvent(__FILE__, __LINE__, __func__, event)
            #define CancelIoEx(file_handle, overlapped) \
                mock_CancelIoEx(__FILE__, __LINE__, __func__, file_handle, overlapped)
            #define GetOverlappedResult(file_handle, overlapped, bytes_transferred, wait) \
                mock_GetOverlappedResult(__FILE__, __LINE__, __func__, file_handle, overlapped, bytes_transferred, wait)
            #define GetTokenInformation(token_handle, token_information_class, token_information, \
                                        token_information_length, return_length) \
                mock_GetTokenInformation(__FILE__, __LINE__, __func__, token_handle, token_information_class, \
                                         token_information, token_information_length, return_length)
            #define OpenProcessToken(process_handle, desired_access, token_handle) \
                mock_OpenProcessToken(__FILE__, __LINE__, __func__, process_handle, desired_access, token_handle)
            #define OpenThreadToken(thread_handle, desired_access, open_as_self, token_handle) \
                mock_OpenThreadToken(__FILE__, __LINE__, __func__, thread_handle, desired_access, open_as_self, \
                                     token_handle)
            #define DuplicateTokenEx(existing_token, desired_access, token_attributes, impersonation_level, \
                                     token_type, new_token) \
                mock_DuplicateTokenEx(__FILE__, __LINE__, __func__, existing_token, desired_access, token_attributes, \
                                      impersonation_level, token_type, new_token)
            #define SetTokenInformation(token_handle, token_information_class, token_information, \
                                        token_information_length) \
                mock_SetTokenInformation(__FILE__, __LINE__, __func__, token_handle, token_information_class, \
                                         token_information, token_information_length)
            #define LookupAccountNameW(system_name, account_name, sid, sid_size, referenced_domain_name, \
                                       referenced_domain_name_size, use) \
                mock_LookupAccountNameW(__FILE__, __LINE__, __func__, system_name, account_name, sid, sid_size, \
                                        referenced_domain_name, referenced_domain_name_size, use)
            #define LookupAccountSidW(system_name, sid, name, name_size, referenced_domain_name, \
                                      referenced_domain_name_size, use) \
                mock_LookupAccountSidW(__FILE__, __LINE__, __func__, system_name, sid, name, name_size, \
                                       referenced_domain_name, referenced_domain_name_size, use)
            #define LogonUserW(username, domain, password, logon_type, logon_provider, token) \
                mock_LogonUserW(__FILE__, __LINE__, __func__, username, domain, password, logon_type, logon_provider, \
                                token)
            #define CreateProcessAsUserW(token, application_name, command_line, process_attributes, thread_attributes, \
                                         inherit_handles, creation_flags, environment, current_directory, \
                                         startup_info, process_information) \
                mock_CreateProcessAsUserW(__FILE__, __LINE__, __func__, token, application_name, command_line, \
                                          process_attributes, thread_attributes, inherit_handles, creation_flags, \
                                          environment, current_directory, startup_info, process_information)
            #define CreateProcessWithTokenW(token, logon_flags, application_name, command_line, creation_flags, \
                                            environment, current_directory, startup_info, process_information) \
                mock_CreateProcessWithTokenW(__FILE__, __LINE__, __func__, token, logon_flags, application_name, \
                                             command_line, creation_flags, environment, current_directory, \
                                             startup_info, process_information)
            #define CreateProcessWithLogonW(username, domain, password, logon_flags, application_name, command_line, \
                                            creation_flags, environment, current_directory, startup_info, \
                                            process_information) \
                mock_CreateProcessWithLogonW(__FILE__, __LINE__, __func__, username, domain, password, logon_flags, \
                                             application_name, command_line, creation_flags, environment, \
                                             current_directory, startup_info, process_information)
            #define AllocateLocallyUniqueId(luid) mock_AllocateLocallyUniqueId(__FILE__, __LINE__, __func__, luid)
            #define ProcessIdToSessionId(process_id, session_id) \
                mock_ProcessIdToSessionId(__FILE__, __LINE__, __func__, process_id, session_id)
            #define GetNamedPipeClientProcessId(pipe, client_process_id) \
                mock_GetNamedPipeClientProcessId(__FILE__, __LINE__, __func__, pipe, client_process_id)
            #define GetNamedPipeServerProcessId(pipe, server_process_id) \
                mock_GetNamedPipeServerProcessId(__FILE__, __LINE__, __func__, pipe, server_process_id)
            #define GetQueuedCompletionStatus(completion_port, bytes_transferred, completion_key, overlapped, \
                                              milliseconds) \
                mock_GetQueuedCompletionStatus(__FILE__, __LINE__, __func__, completion_port, bytes_transferred, \
                                               completion_key, overlapped, milliseconds)
            #define PostQueuedCompletionStatus(completion_port, bytes_transferred, completion_key, overlapped) \
                mock_PostQueuedCompletionStatus(__FILE__, __LINE__, __func__, completion_port, bytes_transferred, \
                                                completion_key, overlapped)
            #define ConnectNamedPipe(named_pipe, overlapped) \
                mock_ConnectNamedPipe(__FILE__, __LINE__, __func__, named_pipe, overlapped)
            #define DisconnectNamedPipe(named_pipe) mock_DisconnectNamedPipe(__FILE__, __LINE__, __func__, named_pipe)
            #define GetTempPathW(buffer_length, buffer) \
                mock_GetTempPathW(__FILE__, __LINE__, __func__, buffer_length, buffer)
            #define GetTempFileNameW(path_name, prefix_string, unique, temp_file_name) \
                mock_GetTempFileNameW(__FILE__, __LINE__, __func__, path_name, prefix_string, unique, temp_file_name)
            #define GetModuleHandleW(module_name) mock_GetModuleHandleW(__FILE__, __LINE__, __func__, module_name)
            #define GetProcAddress(module, proc_name) \
                mock_GetProcAddress(__FILE__, __LINE__, __func__, module, proc_name)
            #define CompareStringOrdinal(string1, count1, string2, count2, ignore_case) \
                mock_CompareStringOrdinal(__FILE__, __LINE__, __func__, string1, count1, string2, count2, ignore_case)
            #define StartTraceW(trace_id, instance_name, properties) \
                mock_StartTraceW(__FILE__, __LINE__, __func__, trace_id, instance_name, properties)
            #define ControlTraceW(trace_id, instance_name, properties, control_code) \
                mock_ControlTraceW(__FILE__, __LINE__, __func__, trace_id, instance_name, properties, control_code)
            #define EnableTraceEx2(trace_id, provider_id, control_code, level, match_any_keyword, match_all_keyword, \
                                   timeout, enable_parameters) \
                mock_EnableTraceEx2(__FILE__, __LINE__, __func__, trace_id, provider_id, control_code, level, \
                                    match_any_keyword, match_all_keyword, timeout, enable_parameters)
            #define OpenTraceW(logfile) mock_OpenTraceW(__FILE__, __LINE__, __func__, logfile)
            #define ProcessTrace(handle_array, handle_count, start_time, end_time) \
                mock_ProcessTrace(__FILE__, __LINE__, __func__, handle_array, handle_count, start_time, end_time)
            #define CloseTrace(trace_handle) mock_CloseTrace(__FILE__, __LINE__, __func__, trace_handle)
            #define ChangeServiceConfig2W(service, info_level, info) \
                mock_ChangeServiceConfig2W(__FILE__, __LINE__, __func__, service, info_level, info)
            #define StartServiceCtrlDispatcherW(service_start_table) \
                mock_StartServiceCtrlDispatcherW(__FILE__, __LINE__, __func__, service_start_table)
            #define WTSGetActiveConsoleSessionId() mock_WTSGetActiveConsoleSessionId(__FILE__, __LINE__, __func__)
            #define CreateNamedPipeW(name, open_mode, pipe_mode, max_instances, out_buffer_size, in_buffer_size, \
                                     default_timeout, security_attributes) \
                mock_CreateNamedPipeW(__FILE__, __LINE__, __func__, name, open_mode, pipe_mode, max_instances, \
                                      out_buffer_size, in_buffer_size, default_timeout, security_attributes)
            #define GetNamedPipeInfo(pipe, flags, out_buffer_size, in_buffer_size, max_instances) \
                mock_GetNamedPipeInfo(__FILE__, __LINE__, __func__, pipe, flags, out_buffer_size, in_buffer_size, \
                                      max_instances)
            #define ImpersonateNamedPipeClient(pipe) mock_ImpersonateNamedPipeClient(__FILE__, __LINE__, __func__, pipe)
            #define RevertToSelf()                   mock_RevertToSelf(__FILE__, __LINE__, __func__)
            #define SetThreadToken(thread, token)    mock_SetThreadToken(__FILE__, __LINE__, __func__, thread, token)
            #define CreateWellKnownSid(type, domain_sid, sid, sid_size) \
                mock_CreateWellKnownSid(__FILE__, __LINE__, __func__, type, domain_sid, sid, sid_size)
            #define InitializeAcl(acl, acl_size, acl_revision) \
                mock_InitializeAcl(__FILE__, __LINE__, __func__, acl, acl_size, acl_revision)
            #define AddAccessAllowedAce(acl, ace_revision, access_mask, sid) \
                mock_AddAccessAllowedAce(__FILE__, __LINE__, __func__, acl, ace_revision, access_mask, sid)
            #define SetSecurityDescriptorDacl(security_descriptor, dacl_present, dacl, dacl_defaulted) \
                mock_SetSecurityDescriptorDacl(__FILE__, __LINE__, __func__, security_descriptor, dacl_present, dacl, \
                                               dacl_defaulted)
            #define SetSecurityDescriptorControl(security_descriptor, control_bits_of_interest, control_bits_to_set) \
                mock_SetSecurityDescriptorControl(__FILE__, __LINE__, __func__, security_descriptor, \
                                                  control_bits_of_interest, control_bits_to_set)
            #define SetSecurityDescriptorOwner(security_descriptor, owner, owner_defaulted) \
                mock_SetSecurityDescriptorOwner(__FILE__, __LINE__, __func__, security_descriptor, owner, \
                                                owner_defaulted)
            #define GetSecurityDescriptorControl(security_descriptor, control, revision) \
                mock_GetSecurityDescriptorControl(__FILE__, __LINE__, __func__, security_descriptor, control, revision)
            #define GetAce(acl, ace_index, ace) mock_GetAce(__FILE__, __LINE__, __func__, acl, ace_index, ace)
            #define LocalFree(memory)           mock_LocalFree(__FILE__, __LINE__, __func__, memory)
            #define RegisterEventSourceW(unc_server_name, source_name) \
                mock_RegisterEventSourceW(__FILE__, __LINE__, __func__, unc_server_name, source_name)
            #define ReportEventW(event_log, type, category, event_id, user_sid, string_count, data_size, strings, \
                                 raw_data) \
                mock_ReportEventW(__FILE__, __LINE__, __func__, event_log, type, category, event_id, user_sid, \
                                  string_count, data_size, strings, raw_data)
            #define DeregisterEventSource(event_log) mock_DeregisterEventSource(__FILE__, __LINE__, __func__, event_log)
            #define RegCreateKeyExW(key, sub_key, reserved, class_name, options, desired, security_attributes, \
                                    result_key, disposition) \
                mock_RegCreateKeyExW(__FILE__, __LINE__, __func__, key, sub_key, reserved, class_name, options, \
                                     desired, security_attributes, result_key, disposition)
            #define RegSetValueExW(key, value_name, reserved, type, data, data_size) \
                mock_RegSetValueExW(__FILE__, __LINE__, __func__, key, value_name, reserved, type, data, data_size)
            #define RegGetValueW(key, sub_key, value_name, flags, type, data, data_size) \
                mock_RegGetValueW(__FILE__, __LINE__, __func__, key, sub_key, value_name, flags, type, data, data_size)
            #define RegCloseKey(key) mock_RegCloseKey(__FILE__, __LINE__, __func__, key)
            #define RaiseFailFastException(exception_record, context_record, flags) \
                mock_RaiseFailFastException(__FILE__, __LINE__, __func__, exception_record, context_record, flags)

        #else // _IN_OVERRIDE_HEADER_WINDOWS_H

            #include <gmock/gmock.h>

extern ULONGLONG delegate_real_GetTickCount64(const char *, const int, const char *);
extern ULONGLONG delegate_fake_GetTickCount64(const char *, const int, const char *);
extern BOOL delegate_real_QueryPerformanceFrequency(const char *, const int, const char *, LARGE_INTEGER *);
extern BOOL delegate_fake_QueryPerformanceFrequency(const char *, const int, const char *, LARGE_INTEGER *);
extern BOOL delegate_real_QueryPerformanceCounter(const char *, const int, const char *, LARGE_INTEGER *);
extern BOOL delegate_fake_QueryPerformanceCounter(const char *, const int, const char *, LARGE_INTEGER *);
extern void delegate_real_GetSystemTimeAsFileTime(const char *, const int, const char *, LPFILETIME);
extern void delegate_fake_GetSystemTimeAsFileTime(const char *, const int, const char *, LPFILETIME);
extern void delegate_real_GetSystemTimePreciseAsFileTime(const char *, const int, const char *, LPFILETIME);
extern void delegate_fake_GetSystemTimePreciseAsFileTime(const char *, const int, const char *, LPFILETIME);
extern void delegate_real_QueryUnbiasedInterruptTimePrecise(const char *, const int, const char *, PULONGLONG);
extern void delegate_fake_QueryUnbiasedInterruptTimePrecise(const char *, const int, const char *, PULONGLONG);
extern HANDLE delegate_real_GetStdHandle(const char *, const int, const char *, DWORD);
extern BOOL delegate_real_GetConsoleMode(const char *, const int, const char *, HANDLE, LPDWORD);
extern BOOL delegate_real_GetConsoleScreenBufferInfo(const char *, const int, const char *, HANDLE,
                                                     PCONSOLE_SCREEN_BUFFER_INFO);
extern BOOL delegate_real_SetConsoleMode(const char *, const int, const char *, HANDLE, DWORD);
extern DWORD delegate_real_WaitForSingleObject(const char *, const int, const char *, HANDLE, DWORD);
extern BOOL delegate_real_ReadConsoleW(const char *, const int, const char *, HANDLE, LPVOID, DWORD, LPDWORD,
                                       PCONSOLE_READCONSOLE_CONTROL);
extern BOOL delegate_real_WriteConsoleW(const char *, const int, const char *, HANDLE, const VOID *, DWORD, LPDWORD,
                                        LPVOID);
extern BOOL delegate_real_ReadFile(const char *, const int, const char *, HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);
extern BOOL delegate_real_WriteFile(const char *, const int, const char *, HANDLE, LPCVOID, DWORD, LPDWORD,
                                    LPOVERLAPPED);
extern HANDLE delegate_real_CreateFileMappingA(const char *, const int, const char *, HANDLE, LPSECURITY_ATTRIBUTES,
                                               DWORD, DWORD, DWORD, LPCSTR);
extern LPVOID delegate_real_MapViewOfFile(const char *, const int, const char *, HANDLE, DWORD, DWORD, DWORD, SIZE_T);
extern BOOL delegate_real_UnmapViewOfFile(const char *, const int, const char *, LPCVOID);
extern BOOL delegate_real_FlushViewOfFile(const char *, const int, const char *, LPCVOID, SIZE_T);
extern BOOL delegate_real_FlushFileBuffers(const char *, const int, const char *, HANDLE);
extern BOOL delegate_real_GetFileTime(const char *, const int, const char *, HANDLE, LPFILETIME, LPFILETIME,
                                      LPFILETIME);
extern BOOL delegate_real_SetFileTime(const char *, const int, const char *, HANDLE, const FILETIME *, const FILETIME *,
                                      const FILETIME *);
extern BOOL delegate_real_CloseHandle(const char *, const int, const char *, HANDLE);
extern DWORD delegate_real_GetLastError(const char *, const int, const char *);
extern DWORD delegate_real_GetModuleFileNameW(const char *, const int, const char *, HMODULE, LPWSTR, DWORD);
extern BOOL delegate_real_GetComputerNameExW(const char *, const int, const char *, COMPUTER_NAME_FORMAT, LPWSTR,
                                             LPDWORD);
extern BOOL delegate_real_GetUserPreferredUILanguages(const char *, const int, const char *, DWORD, PULONG, PZZWSTR,
                                                      PULONG);
extern int delegate_real_GetUserDefaultLocaleName(const char *, const int, const char *, LPWSTR, int);
extern BOOL delegate_real_GetExitCodeProcess(const char *, const int, const char *, HANDLE, LPDWORD);
extern BOOL delegate_real_TerminateProcess(const char *, const int, const char *, HANDLE, UINT);
extern BOOL delegate_real_InitializeProcThreadAttributeList(const char *, const int, const char *,
                                                            LPPROC_THREAD_ATTRIBUTE_LIST, DWORD, DWORD, PSIZE_T);
extern BOOL delegate_real_UpdateProcThreadAttribute(const char *, const int, const char *, LPPROC_THREAD_ATTRIBUTE_LIST,
                                                    DWORD, DWORD_PTR, PVOID, SIZE_T, PVOID, PSIZE_T);
extern void delegate_real_DeleteProcThreadAttributeList(const char *, const int, const char *,
                                                        LPPROC_THREAD_ATTRIBUTE_LIST);
extern BOOL delegate_real_CreateProcessW(const char *, const int, const char *, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES,
                                         LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW,
                                         LPPROCESS_INFORMATION);
extern HANDLE delegate_real_GetCurrentProcess(const char *, const int, const char *);
extern DWORD delegate_real_GetCurrentProcessId(const char *, const int, const char *);
extern BOOL delegate_real_DuplicateHandle(const char *, const int, const char *, HANDLE, HANDLE, HANDLE, LPHANDLE,
                                          DWORD, BOOL, DWORD);
extern HANDLE delegate_real_OpenProcess(const char *, const int, const char *, DWORD, BOOL, DWORD);
extern HANDLE delegate_real_OpenThread(const char *, const int, const char *, DWORD, BOOL, DWORD);
extern BOOL delegate_real_SetPriorityClass(const char *, const int, const char *, HANDLE, DWORD);
extern HANDLE delegate_real_CreateJobObjectW(const char *, const int, const char *, LPSECURITY_ATTRIBUTES, LPCWSTR);
extern BOOL delegate_real_AssignProcessToJobObject(const char *, const int, const char *, HANDLE, HANDLE);
extern BOOL delegate_real_TerminateJobObject(const char *, const int, const char *, HANDLE, UINT);
extern BOOL delegate_real_GenerateConsoleCtrlEvent(const char *, const int, const char *, DWORD, DWORD);
extern DWORD delegate_real_ResumeThread(const char *, const int, const char *, HANDLE);
extern BOOL delegate_real_CreatePipe(const char *, const int, const char *, PHANDLE, PHANDLE, LPSECURITY_ATTRIBUTES,
                                     DWORD);
extern UINT delegate_real_GetSystemDirectoryW(const char *, const int, const char *, LPWSTR, UINT);
extern HANDLE delegate_real_CreateEventW(const char *, const int, const char *, LPSECURITY_ATTRIBUTES, BOOL, BOOL,
                                         LPCWSTR);
extern DWORD delegate_real_WaitForMultipleObjects(const char *, const int, const char *, DWORD, const HANDLE *, BOOL,
                                                  DWORD);
extern HANDLE delegate_real_CreateWaitableTimerExW(const char *, const int, const char *, LPSECURITY_ATTRIBUTES,
                                                   LPCWSTR, DWORD, DWORD);
extern BOOL delegate_real_SetWaitableTimer(const char *, const int, const char *, HANDLE, const LARGE_INTEGER *, LONG,
                                           PTIMERAPCROUTINE, LPVOID, BOOL);
extern void delegate_real_Sleep(const char *, const int, const char *, DWORD);
extern BOOL delegate_real_SystemParametersInfoW(const char *, const int, const char *, UINT, UINT, PVOID, UINT);
extern DWORD delegate_real_GetPriorityClass(const char *, const int, const char *, HANDLE);
extern BOOL delegate_real_SetProcessInformation(const char *, const int, const char *, HANDLE,
                                                PROCESS_INFORMATION_CLASS, LPVOID, DWORD);
extern BOOL delegate_real_GetProcessInformation(const char *, const int, const char *, HANDLE,
                                                PROCESS_INFORMATION_CLASS, LPVOID, DWORD);
extern BOOL delegate_real_SetProcessPriorityBoost(const char *, const int, const char *, HANDLE, BOOL);
extern BOOL delegate_real_GetProcessPriorityBoost(const char *, const int, const char *, HANDLE, PBOOL);
extern BOOL delegate_real_SetThreadPriority(const char *, const int, const char *, HANDLE, int);
extern int delegate_real_GetThreadPriority(const char *, const int, const char *, HANDLE);
extern BOOL delegate_real_SetStdHandle(const char *, const int, const char *, DWORD, HANDLE);
extern DWORD delegate_real_GetFileType(const char *, const int, const char *, HANDLE);
extern HANDLE delegate_real_CreateFileW(const char *, const int, const char *, LPCWSTR, DWORD, DWORD,
                                        LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
extern BOOL delegate_real_GetFileInformationByHandleEx(const char *, const int, const char *, HANDLE,
                                                       FILE_INFO_BY_HANDLE_CLASS, LPVOID, DWORD);
extern BOOL delegate_real_SetFileInformationByHandle(const char *, const int, const char *, HANDLE,
                                                     FILE_INFO_BY_HANDLE_CLASS, LPVOID, DWORD);
extern BOOL delegate_real_GetFileInformationByHandle(const char *, const int, const char *, HANDLE,
                                                     LPBY_HANDLE_FILE_INFORMATION);
extern DWORD delegate_real_GetFullPathNameW(const char *, const int, const char *, LPCWSTR, DWORD, LPWSTR, LPWSTR *);
extern BOOL delegate_real_MoveFileExW(const char *, const int, const char *, LPCWSTR, LPCWSTR, DWORD);
extern BOOL delegate_real_DeleteFileW(const char *, const int, const char *, LPCWSTR);
extern BOOL delegate_real_GetFileAttributesExW(const char *, const int, const char *, LPCWSTR, GET_FILEEX_INFO_LEVELS,
                                               LPVOID);
extern BOOL delegate_real_GetDiskFreeSpaceExW(const char *, const int, const char *, LPCWSTR, PULARGE_INTEGER,
                                              PULARGE_INTEGER, PULARGE_INTEGER);
extern BOOL delegate_real_SetServiceStatus(const char *, const int, const char *, SERVICE_STATUS_HANDLE,
                                           LPSERVICE_STATUS);
extern BOOL delegate_real_SetConsoleCtrlHandler(const char *, const int, const char *, PHANDLER_ROUTINE, BOOL);
extern UINT delegate_real_GetConsoleCP(const char *, const int, const char *);
extern UINT delegate_real_GetConsoleOutputCP(const char *, const int, const char *);
extern BOOL delegate_real_SetConsoleCP(const char *, const int, const char *, UINT);
extern BOOL delegate_real_SetConsoleOutputCP(const char *, const int, const char *, UINT);
extern BOOL delegate_real_AttachConsole(const char *, const int, const char *, DWORD);
extern BOOL delegate_real_FreeConsole(const char *, const int, const char *);
extern int delegate_real_MultiByteToWideChar(const char *, const int, const char *, UINT, DWORD, LPCCH, int, LPWSTR,
                                             int);
extern int delegate_real_WideCharToMultiByte(const char *, const int, const char *, UINT, DWORD, LPCWCH, int, LPSTR,
                                             int, LPCCH, LPBOOL);
extern void delegate_real_OutputDebugStringW(const char *, const int, const char *, LPCWSTR);
extern BOOL delegate_real_SetHandleInformation(const char *, const int, const char *, HANDLE, DWORD, DWORD);
extern BOOL delegate_real_SetEvent(const char *, const int, const char *, HANDLE);
extern BOOL delegate_real_ResetEvent(const char *, const int, const char *, HANDLE);
extern BOOL delegate_real_CancelIoEx(const char *, const int, const char *, HANDLE, LPOVERLAPPED);
extern BOOL delegate_real_GetOverlappedResult(const char *, const int, const char *, HANDLE, LPOVERLAPPED, LPDWORD,
                                              BOOL);
extern BOOL delegate_real_GetTokenInformation(const char *, const int, const char *, HANDLE, TOKEN_INFORMATION_CLASS,
                                              LPVOID, DWORD, PDWORD);
extern BOOL delegate_real_OpenProcessToken(const char *, const int, const char *, HANDLE, DWORD, PHANDLE);
extern BOOL delegate_real_OpenThreadToken(const char *, const int, const char *, HANDLE, DWORD, BOOL, PHANDLE);
extern BOOL delegate_real_DuplicateTokenEx(const char *, const int, const char *, HANDLE, DWORD, LPSECURITY_ATTRIBUTES,
                                           SECURITY_IMPERSONATION_LEVEL, TOKEN_TYPE, PHANDLE);
extern BOOL delegate_real_SetTokenInformation(const char *, const int, const char *, HANDLE, TOKEN_INFORMATION_CLASS,
                                              LPVOID, DWORD);
extern BOOL delegate_real_LookupAccountNameW(const char *, const int, const char *, LPCWSTR, LPCWSTR, PSID, LPDWORD,
                                             LPWSTR, LPDWORD, PSID_NAME_USE);
extern BOOL delegate_real_LookupAccountSidW(const char *, const int, const char *, LPCWSTR, PSID, LPWSTR, LPDWORD,
                                            LPWSTR, LPDWORD, PSID_NAME_USE);
extern BOOL delegate_real_LogonUserW(const char *, const int, const char *, LPCWSTR, LPCWSTR, LPCWSTR, DWORD, DWORD,
                                     PHANDLE);
extern BOOL delegate_real_CreateProcessAsUserW(const char *, const int, const char *, HANDLE, LPCWSTR, LPWSTR,
                                               LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID,
                                               LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION);
extern BOOL delegate_real_CreateProcessWithTokenW(const char *, const int, const char *, HANDLE, DWORD, LPCWSTR, LPWSTR,
                                                  DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION);
extern BOOL delegate_real_CreateProcessWithLogonW(const char *, const int, const char *, LPCWSTR, LPCWSTR, LPCWSTR,
                                                  DWORD, LPCWSTR, LPWSTR, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW,
                                                  LPPROCESS_INFORMATION);
extern BOOL delegate_real_AllocateLocallyUniqueId(const char *, const int, const char *, PLUID);
extern BOOL delegate_real_ProcessIdToSessionId(const char *, const int, const char *, DWORD, DWORD *);
extern BOOL delegate_real_GetNamedPipeClientProcessId(const char *, const int, const char *, HANDLE, PULONG);
extern BOOL delegate_real_GetNamedPipeServerProcessId(const char *, const int, const char *, HANDLE, PULONG);
extern BOOL delegate_real_GetQueuedCompletionStatus(const char *, const int, const char *, HANDLE, LPDWORD, PULONG_PTR,
                                                    LPOVERLAPPED *, DWORD);
extern BOOL delegate_real_PostQueuedCompletionStatus(const char *, const int, const char *, HANDLE, DWORD, ULONG_PTR,
                                                     LPOVERLAPPED);
extern BOOL delegate_real_ConnectNamedPipe(const char *, const int, const char *, HANDLE, LPOVERLAPPED);
extern BOOL delegate_real_DisconnectNamedPipe(const char *, const int, const char *, HANDLE);
extern DWORD delegate_real_GetTempPathW(const char *, const int, const char *, DWORD, LPWSTR);
extern UINT delegate_real_GetTempFileNameW(const char *, const int, const char *, LPCWSTR, LPCWSTR, UINT, LPWSTR);
extern HMODULE delegate_real_GetModuleHandleW(const char *, const int, const char *, LPCWSTR);
extern FARPROC delegate_real_GetProcAddress(const char *, const int, const char *, HMODULE, LPCSTR);
extern int delegate_real_CompareStringOrdinal(const char *, const int, const char *, LPCWCH, int, LPCWCH, int, BOOL);
extern ULONG delegate_real_StartTraceW(const char *, const int, const char *, CONTROLTRACE_ID *, LPCWSTR,
                                       PEVENT_TRACE_PROPERTIES);
extern ULONG delegate_real_ControlTraceW(const char *, const int, const char *, CONTROLTRACE_ID, LPCWSTR,
                                         PEVENT_TRACE_PROPERTIES, ULONG);
extern ULONG delegate_real_EnableTraceEx2(const char *, const int, const char *, CONTROLTRACE_ID, LPCGUID, ULONG, UCHAR,
                                          ULONGLONG, ULONGLONG, ULONG, PENABLE_TRACE_PARAMETERS);
extern PROCESSTRACE_HANDLE delegate_real_OpenTraceW(const char *, const int, const char *, PEVENT_TRACE_LOGFILEW);
extern ULONG delegate_real_ProcessTrace(const char *, const int, const char *, PROCESSTRACE_HANDLE *, ULONG, LPFILETIME,
                                        LPFILETIME);
extern ULONG delegate_real_CloseTrace(const char *, const int, const char *, PROCESSTRACE_HANDLE);
extern BOOL delegate_real_ChangeServiceConfig2W(const char *, const int, const char *, SC_HANDLE, DWORD, LPVOID);
extern BOOL delegate_real_StartServiceCtrlDispatcherW(const char *, const int, const char *,
                                                      const SERVICE_TABLE_ENTRYW *);
extern DWORD delegate_real_WTSGetActiveConsoleSessionId(const char *, const int, const char *);
extern HANDLE delegate_real_CreateNamedPipeW(const char *, const int, const char *, LPCWSTR, DWORD, DWORD, DWORD, DWORD,
                                             DWORD, DWORD, LPSECURITY_ATTRIBUTES);
extern BOOL delegate_real_GetNamedPipeInfo(const char *, const int, const char *, HANDLE, LPDWORD, LPDWORD, LPDWORD,
                                           LPDWORD);
extern BOOL delegate_real_ImpersonateNamedPipeClient(const char *, const int, const char *, HANDLE);
extern BOOL delegate_real_RevertToSelf(const char *, const int, const char *);
extern BOOL delegate_real_SetThreadToken(const char *, const int, const char *, PHANDLE, HANDLE);
extern BOOL delegate_real_CreateWellKnownSid(const char *, const int, const char *, WELL_KNOWN_SID_TYPE, PSID, PSID,
                                             LPDWORD);
extern BOOL delegate_real_InitializeAcl(const char *, const int, const char *, PACL, DWORD, DWORD);
extern BOOL delegate_real_AddAccessAllowedAce(const char *, const int, const char *, PACL, DWORD, DWORD, PSID);
extern BOOL delegate_real_SetSecurityDescriptorDacl(const char *, const int, const char *, PSECURITY_DESCRIPTOR, BOOL,
                                                    PACL, BOOL);
extern BOOL delegate_real_SetSecurityDescriptorControl(const char *, const int, const char *, PSECURITY_DESCRIPTOR,
                                                       SECURITY_DESCRIPTOR_CONTROL, SECURITY_DESCRIPTOR_CONTROL);
extern BOOL delegate_real_SetSecurityDescriptorOwner(const char *, const int, const char *, PSECURITY_DESCRIPTOR, PSID,
                                                     BOOL);
extern BOOL delegate_real_GetSecurityDescriptorControl(const char *, const int, const char *, PSECURITY_DESCRIPTOR,
                                                       PSECURITY_DESCRIPTOR_CONTROL, LPDWORD);
extern BOOL delegate_real_GetAce(const char *, const int, const char *, PACL, DWORD, LPVOID *);
extern HLOCAL delegate_real_LocalFree(const char *, const int, const char *, HLOCAL);
extern HANDLE delegate_real_RegisterEventSourceW(const char *, const int, const char *, LPCWSTR, LPCWSTR);
extern BOOL delegate_real_ReportEventW(const char *, const int, const char *, HANDLE, WORD, WORD, DWORD, PSID, WORD,
                                       DWORD, LPCWSTR *, LPVOID);
extern BOOL delegate_real_DeregisterEventSource(const char *, const int, const char *, HANDLE);
extern LSTATUS delegate_real_RegCreateKeyExW(const char *, const int, const char *, HKEY, LPCWSTR, DWORD, LPWSTR, DWORD,
                                             REGSAM, const LPSECURITY_ATTRIBUTES, PHKEY, LPDWORD);
extern LSTATUS delegate_real_RegSetValueExW(const char *, const int, const char *, HKEY, LPCWSTR, DWORD, DWORD,
                                            const BYTE *, DWORD);
extern LSTATUS delegate_real_RegGetValueW(const char *, const int, const char *, HKEY, LPCWSTR, LPCWSTR, DWORD, LPDWORD,
                                          PVOID, LPDWORD);
extern LSTATUS delegate_real_RegCloseKey(const char *, const int, const char *, HKEY);
extern void delegate_real_RaiseFailFastException(const char *, const int, const char *, PEXCEPTION_RECORD, PCONTEXT,
                                                 DWORD);

class Mock_windows
{
  public:
    MOCK_METHOD(ULONGLONG, GetTickCount64, (const char *, const int, const char *));
    MOCK_METHOD(BOOL, QueryPerformanceFrequency, (const char *, const int, const char *, LARGE_INTEGER *));
    MOCK_METHOD(BOOL, QueryPerformanceCounter, (const char *, const int, const char *, LARGE_INTEGER *));
    MOCK_METHOD(void, GetSystemTimeAsFileTime, (const char *, const int, const char *, LPFILETIME));
    MOCK_METHOD(void, GetSystemTimePreciseAsFileTime, (const char *, const int, const char *, LPFILETIME));
    MOCK_METHOD(void, QueryUnbiasedInterruptTimePrecise, (const char *, const int, const char *, PULONGLONG));
    MOCK_METHOD(HANDLE, GetStdHandle, (const char *, const int, const char *, DWORD));
    MOCK_METHOD(BOOL, GetConsoleMode, (const char *, const int, const char *, HANDLE, LPDWORD));
    MOCK_METHOD(BOOL, GetConsoleScreenBufferInfo,
                (const char *, const int, const char *, HANDLE, PCONSOLE_SCREEN_BUFFER_INFO));
    MOCK_METHOD(BOOL, SetConsoleMode, (const char *, const int, const char *, HANDLE, DWORD));
    MOCK_METHOD(DWORD, WaitForSingleObject, (const char *, const int, const char *, HANDLE, DWORD));
    MOCK_METHOD(BOOL, ReadConsoleW,
                (const char *, const int, const char *, HANDLE, LPVOID, DWORD, LPDWORD, PCONSOLE_READCONSOLE_CONTROL));
    MOCK_METHOD(BOOL, WriteConsoleW,
                (const char *, const int, const char *, HANDLE, const VOID *, DWORD, LPDWORD, LPVOID));
    MOCK_METHOD(BOOL, ReadFile, (const char *, const int, const char *, HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED));
    MOCK_METHOD(BOOL, WriteFile,
                (const char *, const int, const char *, HANDLE, LPCVOID, DWORD, LPDWORD, LPOVERLAPPED));
    MOCK_METHOD(HANDLE, CreateFileMappingA,
                (const char *, const int, const char *, HANDLE, LPSECURITY_ATTRIBUTES, DWORD, DWORD, DWORD, LPCSTR));
    MOCK_METHOD(LPVOID, MapViewOfFile, (const char *, const int, const char *, HANDLE, DWORD, DWORD, DWORD, SIZE_T));
    MOCK_METHOD(BOOL, UnmapViewOfFile, (const char *, const int, const char *, LPCVOID));
    MOCK_METHOD(BOOL, FlushViewOfFile, (const char *, const int, const char *, LPCVOID, SIZE_T));
    MOCK_METHOD(BOOL, FlushFileBuffers, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(BOOL, GetFileTime, (const char *, const int, const char *, HANDLE, LPFILETIME, LPFILETIME, LPFILETIME));
    MOCK_METHOD(BOOL, SetFileTime,
                (const char *, const int, const char *, HANDLE, const FILETIME *, const FILETIME *, const FILETIME *));
    MOCK_METHOD(BOOL, CloseHandle, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(DWORD, GetLastError, (const char *, const int, const char *));
    MOCK_METHOD(DWORD, GetModuleFileNameW, (const char *, const int, const char *, HMODULE, LPWSTR, DWORD));
    MOCK_METHOD(BOOL, GetComputerNameExW,
                (const char *, const int, const char *, COMPUTER_NAME_FORMAT, LPWSTR, LPDWORD));
    MOCK_METHOD(BOOL, GetUserPreferredUILanguages,
                (const char *, const int, const char *, DWORD, PULONG, PZZWSTR, PULONG));
    MOCK_METHOD(int, GetUserDefaultLocaleName, (const char *, const int, const char *, LPWSTR, int));
    MOCK_METHOD(BOOL, GetExitCodeProcess, (const char *, const int, const char *, HANDLE, LPDWORD));
    MOCK_METHOD(BOOL, TerminateProcess, (const char *, const int, const char *, HANDLE, UINT));
    MOCK_METHOD(BOOL, InitializeProcThreadAttributeList,
                (const char *, const int, const char *, LPPROC_THREAD_ATTRIBUTE_LIST, DWORD, DWORD, PSIZE_T));
    MOCK_METHOD(BOOL, UpdateProcThreadAttribute,
                (const char *, const int, const char *, LPPROC_THREAD_ATTRIBUTE_LIST, DWORD, DWORD_PTR, PVOID, SIZE_T,
                 PVOID, PSIZE_T));
    MOCK_METHOD(void, DeleteProcThreadAttributeList,
                (const char *, const int, const char *, LPPROC_THREAD_ATTRIBUTE_LIST));
    MOCK_METHOD(BOOL, CreateProcessW,
                (const char *, const int, const char *, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
                 BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION));
    MOCK_METHOD(HANDLE, GetCurrentProcess, (const char *, const int, const char *));
    MOCK_METHOD(DWORD, GetCurrentProcessId, (const char *, const int, const char *));
    MOCK_METHOD(BOOL, DuplicateHandle,
                (const char *, const int, const char *, HANDLE, HANDLE, HANDLE, LPHANDLE, DWORD, BOOL, DWORD));
    MOCK_METHOD(HANDLE, OpenProcess, (const char *, const int, const char *, DWORD, BOOL, DWORD));
    MOCK_METHOD(HANDLE, OpenThread, (const char *, const int, const char *, DWORD, BOOL, DWORD));
    MOCK_METHOD(BOOL, SetPriorityClass, (const char *, const int, const char *, HANDLE, DWORD));
    MOCK_METHOD(HANDLE, CreateJobObjectW, (const char *, const int, const char *, LPSECURITY_ATTRIBUTES, LPCWSTR));
    MOCK_METHOD(BOOL, AssignProcessToJobObject, (const char *, const int, const char *, HANDLE, HANDLE));
    MOCK_METHOD(BOOL, TerminateJobObject, (const char *, const int, const char *, HANDLE, UINT));
    MOCK_METHOD(BOOL, GenerateConsoleCtrlEvent, (const char *, const int, const char *, DWORD, DWORD));
    MOCK_METHOD(DWORD, ResumeThread, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(BOOL, CreatePipe,
                (const char *, const int, const char *, PHANDLE, PHANDLE, LPSECURITY_ATTRIBUTES, DWORD));
    MOCK_METHOD(UINT, GetSystemDirectoryW, (const char *, const int, const char *, LPWSTR, UINT));
    MOCK_METHOD(HANDLE, CreateEventW,
                (const char *, const int, const char *, LPSECURITY_ATTRIBUTES, BOOL, BOOL, LPCWSTR));
    MOCK_METHOD(DWORD, WaitForMultipleObjects,
                (const char *, const int, const char *, DWORD, const HANDLE *, BOOL, DWORD));
    MOCK_METHOD(HANDLE, CreateWaitableTimerExW,
                (const char *, const int, const char *, LPSECURITY_ATTRIBUTES, LPCWSTR, DWORD, DWORD));
    MOCK_METHOD(BOOL, SetWaitableTimer,
                (const char *, const int, const char *, HANDLE, const LARGE_INTEGER *, LONG, PTIMERAPCROUTINE, LPVOID,
                 BOOL));
    MOCK_METHOD(void, Sleep, (const char *, const int, const char *, DWORD));
    MOCK_METHOD(BOOL, SystemParametersInfoW, (const char *, const int, const char *, UINT, UINT, PVOID, UINT));
    MOCK_METHOD(DWORD, GetPriorityClass, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(BOOL, SetProcessInformation,
                (const char *, const int, const char *, HANDLE, PROCESS_INFORMATION_CLASS, LPVOID, DWORD));
    MOCK_METHOD(BOOL, GetProcessInformation,
                (const char *, const int, const char *, HANDLE, PROCESS_INFORMATION_CLASS, LPVOID, DWORD));
    MOCK_METHOD(BOOL, SetProcessPriorityBoost, (const char *, const int, const char *, HANDLE, BOOL));
    MOCK_METHOD(BOOL, GetProcessPriorityBoost, (const char *, const int, const char *, HANDLE, PBOOL));
    MOCK_METHOD(BOOL, SetThreadPriority, (const char *, const int, const char *, HANDLE, int));
    MOCK_METHOD(int, GetThreadPriority, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(BOOL, SetStdHandle, (const char *, const int, const char *, DWORD, HANDLE));
    MOCK_METHOD(DWORD, GetFileType, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(HANDLE, CreateFileW,
                (const char *, const int, const char *, LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD,
                 HANDLE));
    MOCK_METHOD(BOOL, GetFileInformationByHandleEx,
                (const char *, const int, const char *, HANDLE, FILE_INFO_BY_HANDLE_CLASS, LPVOID, DWORD));
    MOCK_METHOD(BOOL, SetFileInformationByHandle,
                (const char *, const int, const char *, HANDLE, FILE_INFO_BY_HANDLE_CLASS, LPVOID, DWORD));
    MOCK_METHOD(BOOL, GetFileInformationByHandle,
                (const char *, const int, const char *, HANDLE, LPBY_HANDLE_FILE_INFORMATION));
    MOCK_METHOD(DWORD, GetFullPathNameW, (const char *, const int, const char *, LPCWSTR, DWORD, LPWSTR, LPWSTR *));
    MOCK_METHOD(BOOL, MoveFileExW, (const char *, const int, const char *, LPCWSTR, LPCWSTR, DWORD));
    MOCK_METHOD(BOOL, DeleteFileW, (const char *, const int, const char *, LPCWSTR));
    MOCK_METHOD(BOOL, GetFileAttributesExW,
                (const char *, const int, const char *, LPCWSTR, GET_FILEEX_INFO_LEVELS, LPVOID));
    MOCK_METHOD(BOOL, GetDiskFreeSpaceExW,
                (const char *, const int, const char *, LPCWSTR, PULARGE_INTEGER, PULARGE_INTEGER, PULARGE_INTEGER));
    MOCK_METHOD(BOOL, SetServiceStatus,
                (const char *, const int, const char *, SERVICE_STATUS_HANDLE, LPSERVICE_STATUS));
    MOCK_METHOD(BOOL, SetConsoleCtrlHandler, (const char *, const int, const char *, PHANDLER_ROUTINE, BOOL));
    MOCK_METHOD(UINT, GetConsoleCP, (const char *, const int, const char *));
    MOCK_METHOD(UINT, GetConsoleOutputCP, (const char *, const int, const char *));
    MOCK_METHOD(BOOL, SetConsoleCP, (const char *, const int, const char *, UINT));
    MOCK_METHOD(BOOL, SetConsoleOutputCP, (const char *, const int, const char *, UINT));
    MOCK_METHOD(BOOL, AttachConsole, (const char *, const int, const char *, DWORD));
    MOCK_METHOD(BOOL, FreeConsole, (const char *, const int, const char *));
    MOCK_METHOD(int, MultiByteToWideChar,
                (const char *, const int, const char *, UINT, DWORD, LPCCH, int, LPWSTR, int));
    MOCK_METHOD(int, WideCharToMultiByte,
                (const char *, const int, const char *, UINT, DWORD, LPCWCH, int, LPSTR, int, LPCCH, LPBOOL));
    MOCK_METHOD(void, OutputDebugStringW, (const char *, const int, const char *, LPCWSTR));
    MOCK_METHOD(BOOL, SetHandleInformation, (const char *, const int, const char *, HANDLE, DWORD, DWORD));
    MOCK_METHOD(BOOL, SetEvent, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(BOOL, ResetEvent, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(BOOL, CancelIoEx, (const char *, const int, const char *, HANDLE, LPOVERLAPPED));
    MOCK_METHOD(BOOL, GetOverlappedResult,
                (const char *, const int, const char *, HANDLE, LPOVERLAPPED, LPDWORD, BOOL));
    MOCK_METHOD(BOOL, GetTokenInformation,
                (const char *, const int, const char *, HANDLE, TOKEN_INFORMATION_CLASS, LPVOID, DWORD, PDWORD));
    MOCK_METHOD(BOOL, OpenProcessToken, (const char *, const int, const char *, HANDLE, DWORD, PHANDLE));
    MOCK_METHOD(BOOL, OpenThreadToken, (const char *, const int, const char *, HANDLE, DWORD, BOOL, PHANDLE));
    MOCK_METHOD(BOOL, DuplicateTokenEx,
                (const char *, const int, const char *, HANDLE, DWORD, LPSECURITY_ATTRIBUTES,
                 SECURITY_IMPERSONATION_LEVEL, TOKEN_TYPE, PHANDLE));
    MOCK_METHOD(BOOL, SetTokenInformation,
                (const char *, const int, const char *, HANDLE, TOKEN_INFORMATION_CLASS, LPVOID, DWORD));
    MOCK_METHOD(BOOL, LookupAccountNameW,
                (const char *, const int, const char *, LPCWSTR, LPCWSTR, PSID, LPDWORD, LPWSTR, LPDWORD,
                 PSID_NAME_USE));
    MOCK_METHOD(BOOL, LookupAccountSidW,
                (const char *, const int, const char *, LPCWSTR, PSID, LPWSTR, LPDWORD, LPWSTR, LPDWORD,
                 PSID_NAME_USE));
    MOCK_METHOD(BOOL, LogonUserW,
                (const char *, const int, const char *, LPCWSTR, LPCWSTR, LPCWSTR, DWORD, DWORD, PHANDLE));
    MOCK_METHOD(BOOL, CreateProcessAsUserW,
                (const char *, const int, const char *, HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES,
                 LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION));
    MOCK_METHOD(BOOL, CreateProcessWithTokenW,
                (const char *, const int, const char *, HANDLE, DWORD, LPCWSTR, LPWSTR, DWORD, LPVOID, LPCWSTR,
                 LPSTARTUPINFOW, LPPROCESS_INFORMATION));
    MOCK_METHOD(BOOL, CreateProcessWithLogonW,
                (const char *, const int, const char *, LPCWSTR, LPCWSTR, LPCWSTR, DWORD, LPCWSTR, LPWSTR, DWORD,
                 LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION));
    MOCK_METHOD(BOOL, AllocateLocallyUniqueId, (const char *, const int, const char *, PLUID));
    MOCK_METHOD(BOOL, ProcessIdToSessionId, (const char *, const int, const char *, DWORD, DWORD *));
    MOCK_METHOD(BOOL, GetNamedPipeClientProcessId, (const char *, const int, const char *, HANDLE, PULONG));
    MOCK_METHOD(BOOL, GetNamedPipeServerProcessId, (const char *, const int, const char *, HANDLE, PULONG));
    MOCK_METHOD(BOOL, GetQueuedCompletionStatus,
                (const char *, const int, const char *, HANDLE, LPDWORD, PULONG_PTR, LPOVERLAPPED *, DWORD));
    MOCK_METHOD(BOOL, PostQueuedCompletionStatus,
                (const char *, const int, const char *, HANDLE, DWORD, ULONG_PTR, LPOVERLAPPED));
    MOCK_METHOD(BOOL, ConnectNamedPipe, (const char *, const int, const char *, HANDLE, LPOVERLAPPED));
    MOCK_METHOD(BOOL, DisconnectNamedPipe, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(DWORD, GetTempPathW, (const char *, const int, const char *, DWORD, LPWSTR));
    MOCK_METHOD(UINT, GetTempFileNameW, (const char *, const int, const char *, LPCWSTR, LPCWSTR, UINT, LPWSTR));
    MOCK_METHOD(HMODULE, GetModuleHandleW, (const char *, const int, const char *, LPCWSTR));
    MOCK_METHOD(FARPROC, GetProcAddress, (const char *, const int, const char *, HMODULE, LPCSTR));
    MOCK_METHOD(int, CompareStringOrdinal, (const char *, const int, const char *, LPCWCH, int, LPCWCH, int, BOOL));
    MOCK_METHOD(ULONG, StartTraceW,
                (const char *, const int, const char *, CONTROLTRACE_ID *, LPCWSTR, PEVENT_TRACE_PROPERTIES));
    MOCK_METHOD(ULONG, ControlTraceW,
                (const char *, const int, const char *, CONTROLTRACE_ID, LPCWSTR, PEVENT_TRACE_PROPERTIES, ULONG));
    MOCK_METHOD(ULONG, EnableTraceEx2,
                (const char *, const int, const char *, CONTROLTRACE_ID, LPCGUID, ULONG, UCHAR, ULONGLONG, ULONGLONG,
                 ULONG, PENABLE_TRACE_PARAMETERS));
    MOCK_METHOD(PROCESSTRACE_HANDLE, OpenTraceW, (const char *, const int, const char *, PEVENT_TRACE_LOGFILEW));
    MOCK_METHOD(ULONG, ProcessTrace,
                (const char *, const int, const char *, PROCESSTRACE_HANDLE *, ULONG, LPFILETIME, LPFILETIME));
    MOCK_METHOD(ULONG, CloseTrace, (const char *, const int, const char *, PROCESSTRACE_HANDLE));
    MOCK_METHOD(BOOL, ChangeServiceConfig2W, (const char *, const int, const char *, SC_HANDLE, DWORD, LPVOID));
    MOCK_METHOD(BOOL, StartServiceCtrlDispatcherW,
                (const char *, const int, const char *, const SERVICE_TABLE_ENTRYW *));
    MOCK_METHOD(DWORD, WTSGetActiveConsoleSessionId, (const char *, const int, const char *));
    MOCK_METHOD(HANDLE, CreateNamedPipeW,
                (const char *, const int, const char *, LPCWSTR, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD,
                 LPSECURITY_ATTRIBUTES));
    MOCK_METHOD(BOOL, GetNamedPipeInfo,
                (const char *, const int, const char *, HANDLE, LPDWORD, LPDWORD, LPDWORD, LPDWORD));
    MOCK_METHOD(BOOL, ImpersonateNamedPipeClient, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(BOOL, RevertToSelf, (const char *, const int, const char *));
    MOCK_METHOD(BOOL, SetThreadToken, (const char *, const int, const char *, PHANDLE, HANDLE));
    MOCK_METHOD(BOOL, CreateWellKnownSid,
                (const char *, const int, const char *, WELL_KNOWN_SID_TYPE, PSID, PSID, LPDWORD));
    MOCK_METHOD(BOOL, InitializeAcl, (const char *, const int, const char *, PACL, DWORD, DWORD));
    MOCK_METHOD(BOOL, AddAccessAllowedAce, (const char *, const int, const char *, PACL, DWORD, DWORD, PSID));
    MOCK_METHOD(BOOL, SetSecurityDescriptorDacl,
                (const char *, const int, const char *, PSECURITY_DESCRIPTOR, BOOL, PACL, BOOL));
    MOCK_METHOD(BOOL, SetSecurityDescriptorControl,
                (const char *, const int, const char *, PSECURITY_DESCRIPTOR, SECURITY_DESCRIPTOR_CONTROL,
                 SECURITY_DESCRIPTOR_CONTROL));
    MOCK_METHOD(BOOL, SetSecurityDescriptorOwner,
                (const char *, const int, const char *, PSECURITY_DESCRIPTOR, PSID, BOOL));
    MOCK_METHOD(BOOL, GetSecurityDescriptorControl,
                (const char *, const int, const char *, PSECURITY_DESCRIPTOR, PSECURITY_DESCRIPTOR_CONTROL, LPDWORD));
    MOCK_METHOD(BOOL, GetAce, (const char *, const int, const char *, PACL, DWORD, LPVOID *));
    MOCK_METHOD(HLOCAL, LocalFree, (const char *, const int, const char *, HLOCAL));
    MOCK_METHOD(HANDLE, RegisterEventSourceW, (const char *, const int, const char *, LPCWSTR, LPCWSTR));
    MOCK_METHOD(BOOL, ReportEventW,
                (const char *, const int, const char *, HANDLE, WORD, WORD, DWORD, PSID, WORD, DWORD, LPCWSTR *,
                 LPVOID));
    MOCK_METHOD(BOOL, DeregisterEventSource, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(LSTATUS, RegCreateKeyExW,
                (const char *, const int, const char *, HKEY, LPCWSTR, DWORD, LPWSTR, DWORD, REGSAM,
                 const LPSECURITY_ATTRIBUTES, PHKEY, LPDWORD));
    MOCK_METHOD(LSTATUS, RegSetValueExW,
                (const char *, const int, const char *, HKEY, LPCWSTR, DWORD, DWORD, const BYTE *, DWORD));
    MOCK_METHOD(LSTATUS, RegGetValueW,
                (const char *, const int, const char *, HKEY, LPCWSTR, LPCWSTR, DWORD, LPDWORD, PVOID, LPDWORD));
    MOCK_METHOD(LSTATUS, RegCloseKey, (const char *, const int, const char *, HKEY));
    MOCK_METHOD(void, RaiseFailFastException,
                (const char *, const int, const char *, PEXCEPTION_RECORD, PCONTEXT, DWORD));

    void switch_to_real_time();
    void switch_to_mock_time();

    Mock_windows();
    virtual ~Mock_windows();
};

extern Mock_windows *_mock_windows;

        #endif // _IN_OVERRIDE_HEADER_WINDOWS_H

    #endif // _MOCK_WINDOWS_H

#endif // _WIN32
