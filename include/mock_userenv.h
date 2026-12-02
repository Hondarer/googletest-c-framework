#ifdef _WIN32

    #ifndef _MOCK_USERENV_H
        #define _MOCK_USERENV_H

        /*
         * 差し替え用の userenv.h から取り込む場合は、SDK の userenv.h と、それが前提とする windows.h の型を
         * 取り込み済みのため、ここでは何も取り込まない。取り込むと、windows.h が先に取り込んだ winsock.h と、
         * winsock2.h が衝突する。
         */
        #ifndef _IN_OVERRIDE_HEADER_USERENV_H
            /* userenv.h は windows.h の型を前提とするため、windows.h を先に取り込む。 */
            /* winsock2.h を windows.h より先に取り込み、winsock.h との衝突を防ぐ。   */
            #ifndef WIN32_LEAN_AND_MEAN
                #define WIN32_LEAN_AND_MEAN
            #endif /* WIN32_LEAN_AND_MEAN */
            #include <winsock2.h>
            #include <ws2tcpip.h>
            #include <windows.h>
            #include <userenv.h>
            #ifdef byte
                #undef byte /* C++17 std::byte と Windows SDK byte typedef の競合を解消 */
            #endif          /* byte */
        #endif              /* _IN_OVERRIDE_HEADER_USERENV_H */

        #ifdef __cplusplus
extern "C"
{
        #endif

    extern BOOL mock_LoadUserProfileW(const char *, const int, const char *, HANDLE, LPPROFILEINFOW);
    extern BOOL mock_UnloadUserProfile(const char *, const int, const char *, HANDLE, HANDLE);
    extern BOOL mock_CreateEnvironmentBlock(const char *, const int, const char *, LPVOID *, HANDLE, BOOL);
    extern BOOL mock_DestroyEnvironmentBlock(const char *, const int, const char *, LPVOID);

        #ifdef __cplusplus
}
        #endif

        #ifdef _IN_OVERRIDE_HEADER_USERENV_H

            #define LoadUserProfileW(token, profile_info) \
                mock_LoadUserProfileW(__FILE__, __LINE__, __func__, token, profile_info)
            #define UnloadUserProfile(token, profile) \
                mock_UnloadUserProfile(__FILE__, __LINE__, __func__, token, profile)
            #define CreateEnvironmentBlock(environment, token, inherit) \
                mock_CreateEnvironmentBlock(__FILE__, __LINE__, __func__, environment, token, inherit)
            #define DestroyEnvironmentBlock(environment) \
                mock_DestroyEnvironmentBlock(__FILE__, __LINE__, __func__, environment)

        #else // _IN_OVERRIDE_HEADER_USERENV_H

            #include <gmock/gmock.h>

extern BOOL delegate_real_LoadUserProfileW(const char *, const int, const char *, HANDLE, LPPROFILEINFOW);
extern BOOL delegate_real_UnloadUserProfile(const char *, const int, const char *, HANDLE, HANDLE);
extern BOOL delegate_real_CreateEnvironmentBlock(const char *, const int, const char *, LPVOID *, HANDLE, BOOL);
extern BOOL delegate_real_DestroyEnvironmentBlock(const char *, const int, const char *, LPVOID);

class Mock_userenv
{
  public:
    MOCK_METHOD(BOOL, LoadUserProfileW, (const char *, const int, const char *, HANDLE, LPPROFILEINFOW));
    MOCK_METHOD(BOOL, UnloadUserProfile, (const char *, const int, const char *, HANDLE, HANDLE));
    MOCK_METHOD(BOOL, CreateEnvironmentBlock, (const char *, const int, const char *, LPVOID *, HANDLE, BOOL));
    MOCK_METHOD(BOOL, DestroyEnvironmentBlock, (const char *, const int, const char *, LPVOID));

    Mock_userenv();
    virtual ~Mock_userenv();
};

extern Mock_userenv *_mock_userenv;

        #endif // _IN_OVERRIDE_HEADER_USERENV_H

    #endif // _MOCK_USERENV_H

#endif // _WIN32
