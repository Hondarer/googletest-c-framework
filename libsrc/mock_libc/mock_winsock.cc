#include <mock_instance.h>
#include <mock_winsock.h>
#include <test_com.h>

#ifdef _WIN32

    #pragma comment(lib, "ws2_32.lib")

using namespace testing;

Mock_winsock *_mock_winsock = nullptr;

Mock_winsock::Mock_winsock()
{
    ON_CALL(*this, WSAStartup(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_WSAStartup));
    ON_CALL(*this, WSACleanup(_, _, _)).WillByDefault(Invoke(delegate_real_WSACleanup));
    ON_CALL(*this, WSAGetLastError(_, _, _)).WillByDefault(Invoke(delegate_real_WSAGetLastError));
    ON_CALL(*this, WSAPoll(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_WSAPoll));
    ON_CALL(*this, WSAIoctl(_, _, _, _, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_WSAIoctl));
    ON_CALL(*this, WSACreateEvent(_, _, _)).WillByDefault(Invoke(delegate_real_WSACreateEvent));
    ON_CALL(*this, WSACloseEvent(_, _, _, _)).WillByDefault(Invoke(delegate_real_WSACloseEvent));
    ON_CALL(*this, WSASetEvent(_, _, _, _)).WillByDefault(Invoke(delegate_real_WSASetEvent));
    ON_CALL(*this, WSAResetEvent(_, _, _, _)).WillByDefault(Invoke(delegate_real_WSAResetEvent));
    ON_CALL(*this, WSAEventSelect(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_WSAEventSelect));
    ON_CALL(*this, WSAEnumNetworkEvents(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_WSAEnumNetworkEvents));
    ON_CALL(*this, WSAWaitForMultipleEvents(_, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_WSAWaitForMultipleEvents));
    ON_CALL(*this, socket(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_socket));
    ON_CALL(*this, bind(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_bind));
    ON_CALL(*this, listen(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_listen));
    ON_CALL(*this, accept(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_accept));
    ON_CALL(*this, connect(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_connect));
    ON_CALL(*this, shutdown(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_shutdown));
    ON_CALL(*this, closesocket(_, _, _, _)).WillByDefault(Invoke(delegate_real_closesocket));
    ON_CALL(*this, ioctlsocket(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_ioctlsocket));
    ON_CALL(*this, setsockopt(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_setsockopt));
    ON_CALL(*this, getsockopt(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_getsockopt));
    ON_CALL(*this, send(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_send));
    ON_CALL(*this, recv(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_recv));
    ON_CALL(*this, sendto(_, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_sendto));
    ON_CALL(*this, recvfrom(_, _, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_recvfrom));
    ON_CALL(*this, inet_pton(_, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_inet_pton));
    ON_CALL(*this, inet_ntop(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_inet_ntop));
    ON_CALL(*this, getaddrinfo(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_getaddrinfo));
    ON_CALL(*this, freeaddrinfo(_, _, _, _)).WillByDefault(Invoke(delegate_real_freeaddrinfo));
    ON_CALL(*this, select(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_select));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_winsock);
}

Mock_winsock::~Mock_winsock()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_winsock);
}

/* 全関数で同一のトレース出力を行うため、呼び出し記録をマクロへ切り出す。 */
    #define TRACE_WINSOCK_CALL(name) \
        do \
        { \
            if (getTraceLevel() > TRACE_NONE) \
            { \
                printf("  > " #name); \
                if (getTraceLevel() >= TRACE_DETAIL) \
                { \
                    printf(" from %s:%d\n", file, line); \
                } \
                else \
                { \
                    printf("\n"); \
                } \
            } \
        } while (0)

int delegate_real_WSAStartup(const char *file, const int line, const char *func, WORD version_required,
                             LPWSADATA wsa_data)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSAStartup(version_required, wsa_data);
}

int mock_WSAStartup(const char *file, const int line, const char *func, WORD version_required, LPWSADATA wsa_data)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSAStartup(file, line, func, version_required, wsa_data);
    }
    else
    {
        mock_ret = delegate_real_WSAStartup(file, line, func, version_required, wsa_data);
    }

    TRACE_WINSOCK_CALL(WSAStartup);

    return mock_ret;
}

int delegate_real_WSACleanup(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSACleanup();
}

int mock_WSACleanup(const char *file, const int line, const char *func)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSACleanup(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_WSACleanup(file, line, func);
    }

    TRACE_WINSOCK_CALL(WSACleanup);

    return mock_ret;
}

