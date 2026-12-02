#ifdef _WIN32

    #ifndef _MOCK_NTSECAPI_H
        #define _MOCK_NTSECAPI_H

        /*
         * 差し替え用の ntsecapi.h から取り込む場合は、SDK の ntsecapi.h と、それが前提とする windows.h の型を
         * 取り込み済みのため、ここでは何も取り込まない。取り込むと、windows.h が先に取り込んだ winsock.h と、
         * winsock2.h が衝突する。
         */
        #ifndef _IN_OVERRIDE_HEADER_NTSECAPI_H
            /* ntsecapi.h は windows.h の型を前提とするため、windows.h を先に取り込む。 */
            /* winsock2.h を windows.h より先に取り込み、winsock.h との衝突を防ぐ。   */
            #ifndef WIN32_LEAN_AND_MEAN
                #define WIN32_LEAN_AND_MEAN
            #endif /* WIN32_LEAN_AND_MEAN */
            #include <winsock2.h>
            #include <ws2tcpip.h>
            #include <windows.h>
            #include <ntsecapi.h>
            #ifdef byte
                #undef byte /* C++17 std::byte と Windows SDK byte typedef の競合を解消 */
            #endif          /* byte */
        #endif              /* _IN_OVERRIDE_HEADER_NTSECAPI_H */

        #ifdef __cplusplus
extern "C"
{
        #endif

    extern NTSTATUS mock_LsaRegisterLogonProcess(const char *, const int, const char *, PLSA_STRING, PHANDLE,
                                                 PLSA_OPERATIONAL_MODE);
    extern NTSTATUS mock_LsaDeregisterLogonProcess(const char *, const int, const char *, HANDLE);
    extern NTSTATUS mock_LsaLookupAuthenticationPackage(const char *, const int, const char *, HANDLE, PLSA_STRING,
                                                        PULONG);
    extern NTSTATUS mock_LsaLogonUser(const char *, const int, const char *, HANDLE, PLSA_STRING, SECURITY_LOGON_TYPE,
                                      ULONG, PVOID, ULONG, PTOKEN_GROUPS, PTOKEN_SOURCE, PVOID *, PULONG, PLUID,
                                      PHANDLE, PQUOTA_LIMITS, PNTSTATUS);
    extern NTSTATUS mock_LsaFreeReturnBuffer(const char *, const int, const char *, PVOID);
    extern ULONG mock_LsaNtStatusToWinError(const char *, const int, const char *, NTSTATUS);

        #ifdef __cplusplus
}
        #endif

        #ifdef _IN_OVERRIDE_HEADER_NTSECAPI_H

            #define LsaRegisterLogonProcess(logon_process_name, lsa_handle, security_mode) \
                mock_LsaRegisterLogonProcess(__FILE__, __LINE__, __func__, logon_process_name, lsa_handle, \
                                             security_mode)
            #define LsaDeregisterLogonProcess(lsa_handle) \
                mock_LsaDeregisterLogonProcess(__FILE__, __LINE__, __func__, lsa_handle)
            #define LsaLookupAuthenticationPackage(lsa_handle, package_name, authentication_package) \
                mock_LsaLookupAuthenticationPackage(__FILE__, __LINE__, __func__, lsa_handle, package_name, \
                                                    authentication_package)
            #define LsaLogonUser(lsa_handle, origin_name, logon_type, authentication_package, \
                                 authentication_information, authentication_information_length, local_groups, \
                                 source_context, profile_buffer, profile_buffer_length, logon_id, token, quotas, \
                                 sub_status) \
                mock_LsaLogonUser(__FILE__, __LINE__, __func__, lsa_handle, origin_name, logon_type, \
                                  authentication_package, authentication_information, \
                                  authentication_information_length, local_groups, source_context, profile_buffer, \
                                  profile_buffer_length, logon_id, token, quotas, sub_status)
            #define LsaFreeReturnBuffer(buffer)   mock_LsaFreeReturnBuffer(__FILE__, __LINE__, __func__, buffer)
            #define LsaNtStatusToWinError(status) mock_LsaNtStatusToWinError(__FILE__, __LINE__, __func__, status)

        #else // _IN_OVERRIDE_HEADER_NTSECAPI_H

            #include <gmock/gmock.h>

/* gmock の MOCK_METHOD は引数を 15 個までしか扱えないため、LsaLogonUser だけ、 */
/* 呼び出し元のファイル名、行番号、関数名を 1 つの構造体にまとめて渡す。         */
struct MockCallSite
{
    const char *file;
    int line;
    const char *func;
};

extern NTSTATUS delegate_real_LsaRegisterLogonProcess(const char *, const int, const char *, PLSA_STRING, PHANDLE,
                                                      PLSA_OPERATIONAL_MODE);
extern NTSTATUS delegate_real_LsaDeregisterLogonProcess(const char *, const int, const char *, HANDLE);
extern NTSTATUS delegate_real_LsaLookupAuthenticationPackage(const char *, const int, const char *, HANDLE, PLSA_STRING,
                                                             PULONG);
extern NTSTATUS delegate_real_LsaLogonUser(MockCallSite, HANDLE, PLSA_STRING, SECURITY_LOGON_TYPE, ULONG, PVOID, ULONG,
                                           PTOKEN_GROUPS, PTOKEN_SOURCE, PVOID *, PULONG, PLUID, PHANDLE, PQUOTA_LIMITS,
                                           PNTSTATUS);
extern NTSTATUS delegate_real_LsaFreeReturnBuffer(const char *, const int, const char *, PVOID);
extern ULONG delegate_real_LsaNtStatusToWinError(const char *, const int, const char *, NTSTATUS);

class Mock_ntsecapi
{
  public:
    MOCK_METHOD(NTSTATUS, LsaRegisterLogonProcess,
                (const char *, const int, const char *, PLSA_STRING, PHANDLE, PLSA_OPERATIONAL_MODE));
    MOCK_METHOD(NTSTATUS, LsaDeregisterLogonProcess, (const char *, const int, const char *, HANDLE));
    MOCK_METHOD(NTSTATUS, LsaLookupAuthenticationPackage,
                (const char *, const int, const char *, HANDLE, PLSA_STRING, PULONG));
    MOCK_METHOD(NTSTATUS, LsaLogonUser,
                (MockCallSite, HANDLE, PLSA_STRING, SECURITY_LOGON_TYPE, ULONG, PVOID, ULONG, PTOKEN_GROUPS,
                 PTOKEN_SOURCE, PVOID *, PULONG, PLUID, PHANDLE, PQUOTA_LIMITS, PNTSTATUS));
    MOCK_METHOD(NTSTATUS, LsaFreeReturnBuffer, (const char *, const int, const char *, PVOID));
    MOCK_METHOD(ULONG, LsaNtStatusToWinError, (const char *, const int, const char *, NTSTATUS));

    Mock_ntsecapi();
    virtual ~Mock_ntsecapi();
};

extern Mock_ntsecapi *_mock_ntsecapi;

        #endif // _IN_OVERRIDE_HEADER_NTSECAPI_H

    #endif // _MOCK_NTSECAPI_H

#endif // _WIN32
