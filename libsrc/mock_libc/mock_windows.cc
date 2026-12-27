#include <mock_instance.h>
#ifdef _WIN32

    #include <mock_windows.h>

using namespace testing;

Mock_windows *_mock_windows = nullptr;

Mock_windows::Mock_windows()
{
    switch_to_real_time();

    ON_CALL(*this, GetStdHandle(_, _, _, _)).WillByDefault(Invoke(delegate_real_GetStdHandle));
    ON_CALL(*this, GetConsoleMode(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetConsoleMode));
    ON_CALL(*this, GetConsoleScreenBufferInfo(_, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetConsoleScreenBufferInfo));
    ON_CALL(*this, SetConsoleMode(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetConsoleMode));
    ON_CALL(*this, WaitForSingleObject(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_WaitForSingleObject));
    ON_CALL(*this, ReadConsoleW(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_ReadConsoleW));
    ON_CALL(*this, WriteConsoleW(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_WriteConsoleW));
    ON_CALL(*this, ReadFile(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_ReadFile));
    ON_CALL(*this, WriteFile(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_WriteFile));
    ON_CALL(*this, CreateFileMappingA(_, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CreateFileMappingA));
    ON_CALL(*this, MapViewOfFile(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_MapViewOfFile));
    ON_CALL(*this, UnmapViewOfFile(_, _, _, _)).WillByDefault(Invoke(delegate_real_UnmapViewOfFile));
    ON_CALL(*this, FlushViewOfFile(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_FlushViewOfFile));
    ON_CALL(*this, FlushFileBuffers(_, _, _, _)).WillByDefault(Invoke(delegate_real_FlushFileBuffers));
    ON_CALL(*this, GetFileTime(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetFileTime));
    ON_CALL(*this, SetFileTime(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetFileTime));
    ON_CALL(*this, CloseHandle(_, _, _, _)).WillByDefault(Invoke(delegate_real_CloseHandle));
    ON_CALL(*this, GetLastError(_, _, _)).WillByDefault(Invoke(delegate_real_GetLastError));
    ON_CALL(*this, GetModuleFileNameW(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetModuleFileNameW));
    ON_CALL(*this, GetComputerNameExW(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetComputerNameExW));
    ON_CALL(*this, GetUserPreferredUILanguages(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetUserPreferredUILanguages));
    ON_CALL(*this, GetUserDefaultLocaleName(_, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetUserDefaultLocaleName));
    ON_CALL(*this, GetExitCodeProcess(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetExitCodeProcess));
    ON_CALL(*this, TerminateProcess(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_TerminateProcess));
    ON_CALL(*this, InitializeProcThreadAttributeList(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_InitializeProcThreadAttributeList));
    ON_CALL(*this, UpdateProcThreadAttribute(_, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_UpdateProcThreadAttribute));
    ON_CALL(*this, DeleteProcThreadAttributeList(_, _, _, _))
        .WillByDefault(Invoke(delegate_real_DeleteProcThreadAttributeList));
    ON_CALL(*this, CreateProcessW(_, _, _, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CreateProcessW));
    ON_CALL(*this, GetCurrentProcess(_, _, _)).WillByDefault(Invoke(delegate_real_GetCurrentProcess));
    ON_CALL(*this, GetCurrentProcessId(_, _, _)).WillByDefault(Invoke(delegate_real_GetCurrentProcessId));
    ON_CALL(*this, DuplicateHandle(_, _, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_DuplicateHandle));
    ON_CALL(*this, OpenProcess(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_OpenProcess));
    ON_CALL(*this, OpenThread(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_OpenThread));
    ON_CALL(*this, SetPriorityClass(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetPriorityClass));
    ON_CALL(*this, CreateJobObjectW(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_CreateJobObjectW));
    ON_CALL(*this, AssignProcessToJobObject(_, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_AssignProcessToJobObject));
    ON_CALL(*this, TerminateJobObject(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_TerminateJobObject));
    ON_CALL(*this, GenerateConsoleCtrlEvent(_, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GenerateConsoleCtrlEvent));
    ON_CALL(*this, ResumeThread(_, _, _, _)).WillByDefault(Invoke(delegate_real_ResumeThread));
    ON_CALL(*this, CreatePipe(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_CreatePipe));
    ON_CALL(*this, GetSystemDirectoryW(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetSystemDirectoryW));
    ON_CALL(*this, CreateEventW(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_CreateEventW));
    ON_CALL(*this, WaitForMultipleObjects(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_WaitForMultipleObjects));
    ON_CALL(*this, CreateWaitableTimerExW(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CreateWaitableTimerExW));
    ON_CALL(*this, SetWaitableTimer(_, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetWaitableTimer));
    ON_CALL(*this, Sleep(_, _, _, _)).WillByDefault(Invoke(delegate_real_Sleep));
    ON_CALL(*this, SystemParametersInfoW(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_SystemParametersInfoW));
    ON_CALL(*this, GetPriorityClass(_, _, _, _)).WillByDefault(Invoke(delegate_real_GetPriorityClass));
    ON_CALL(*this, SetProcessInformation(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_SetProcessInformation));
    ON_CALL(*this, GetProcessInformation(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetProcessInformation));
    ON_CALL(*this, SetProcessPriorityBoost(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetProcessPriorityBoost));
    ON_CALL(*this, GetProcessPriorityBoost(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetProcessPriorityBoost));
    ON_CALL(*this, SetThreadPriority(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetThreadPriority));
    ON_CALL(*this, GetThreadPriority(_, _, _, _)).WillByDefault(Invoke(delegate_real_GetThreadPriority));
    ON_CALL(*this, SetStdHandle(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetStdHandle));
    ON_CALL(*this, GetFileType(_, _, _, _)).WillByDefault(Invoke(delegate_real_GetFileType));
    ON_CALL(*this, CreateFileW(_, _, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_CreateFileW));
    ON_CALL(*this, GetFileInformationByHandleEx(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetFileInformationByHandleEx));
    ON_CALL(*this, SetFileInformationByHandle(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_SetFileInformationByHandle));
    ON_CALL(*this, GetFileInformationByHandle(_, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetFileInformationByHandle));
    ON_CALL(*this, GetFullPathNameW(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetFullPathNameW));
    ON_CALL(*this, MoveFileExW(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_MoveFileExW));
    ON_CALL(*this, DeleteFileW(_, _, _, _)).WillByDefault(Invoke(delegate_real_DeleteFileW));
    ON_CALL(*this, GetFileAttributesExW(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetFileAttributesExW));
    ON_CALL(*this, GetDiskFreeSpaceExW(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetDiskFreeSpaceExW));
    ON_CALL(*this, SetServiceStatus(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetServiceStatus));
    ON_CALL(*this, SetConsoleCtrlHandler(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetConsoleCtrlHandler));
    ON_CALL(*this, GetConsoleCP(_, _, _)).WillByDefault(Invoke(delegate_real_GetConsoleCP));
    ON_CALL(*this, GetConsoleOutputCP(_, _, _)).WillByDefault(Invoke(delegate_real_GetConsoleOutputCP));
    ON_CALL(*this, SetConsoleCP(_, _, _, _)).WillByDefault(Invoke(delegate_real_SetConsoleCP));
    ON_CALL(*this, SetConsoleOutputCP(_, _, _, _)).WillByDefault(Invoke(delegate_real_SetConsoleOutputCP));
    ON_CALL(*this, AttachConsole(_, _, _, _)).WillByDefault(Invoke(delegate_real_AttachConsole));
    ON_CALL(*this, FreeConsole(_, _, _)).WillByDefault(Invoke(delegate_real_FreeConsole));
    ON_CALL(*this, MultiByteToWideChar(_, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_MultiByteToWideChar));
    ON_CALL(*this, WideCharToMultiByte(_, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_WideCharToMultiByte));
    ON_CALL(*this, OutputDebugStringW(_, _, _, _)).WillByDefault(Invoke(delegate_real_OutputDebugStringW));
    ON_CALL(*this, SetHandleInformation(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetHandleInformation));
    ON_CALL(*this, SetEvent(_, _, _, _)).WillByDefault(Invoke(delegate_real_SetEvent));
    ON_CALL(*this, ResetEvent(_, _, _, _)).WillByDefault(Invoke(delegate_real_ResetEvent));
    ON_CALL(*this, CancelIoEx(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_CancelIoEx));
    ON_CALL(*this, GetOverlappedResult(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetOverlappedResult));
    ON_CALL(*this, GetTokenInformation(_, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetTokenInformation));
    ON_CALL(*this, OpenProcessToken(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_OpenProcessToken));
    ON_CALL(*this, OpenThreadToken(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_OpenThreadToken));
    ON_CALL(*this, DuplicateTokenEx(_, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_DuplicateTokenEx));
    ON_CALL(*this, SetTokenInformation(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetTokenInformation));
    ON_CALL(*this, LookupAccountNameW(_, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_LookupAccountNameW));
    ON_CALL(*this, LookupAccountSidW(_, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_LookupAccountSidW));
    ON_CALL(*this, LogonUserW(_, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_LogonUserW));
    ON_CALL(*this, CreateProcessAsUserW(_, _, _, _, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CreateProcessAsUserW));
    ON_CALL(*this, CreateProcessWithTokenW(_, _, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CreateProcessWithTokenW));
    ON_CALL(*this, CreateProcessWithLogonW(_, _, _, _, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CreateProcessWithLogonW));
    ON_CALL(*this, AllocateLocallyUniqueId(_, _, _, _)).WillByDefault(Invoke(delegate_real_AllocateLocallyUniqueId));
    ON_CALL(*this, ProcessIdToSessionId(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_ProcessIdToSessionId));
    ON_CALL(*this, GetNamedPipeClientProcessId(_, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetNamedPipeClientProcessId));
    ON_CALL(*this, GetNamedPipeServerProcessId(_, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetNamedPipeServerProcessId));
    ON_CALL(*this, GetQueuedCompletionStatus(_, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetQueuedCompletionStatus));
    ON_CALL(*this, PostQueuedCompletionStatus(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_PostQueuedCompletionStatus));
    ON_CALL(*this, ConnectNamedPipe(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_ConnectNamedPipe));
    ON_CALL(*this, DisconnectNamedPipe(_, _, _, _)).WillByDefault(Invoke(delegate_real_DisconnectNamedPipe));
    ON_CALL(*this, GetTempPathW(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetTempPathW));
    ON_CALL(*this, GetTempFileNameW(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetTempFileNameW));
    ON_CALL(*this, GetModuleHandleW(_, _, _, _)).WillByDefault(Invoke(delegate_real_GetModuleHandleW));
    ON_CALL(*this, GetProcAddress(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetProcAddress));
    ON_CALL(*this, CompareStringOrdinal(_, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CompareStringOrdinal));
    ON_CALL(*this, StartTraceW(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_StartTraceW));
    ON_CALL(*this, ControlTraceW(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_ControlTraceW));
    ON_CALL(*this, EnableTraceEx2(_, _, _, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_EnableTraceEx2));
    ON_CALL(*this, OpenTraceW(_, _, _, _)).WillByDefault(Invoke(delegate_real_OpenTraceW));
    ON_CALL(*this, ProcessTrace(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_ProcessTrace));
    ON_CALL(*this, CloseTrace(_, _, _, _)).WillByDefault(Invoke(delegate_real_CloseTrace));
    ON_CALL(*this, ChangeServiceConfig2W(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_ChangeServiceConfig2W));
    ON_CALL(*this, StartServiceCtrlDispatcherW(_, _, _, _))
        .WillByDefault(Invoke(delegate_real_StartServiceCtrlDispatcherW));
    ON_CALL(*this, WTSGetActiveConsoleSessionId(_, _, _))
        .WillByDefault(Invoke(delegate_real_WTSGetActiveConsoleSessionId));
    ON_CALL(*this, CreateNamedPipeW(_, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CreateNamedPipeW));
    ON_CALL(*this, GetNamedPipeInfo(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetNamedPipeInfo));
    ON_CALL(*this, ImpersonateNamedPipeClient(_, _, _, _))
        .WillByDefault(Invoke(delegate_real_ImpersonateNamedPipeClient));
    ON_CALL(*this, RevertToSelf(_, _, _)).WillByDefault(Invoke(delegate_real_RevertToSelf));
    ON_CALL(*this, SetThreadToken(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_SetThreadToken));
    ON_CALL(*this, CreateWellKnownSid(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_CreateWellKnownSid));
    ON_CALL(*this, InitializeAcl(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_InitializeAcl));
    ON_CALL(*this, AddAccessAllowedAce(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_AddAccessAllowedAce));
    ON_CALL(*this, SetSecurityDescriptorDacl(_, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_SetSecurityDescriptorDacl));
    ON_CALL(*this, SetSecurityDescriptorControl(_, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_SetSecurityDescriptorControl));
    ON_CALL(*this, SetSecurityDescriptorOwner(_, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_SetSecurityDescriptorOwner));
    ON_CALL(*this, GetSecurityDescriptorControl(_, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetSecurityDescriptorControl));
    ON_CALL(*this, GetAce(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_GetAce));
    ON_CALL(*this, LocalFree(_, _, _, _)).WillByDefault(Invoke(delegate_real_LocalFree));
    ON_CALL(*this, RegisterEventSourceW(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_RegisterEventSourceW));
    ON_CALL(*this, ReportEventW(_, _, _, _, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_ReportEventW));
    ON_CALL(*this, DeregisterEventSource(_, _, _, _)).WillByDefault(Invoke(delegate_real_DeregisterEventSource));
    ON_CALL(*this, RegCreateKeyExW(_, _, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_RegCreateKeyExW));
    ON_CALL(*this, RegSetValueExW(_, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_RegSetValueExW));
    ON_CALL(*this, RegGetValueW(_, _, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_RegGetValueW));
    ON_CALL(*this, RegCloseKey(_, _, _, _)).WillByDefault(Invoke(delegate_real_RegCloseKey));
    ON_CALL(*this, RaiseFailFastException(_, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_RaiseFailFastException));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_windows);
}