int delegate_real_WSAGetLastError(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSAGetLastError();
}

int mock_WSAGetLastError(const char *file, const int line, const char *func)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSAGetLastError(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_WSAGetLastError(file, line, func);
    }

    /* WSAGetLastError はエラー経路で頻繁に呼ばれるため、トレースは詳細レベルに限定する。 */
    if (getTraceLevel() >= TRACE_DETAIL)
    {
        printf("  > WSAGetLastError from %s:%d\n", file, line);
    }

    return mock_ret;
}

int delegate_real_WSAPoll(const char *file, const int line, const char *func, LPWSAPOLLFD fd_array, ULONG fds,
                          INT timeout)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSAPoll(fd_array, fds, timeout);
}

int mock_WSAPoll(const char *file, const int line, const char *func, LPWSAPOLLFD fd_array, ULONG fds, INT timeout)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSAPoll(file, line, func, fd_array, fds, timeout);
    }
    else
    {
        mock_ret = delegate_real_WSAPoll(file, line, func, fd_array, fds, timeout);
    }

    TRACE_WINSOCK_CALL(WSAPoll);

    return mock_ret;
}

int delegate_real_WSAIoctl(const char *file, const int line, const char *func, SOCKET s, DWORD io_control_code,
                           LPVOID in_buffer, DWORD in_size, LPVOID out_buffer, DWORD out_size, LPDWORD bytes_returned,
                           LPWSAOVERLAPPED overlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE completion_routine)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSAIoctl(s, io_control_code, in_buffer, in_size, out_buffer, out_size, bytes_returned, overlapped,
                    completion_routine);
}

int mock_WSAIoctl(const char *file, const int line, const char *func, SOCKET s, DWORD io_control_code, LPVOID in_buffer,
                  DWORD in_size, LPVOID out_buffer, DWORD out_size, LPDWORD bytes_returned, LPWSAOVERLAPPED overlapped,
                  LPWSAOVERLAPPED_COMPLETION_ROUTINE completion_routine)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSAIoctl(file, line, func, s, io_control_code, in_buffer, in_size, out_buffer,
                                           out_size, bytes_returned, overlapped, completion_routine);
    }
    else
    {
        mock_ret = delegate_real_WSAIoctl(file, line, func, s, io_control_code, in_buffer, in_size, out_buffer,
                                          out_size, bytes_returned, overlapped, completion_routine);
    }

    TRACE_WINSOCK_CALL(WSAIoctl);

    return mock_ret;
}

SOCKET delegate_real_socket(const char *file, const int line, const char *func, int af, int type, int protocol)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return socket(af, type, protocol);
}

SOCKET mock_socket(const char *file, const int line, const char *func, int af, int type, int protocol)
{
    SOCKET mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->socket(file, line, func, af, type, protocol);
    }
    else
    {
        mock_ret = delegate_real_socket(file, line, func, af, type, protocol);
    }

    TRACE_WINSOCK_CALL(socket);

    return mock_ret;
}

int delegate_real_bind(const char *file, const int line, const char *func, SOCKET s, const struct sockaddr *name,
                       int namelen)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return bind(s, name, namelen);
}

int mock_bind(const char *file, const int line, const char *func, SOCKET s, const struct sockaddr *name, int namelen)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->bind(file, line, func, s, name, namelen);
    }
    else
    {
        mock_ret = delegate_real_bind(file, line, func, s, name, namelen);
    }

    TRACE_WINSOCK_CALL(bind);

    return mock_ret;
}

int delegate_real_listen(const char *file, const int line, const char *func, SOCKET s, int backlog)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return listen(s, backlog);
}

int mock_listen(const char *file, const int line, const char *func, SOCKET s, int backlog)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->listen(file, line, func, s, backlog);
    }
    else
    {
        mock_ret = delegate_real_listen(file, line, func, s, backlog);
    }

    TRACE_WINSOCK_CALL(listen);

    return mock_ret;
}

SOCKET delegate_real_accept(const char *file, const int line, const char *func, SOCKET s, struct sockaddr *addr,
                            int *addrlen)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return accept(s, addr, addrlen);
}

SOCKET mock_accept(const char *file, const int line, const char *func, SOCKET s, struct sockaddr *addr, int *addrlen)
{
    SOCKET mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->accept(file, line, func, s, addr, addrlen);
    }
    else
    {
        mock_ret = delegate_real_accept(file, line, func, s, addr, addrlen);
    }

    TRACE_WINSOCK_CALL(accept);

    return mock_ret;
}

