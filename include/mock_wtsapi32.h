#ifdef _WIN32

    #ifndef _MOCK_WTSAPI32_H
        #define _MOCK_WTSAPI32_H

        /*
         * 差し替え用の wtsapi32.h から取り込む場合は、SDK の wtsapi32.h と、それが前提とする windows.h の型を
         * 取り込み済みのため、ここでは何も取り込まない。取り込むと、windows.h が先に取り込んだ winsock.h と、
         * winsock2.h が衝突する。
         */
        #ifndef _IN_OVERRIDE_HEADER_WTSAPI32_H
            /* wtsapi32.h は windows.h の型を前提とするため、windows.h を先に取り込む。 */
            /* winsock2.h を windows.h より先に取り込み、winsock.h との衝突を防ぐ。     */
            #ifndef WIN32_LEAN_AND_MEAN
                #define WIN32_LEAN_AND_MEAN
            #endif /* WIN32_LEAN_AND_MEAN */
            #include <winsock2.h>
            #include <ws2tcpip.h>
            #include <windows.h>
            #include <wtsapi32.h>
            #ifdef byte
                #undef byte /* C++17 std::byte と Windows SDK byte typedef の競合を解消 */
            #endif          /* byte */
        #endif              /* _IN_OVERRIDE_HEADER_WTSAPI32_H */

        #ifdef __cplusplus
extern "C"
{
        #endif

    extern BOOL mock_WTSEnumerateSessionsW(const char *, const int, const char *, HANDLE, DWORD, DWORD,
                                           PWTS_SESSION_INFOW *, DWORD *);
    extern BOOL mock_WTSQuerySessionInformationW(const char *, const int, const char *, HANDLE, DWORD, WTS_INFO_CLASS,
                                                 LPWSTR *, DWORD *);
    extern BOOL mock_WTSQueryUserToken(const char *, const int, const char *, ULONG, PHANDLE);
    extern void mock_WTSFreeMemory(const char *, const int, const char *, PVOID);

        #ifdef __cplusplus
}
        #endif

        #ifdef _IN_OVERRIDE_HEADER_WTSAPI32_H

            #define WTSEnumerateSessionsW(server, reserved, version, session_info, count) \
                mock_WTSEnumerateSessionsW(__FILE__, __LINE__, __func__, server, reserved, version, session_info, count)
            #define WTSQuerySessionInformationW(server, session_id, info_class, buffer, bytes_returned) \
                mock_WTSQuerySessionInformationW(__FILE__, __LINE__, __func__, server, session_id, info_class, buffer, \
                                                 bytes_returned)
            #define WTSQueryUserToken(session_id, token) \
                mock_WTSQueryUserToken(__FILE__, __LINE__, __func__, session_id, token)
            #define WTSFreeMemory(memory) mock_WTSFreeMemory(__FILE__, __LINE__, __func__, memory)

        #else // _IN_OVERRIDE_HEADER_WTSAPI32_H

            #include <gmock/gmock.h>

extern BOOL delegate_real_WTSEnumerateSessionsW(const char *, const int, const char *, HANDLE, DWORD, DWORD,
                                                PWTS_SESSION_INFOW *, DWORD *);
extern BOOL delegate_real_WTSQuerySessionInformationW(const char *, const int, const char *, HANDLE, DWORD,
                                                      WTS_INFO_CLASS, LPWSTR *, DWORD *);
extern BOOL delegate_real_WTSQueryUserToken(const char *, const int, const char *, ULONG, PHANDLE);
extern void delegate_real_WTSFreeMemory(const char *, const int, const char *, PVOID);

class Mock_wtsapi32
{
  public:
    MOCK_METHOD(BOOL, WTSEnumerateSessionsW,
                (const char *, const int, const char *, HANDLE, DWORD, DWORD, PWTS_SESSION_INFOW *, DWORD *));
    MOCK_METHOD(BOOL, WTSQuerySessionInformationW,
                (const char *, const int, const char *, HANDLE, DWORD, WTS_INFO_CLASS, LPWSTR *, DWORD *));
    MOCK_METHOD(BOOL, WTSQueryUserToken, (const char *, const int, const char *, ULONG, PHANDLE));
    MOCK_METHOD(void, WTSFreeMemory, (const char *, const int, const char *, PVOID));

    Mock_wtsapi32();
    virtual ~Mock_wtsapi32();
};

extern Mock_wtsapi32 *_mock_wtsapi32;

        #endif // _IN_OVERRIDE_HEADER_WTSAPI32_H

    #endif // _MOCK_WTSAPI32_H

#endif // _WIN32