void Mock_windows::switch_to_real_time()
{
    ON_CALL(*this, GetTickCount64(_, _, _)).WillByDefault(Invoke(delegate_real_GetTickCount64));
    ON_CALL(*this, QueryPerformanceCounter(_, _, _, _)).WillByDefault(Invoke(delegate_real_QueryPerformanceCounter));
    ON_CALL(*this, QueryPerformanceFrequency(_, _, _, _))
        .WillByDefault(Invoke(delegate_real_QueryPerformanceFrequency));

    ON_CALL(*this, GetSystemTimeAsFileTime(_, _, _, _)).WillByDefault(Invoke(delegate_real_GetSystemTimeAsFileTime));
    ON_CALL(*this, GetSystemTimePreciseAsFileTime(_, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetSystemTimePreciseAsFileTime));
    ON_CALL(*this, QueryUnbiasedInterruptTimePrecise(_, _, _, _))
        .WillByDefault(Invoke(delegate_real_QueryUnbiasedInterruptTimePrecise));
}

void Mock_windows::switch_to_mock_time()
{
    ON_CALL(*this, GetTickCount64(_, _, _)).WillByDefault(Invoke(delegate_fake_GetTickCount64));
    ON_CALL(*this, QueryPerformanceCounter(_, _, _, _)).WillByDefault(Invoke(delegate_fake_QueryPerformanceCounter));
    ON_CALL(*this, QueryPerformanceFrequency(_, _, _, _))
        .WillByDefault(Invoke(delegate_fake_QueryPerformanceFrequency));

    ON_CALL(*this, GetSystemTimeAsFileTime(_, _, _, _)).WillByDefault(Invoke(delegate_fake_GetSystemTimeAsFileTime));
    ON_CALL(*this, GetSystemTimePreciseAsFileTime(_, _, _, _))
        .WillByDefault(Invoke(delegate_fake_GetSystemTimePreciseAsFileTime));
    ON_CALL(*this, QueryUnbiasedInterruptTimePrecise(_, _, _, _))
        .WillByDefault(Invoke(delegate_fake_QueryUnbiasedInterruptTimePrecise));
}

Mock_windows::~Mock_windows()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_windows);
}

#endif // _WIN32