int delegate_real_connect(const char *file, const int line, const char *func, SOCKET s, const struct sockaddr *name,
                          int namelen)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return connect(s, name, namelen);
}

int mock_connect(const char *file, const int line, const char *func, SOCKET s, const struct sockaddr *name, int namelen)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->connect(file, line, func, s, name, namelen);
    }
    else
    {
        mock_ret = delegate_real_connect(file, line, func, s, name, namelen);
    }

    TRACE_WINSOCK_CALL(connect);

    return mock_ret;
}

int delegate_real_shutdown(const char *file, const int line, const char *func, SOCKET s, int how)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return shutdown(s, how);
}

int mock_shutdown(const char *file, const int line, const char *func, SOCKET s, int how)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->shutdown(file, line, func, s, how);
    }
    else
    {
        mock_ret = delegate_real_shutdown(file, line, func, s, how);
    }

    TRACE_WINSOCK_CALL(shutdown);

    return mock_ret;
}

int delegate_real_closesocket(const char *file, const int line, const char *func, SOCKET s)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return closesocket(s);
}

int mock_closesocket(const char *file, const int line, const char *func, SOCKET s)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->closesocket(file, line, func, s);
    }
    else
    {
        mock_ret = delegate_real_closesocket(file, line, func, s);
    }

    TRACE_WINSOCK_CALL(closesocket);

    return mock_ret;
}

int delegate_real_ioctlsocket(const char *file, const int line, const char *func, SOCKET s, long cmd, u_long *argp)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return ioctlsocket(s, cmd, argp);
}

int mock_ioctlsocket(const char *file, const int line, const char *func, SOCKET s, long cmd, u_long *argp)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->ioctlsocket(file, line, func, s, cmd, argp);
    }
    else
    {
        mock_ret = delegate_real_ioctlsocket(file, line, func, s, cmd, argp);
    }

    TRACE_WINSOCK_CALL(ioctlsocket);

    return mock_ret;
}

int delegate_real_setsockopt(const char *file, const int line, const char *func, SOCKET s, int level, int optname,
                             const char *optval, int optlen)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return setsockopt(s, level, optname, optval, optlen);
}

int mock_setsockopt(const char *file, const int line, const char *func, SOCKET s, int level, int optname,
                    const char *optval, int optlen)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->setsockopt(file, line, func, s, level, optname, optval, optlen);
    }
    else
    {
        mock_ret = delegate_real_setsockopt(file, line, func, s, level, optname, optval, optlen);
    }

    TRACE_WINSOCK_CALL(setsockopt);

    return mock_ret;
}

int delegate_real_getsockopt(const char *file, const int line, const char *func, SOCKET s, int level, int optname,
                             char *optval, int *optlen)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return getsockopt(s, level, optname, optval, optlen);
}

int mock_getsockopt(const char *file, const int line, const char *func, SOCKET s, int level, int optname, char *optval,
                    int *optlen)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->getsockopt(file, line, func, s, level, optname, optval, optlen);
    }
    else
    {
        mock_ret = delegate_real_getsockopt(file, line, func, s, level, optname, optval, optlen);
    }

    TRACE_WINSOCK_CALL(getsockopt);

    return mock_ret;
}

int delegate_real_send(const char *file, const int line, const char *func, SOCKET s, const char *buf, int len,
                       int flags)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return send(s, buf, len, flags);
}

int mock_send(const char *file, const int line, const char *func, SOCKET s, const char *buf, int len, int flags)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->send(file, line, func, s, buf, len, flags);
    }
    else
    {
        mock_ret = delegate_real_send(file, line, func, s, buf, len, flags);
    }

    TRACE_WINSOCK_CALL(send);

    return mock_ret;
}

int delegate_real_recv(const char *file, const int line, const char *func, SOCKET s, char *buf, int len, int flags)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return recv(s, buf, len, flags);
}

int mock_recv(const char *file, const int line, const char *func, SOCKET s, char *buf, int len, int flags)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->recv(file, line, func, s, buf, len, flags);
    }
    else
    {
        mock_ret = delegate_real_recv(file, line, func, s, buf, len, flags);
    }

    TRACE_WINSOCK_CALL(recv);

    return mock_ret;
}

