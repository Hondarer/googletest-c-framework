#ifdef _WIN32

    #ifndef _MOCK_ACLAPI_H
        #define _MOCK_ACLAPI_H

        /*
         * 差し替え用の aclapi.h から取り込む場合は、SDK の aclapi.h と、それが前提とする windows.h の型を
         * 取り込み済みのため、ここでは何も取り込まない。取り込むと、windows.h が先に取り込んだ winsock.h と、
         * winsock2.h が衝突する。
         */
        #ifndef _IN_OVERRIDE_HEADER_ACLAPI_H
            /* aclapi.h は windows.h の型を前提とするため、windows.h を先に取り込む。 */
            /* winsock2.h を windows.h より先に取り込み、winsock.h との衝突を防ぐ。   */
            #ifndef WIN32_LEAN_AND_MEAN
                #define WIN32_LEAN_AND_MEAN
            #endif /* WIN32_LEAN_AND_MEAN */
            #include <winsock2.h>
            #include <ws2tcpip.h>
            #include <windows.h>
            #include <aclapi.h>
            #ifdef byte
                #undef byte /* C++17 std::byte と Windows SDK byte typedef の競合を解消 */
            #endif          /* byte */
        #endif              /* _IN_OVERRIDE_HEADER_ACLAPI_H */

        #ifdef __cplusplus
extern "C"
{
        #endif

    extern DWORD mock_GetSecurityInfo(const char *, const int, const char *, HANDLE, SE_OBJECT_TYPE,
                                      SECURITY_INFORMATION, PSID *, PSID *, PACL *, PACL *, PSECURITY_DESCRIPTOR *);

        #ifdef __cplusplus
}
        #endif

        #ifdef _IN_OVERRIDE_HEADER_ACLAPI_H

            #define GetSecurityInfo(handle, object_type, security_info, owner_sid, group_sid, dacl, sacl, \
                                    security_descriptor) \
                mock_GetSecurityInfo(__FILE__, __LINE__, __func__, handle, object_type, security_info, owner_sid, \
                                     group_sid, dacl, sacl, security_descriptor)

        #else // _IN_OVERRIDE_HEADER_ACLAPI_H

            #include <gmock/gmock.h>

extern DWORD delegate_real_GetSecurityInfo(const char *, const int, const char *, HANDLE, SE_OBJECT_TYPE,
                                           SECURITY_INFORMATION, PSID *, PSID *, PACL *, PACL *,
                                           PSECURITY_DESCRIPTOR *);

class Mock_aclapi
{
  public:
    MOCK_METHOD(DWORD, GetSecurityInfo,
                (const char *, const int, const char *, HANDLE, SE_OBJECT_TYPE, SECURITY_INFORMATION, PSID *, PSID *,
                 PACL *, PACL *, PSECURITY_DESCRIPTOR *));

    Mock_aclapi();
    virtual ~Mock_aclapi();
};

extern Mock_aclapi *_mock_aclapi;

        #endif // _IN_OVERRIDE_HEADER_ACLAPI_H

    #endif // _MOCK_ACLAPI_H

#endif // _WIN32