int delegate_real_sendto(const char *file, const int line, const char *func, SOCKET s, const char *buf, int len,
                         int flags, const struct sockaddr *to, int tolen)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return sendto(s, buf, len, flags, to, tolen);
}

int mock_sendto(const char *file, const int line, const char *func, SOCKET s, const char *buf, int len, int flags,
                const struct sockaddr *to, int tolen)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->sendto(file, line, func, s, buf, len, flags, to, tolen);
    }
    else
    {
        mock_ret = delegate_real_sendto(file, line, func, s, buf, len, flags, to, tolen);
    }

    TRACE_WINSOCK_CALL(sendto);

    return mock_ret;
}

int delegate_real_recvfrom(const char *file, const int line, const char *func, SOCKET s, char *buf, int len, int flags,
                           struct sockaddr *from, int *fromlen)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return recvfrom(s, buf, len, flags, from, fromlen);
}

int mock_recvfrom(const char *file, const int line, const char *func, SOCKET s, char *buf, int len, int flags,
                  struct sockaddr *from, int *fromlen)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->recvfrom(file, line, func, s, buf, len, flags, from, fromlen);
    }
    else
    {
        mock_ret = delegate_real_recvfrom(file, line, func, s, buf, len, flags, from, fromlen);
    }

    TRACE_WINSOCK_CALL(recvfrom);

    return mock_ret;
}

INT delegate_real_inet_pton(const char *file, const int line, const char *func, INT family, PCSTR addr_string,
                            PVOID addr_buf)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return inet_pton(family, addr_string, addr_buf);
}

INT mock_inet_pton(const char *file, const int line, const char *func, INT family, PCSTR addr_string, PVOID addr_buf)
{
    INT mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->inet_pton(file, line, func, family, addr_string, addr_buf);
    }
    else
    {
        mock_ret = delegate_real_inet_pton(file, line, func, family, addr_string, addr_buf);
    }

    TRACE_WINSOCK_CALL(inet_pton);

    return mock_ret;
}

PCSTR delegate_real_inet_ntop(const char *file, const int line, const char *func, INT family, const void *addr,
                              PSTR string_buf, size_t string_buf_size)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return inet_ntop(family, addr, string_buf, string_buf_size);
}

PCSTR mock_inet_ntop(const char *file, const int line, const char *func, INT family, const void *addr, PSTR string_buf,
                     size_t string_buf_size)
{
    PCSTR mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->inet_ntop(file, line, func, family, addr, string_buf, string_buf_size);
    }
    else
    {
        mock_ret = delegate_real_inet_ntop(file, line, func, family, addr, string_buf, string_buf_size);
    }

    TRACE_WINSOCK_CALL(inet_ntop);

    return mock_ret;
}

INT delegate_real_getaddrinfo(const char *file, const int line, const char *func, PCSTR node_name, PCSTR service_name,
                              const ADDRINFOA *hints, PADDRINFOA *result_out)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return getaddrinfo(node_name, service_name, hints, result_out);
}

INT mock_getaddrinfo(const char *file, const int line, const char *func, PCSTR node_name, PCSTR service_name,
                     const ADDRINFOA *hints, PADDRINFOA *result_out)
{
    INT mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->getaddrinfo(file, line, func, node_name, service_name, hints, result_out);
    }
    else
    {
        mock_ret = delegate_real_getaddrinfo(file, line, func, node_name, service_name, hints, result_out);
    }

    TRACE_WINSOCK_CALL(getaddrinfo);

    return mock_ret;
}

void delegate_real_freeaddrinfo(const char *file, const int line, const char *func, PADDRINFOA addr_info)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    freeaddrinfo(addr_info);
}

void mock_freeaddrinfo(const char *file, const int line, const char *func, PADDRINFOA addr_info)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_call->freeaddrinfo(file, line, func, addr_info);
    }
    else
    {
        delegate_real_freeaddrinfo(file, line, func, addr_info);
    }

    TRACE_WINSOCK_CALL(freeaddrinfo);
}

int delegate_real_select(const char *file, const int line, const char *func, int nfds, fd_set *readfds,
                         fd_set *writefds, fd_set *exceptfds, const struct timeval *timeout)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return select(nfds, readfds, writefds, exceptfds, timeout);
}

int mock_select(const char *file, const int line, const char *func, int nfds, fd_set *readfds, fd_set *writefds,
                fd_set *exceptfds, const struct timeval *timeout)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->select(file, line, func, nfds, readfds, writefds, exceptfds, timeout);
    }
    else
    {
        mock_ret = delegate_real_select(file, line, func, nfds, readfds, writefds, exceptfds, timeout);
    }

    TRACE_WINSOCK_CALL(select);

    return mock_ret;
}

WSAEVENT delegate_real_WSACreateEvent(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSACreateEvent();
}

WSAEVENT mock_WSACreateEvent(const char *file, const int line, const char *func)
{
    WSAEVENT mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSACreateEvent(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_WSACreateEvent(file, line, func);
    }

    TRACE_WINSOCK_CALL(WSACreateEvent);

    return mock_ret;
}

BOOL delegate_real_WSACloseEvent(const char *file, const int line, const char *func, WSAEVENT event)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSACloseEvent(event);
}

BOOL mock_WSACloseEvent(const char *file, const int line, const char *func, WSAEVENT event)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSACloseEvent(file, line, func, event);
    }
    else
    {
        mock_ret = delegate_real_WSACloseEvent(file, line, func, event);
    }

    TRACE_WINSOCK_CALL(WSACloseEvent);

    return mock_ret;
}

BOOL delegate_real_WSASetEvent(const char *file, const int line, const char *func, WSAEVENT event)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSASetEvent(event);
}

BOOL mock_WSASetEvent(const char *file, const int line, const char *func, WSAEVENT event)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSASetEvent(file, line, func, event);
    }
    else
    {
        mock_ret = delegate_real_WSASetEvent(file, line, func, event);
    }

    TRACE_WINSOCK_CALL(WSASetEvent);

    return mock_ret;
}

BOOL delegate_real_WSAResetEvent(const char *file, const int line, const char *func, WSAEVENT event)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSAResetEvent(event);
}

BOOL mock_WSAResetEvent(const char *file, const int line, const char *func, WSAEVENT event)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSAResetEvent(file, line, func, event);
    }
    else
    {
        mock_ret = delegate_real_WSAResetEvent(file, line, func, event);
    }

    TRACE_WINSOCK_CALL(WSAResetEvent);

    return mock_ret;
}

int delegate_real_WSAEventSelect(const char *file, const int line, const char *func, SOCKET sock, WSAEVENT event,
                                 long network_events)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSAEventSelect(sock, event, network_events);
}

int mock_WSAEventSelect(const char *file, const int line, const char *func, SOCKET sock, WSAEVENT event,
                        long network_events)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSAEventSelect(file, line, func, sock, event, network_events);
    }
    else
    {
        mock_ret = delegate_real_WSAEventSelect(file, line, func, sock, event, network_events);
    }

    TRACE_WINSOCK_CALL(WSAEventSelect);

    return mock_ret;
}

int delegate_real_WSAEnumNetworkEvents(const char *file, const int line, const char *func, SOCKET sock, WSAEVENT event,
                                       LPWSANETWORKEVENTS network_events)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSAEnumNetworkEvents(sock, event, network_events);
}

int mock_WSAEnumNetworkEvents(const char *file, const int line, const char *func, SOCKET sock, WSAEVENT event,
                              LPWSANETWORKEVENTS network_events)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret = mock_call->WSAEnumNetworkEvents(file, line, func, sock, event, network_events);
    }
    else
    {
        mock_ret = delegate_real_WSAEnumNetworkEvents(file, line, func, sock, event, network_events);
    }

    TRACE_WINSOCK_CALL(WSAEnumNetworkEvents);

    return mock_ret;
}

DWORD delegate_real_WSAWaitForMultipleEvents(const char *file, const int line, const char *func, DWORD count,
                                             const WSAEVENT *events, BOOL wait_all, DWORD timeout, BOOL alertable)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WSAWaitForMultipleEvents(count, events, wait_all, timeout, alertable);
}

DWORD mock_WSAWaitForMultipleEvents(const char *file, const int line, const char *func, DWORD count,
                                    const WSAEVENT *events, BOOL wait_all, DWORD timeout, BOOL alertable)
{
    DWORD mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_winsock); mock_call)
    {
        mock_ret =
            mock_call->WSAWaitForMultipleEvents(file, line, func, count, events, wait_all, timeout, alertable);
    }
    else
    {
        mock_ret =
            delegate_real_WSAWaitForMultipleEvents(file, line, func, count, events, wait_all, timeout, alertable);
    }

    TRACE_WINSOCK_CALL(WSAWaitForMultipleEvents);

    return mock_ret;
}

#endif // _WIN32
