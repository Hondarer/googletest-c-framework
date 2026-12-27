#ifndef _MOCK_UNISTD_H
#define _MOCK_UNISTD_H

#ifndef _WIN32
    #include <stdint.h>
    #include <sys/types.h>
    #include <unistd.h>
#else // _WIN32
    /* _waccess と _wsopen_s は wchar.h にも宣言がある。置換マクロの定義前に取り込み、再取り込みでの衝突を防ぐ。 */
    #include <wchar.h>
    #include <io.h>
#endif // _WIN32

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef _WIN32
    extern int mock_access(const char *, const int, const char *, const char *, int);
    extern char *mock_getcwd(const char *, const int, const char *, char *, size_t);
    extern int mock_ftruncate(const char *, const int, const char *, int, off_t);
    extern int mock_fsync(const char *, const int, const char *, int);
    extern pid_t mock_fork(const char *, const int, const char *);
    extern int mock_mkstemp(const char *, const int, const char *, char *);
    extern int mock_mkostemp(const char *, const int, const char *, char *, int);
    extern int mock_unlink(const char *, const int, const char *, const char *);
    extern off_t mock_lseek(const char *, const int, const char *, int, off_t, int);
    extern int mock_close(const char *, const int, const char *, int);
    extern int mock_dup(const char *, const int, const char *, int);
    extern int mock_dup2(const char *, const int, const char *, int, int);
    extern ssize_t mock_read(const char *, const int, const char *, int, void *, size_t);
    extern ssize_t mock_write(const char *, const int, const char *, int, const void *, size_t);
    extern uid_t mock_geteuid(const char *, const int, const char *);
    extern uid_t mock_getuid(const char *, const int, const char *);
    extern gid_t mock_getgid(const char *, const int, const char *);
    extern gid_t mock_getegid(const char *, const int, const char *);
    extern int mock_setresuid(const char *, const int, const char *, uid_t, uid_t, uid_t);
    extern int mock_setresgid(const char *, const int, const char *, gid_t, gid_t, gid_t);
    extern pid_t mock_getpid(const char *, const int, const char *);
    extern int mock_kill(const char *, const int, const char *, pid_t, int);
    extern int mock_pipe(const char *, const int, const char *, int[2]);
    extern int mock_pipe2(const char *, const int, const char *, int[2], int);
    extern int mock_setpgid(const char *, const int, const char *, pid_t, pid_t);
    extern int mock_execve(const char *, const int, const char *, const char *, char *const[], char *const[]);
    extern ssize_t mock_readlink(const char *, const int, const char *, const char *, char *, size_t);
    extern int mock_usleep(const char *, const int, const char *, useconds_t);
    extern int mock_sched_yield(const char *, const int, const char *);
    extern int mock_rmdir(const char *, const int, const char *, const char *);
    extern int mock_isatty(const char *, const int, const char *, int);
    extern int mock_gethostname(const char *, const int, const char *, char *, size_t);
    extern long mock_syscall(const char *, const int, const char *, long, intptr_t, intptr_t, intptr_t, intptr_t,
                             intptr_t);
    extern int mock_chown(const char *, const int, const char *, const char *, uid_t, gid_t);
#else  // _WIN32
extern __int64 mock__lseeki64(const char *, const int, const char *, int, __int64, int);
extern int mock__close(const char *, const int, const char *, int);
extern int mock__dup(const char *, const int, const char *, int);
extern int mock__dup2(const char *, const int, const char *, int, int);
extern int mock__read(const char *, const int, const char *, int, void *, unsigned int);
extern int mock__write(const char *, const int, const char *, int, const void *, unsigned int);
extern int mock__open_osfhandle(const char *, const int, const char *, intptr_t, int);
extern intptr_t mock__get_osfhandle(const char *, const int, const char *, int);
extern int mock__waccess(const char *, const int, const char *, const wchar_t *, int);
extern errno_t mock__wsopen_s(const char *, const int, const char *, int *, const wchar_t *, int, int, int);
#endif // _WIN32

#ifdef __cplusplus
}
#endif

#if defined(_IN_OVERRIDE_HEADER_UNISTD_H) || defined(_IN_OVERRIDE_HEADER_IO_H)

    #ifndef _WIN32

        #define access(path, amode)       mock_access(__FILE__, __LINE__, __func__, path, amode)
        #define getcwd(buf, size)         mock_getcwd(__FILE__, __LINE__, __func__, buf, size)
        #define ftruncate(fd, length)     mock_ftruncate(__FILE__, __LINE__, __func__, fd, length)
        #define fsync(fd)                 mock_fsync(__FILE__, __LINE__, __func__, fd)
        #define fork()                    mock_fork(__FILE__, __LINE__, __func__)
        #define mkstemp(tmpl)             mock_mkstemp(__FILE__, __LINE__, __func__, tmpl)
        #define mkostemp(tmpl, flags)     mock_mkostemp(__FILE__, __LINE__, __func__, tmpl, flags)
        #define unlink(path)              mock_unlink(__FILE__, __LINE__, __func__, path)
        #define lseek(fd, offset, whence) mock_lseek(__FILE__, __LINE__, __func__, fd, offset, whence)
        #define close(fd)                 mock_close(__FILE__, __LINE__, __func__, fd)
        #define dup(fd)                   mock_dup(__FILE__, __LINE__, __func__, fd)
        #define dup2(oldfd, newfd)        mock_dup2(__FILE__, __LINE__, __func__, oldfd, newfd)
        #define read(fd, buf, count)      mock_read(__FILE__, __LINE__, __func__, fd, buf, count)
        #define write(fd, buf, count)     mock_write(__FILE__, __LINE__, __func__, fd, buf, count)
        #define geteuid()                 mock_geteuid(__FILE__, __LINE__, __func__)
        #define getuid()                  mock_getuid(__FILE__, __LINE__, __func__)
        #define getgid()                  mock_getgid(__FILE__, __LINE__, __func__)
        #define getegid()                 mock_getegid(__FILE__, __LINE__, __func__)
        #define setresuid(rid, eid, sid)  mock_setresuid(__FILE__, __LINE__, __func__, rid, eid, sid)
        #define setresgid(rid, eid, sid)  mock_setresgid(__FILE__, __LINE__, __func__, rid, eid, sid)
        #define getpid()                  mock_getpid(__FILE__, __LINE__, __func__)
        #define kill(pid, signal)         mock_kill(__FILE__, __LINE__, __func__, pid, signal)
        #define pipe(pipefd)              mock_pipe(__FILE__, __LINE__, __func__, pipefd)
        #define pipe2(pipefd, flags)      mock_pipe2(__FILE__, __LINE__, __func__, pipefd, flags)
        #define setpgid(pid, pgid)        mock_setpgid(__FILE__, __LINE__, __func__, pid, pgid)
        #define execve(path, argv, envp)  mock_execve(__FILE__, __LINE__, __func__, path, argv, envp)
        #define readlink(path, buf, size) mock_readlink(__FILE__, __LINE__, __func__, path, buf, size)
        #define usleep(usec)              mock_usleep(__FILE__, __LINE__, __func__, usec)
        #define sched_yield()             mock_sched_yield(__FILE__, __LINE__, __func__)
        #define rmdir(path)               mock_rmdir(__FILE__, __LINE__, __func__, path)
        #define isatty(fd)                mock_isatty(__FILE__, __LINE__, __func__, fd)
        #define gethostname(name, len)    mock_gethostname(__FILE__, __LINE__, __func__, name, len)
        #define chown(path, owner, group) mock_chown(__FILE__, __LINE__, __func__, path, owner, group)

        /* syscall はシステム コール番号と 0 〜 5 個の追加引数を取る可変長引数関数である。 */
        /* MOCK_METHOD は可変長引数を扱えないため、引数の個数でマクロを選択し、           */
        /* 追加引数を intptr_t 5 個へ畳んだ固定シグネチャの mock_syscall へ渡す。         */
        /* 省略した追加引数には 0 を補う。                                                */
        #define _MOCK_SYSCALL_SELECT(_1, _2, _3, _4, _5, _6, NAME, ...) NAME
        #define _MOCK_SYSCALL_1(number) \
            mock_syscall(__FILE__, __LINE__, __func__, (long)(number), (intptr_t)0, (intptr_t)0, (intptr_t)0, \
                         (intptr_t)0, (intptr_t)0)
        #define _MOCK_SYSCALL_2(number, a1) \
            mock_syscall(__FILE__, __LINE__, __func__, (long)(number), (intptr_t)(a1), (intptr_t)0, (intptr_t)0, \
                         (intptr_t)0, (intptr_t)0)
        #define _MOCK_SYSCALL_3(number, a1, a2) \
            mock_syscall(__FILE__, __LINE__, __func__, (long)(number), (intptr_t)(a1), (intptr_t)(a2), (intptr_t)0, \
                         (intptr_t)0, (intptr_t)0)
        #define _MOCK_SYSCALL_4(number, a1, a2, a3) \
            mock_syscall(__FILE__, __LINE__, __func__, (long)(number), (intptr_t)(a1), (intptr_t)(a2), (intptr_t)(a3), \
                         (intptr_t)0, (intptr_t)0)
        #define _MOCK_SYSCALL_5(number, a1, a2, a3, a4) \
            mock_syscall(__FILE__, __LINE__, __func__, (long)(number), (intptr_t)(a1), (intptr_t)(a2), (intptr_t)(a3), \
                         (intptr_t)(a4), (intptr_t)0)
        #define _MOCK_SYSCALL_6(number, a1, a2, a3, a4, a5) \
            mock_syscall(__FILE__, __LINE__, __func__, (long)(number), (intptr_t)(a1), (intptr_t)(a2), (intptr_t)(a3), \
                         (intptr_t)(a4), (intptr_t)(a5))
        #define syscall(...) \
            _MOCK_SYSCALL_SELECT(__VA_ARGS__, _MOCK_SYSCALL_6, _MOCK_SYSCALL_5, _MOCK_SYSCALL_4, _MOCK_SYSCALL_3, \
                                 _MOCK_SYSCALL_2, _MOCK_SYSCALL_1)(__VA_ARGS__)

    #else // _WIN32

        #define _lseeki64(fd, offset, whence)     mock__lseeki64(__FILE__, __LINE__, __func__, fd, offset, whence)
        #define _close(fd)                        mock__close(__FILE__, __LINE__, __func__, fd)
        #define _dup(fd)                          mock__dup(__FILE__, __LINE__, __func__, fd)
        #define _dup2(oldfd, newfd)               mock__dup2(__FILE__, __LINE__, __func__, oldfd, newfd)
        #define _read(fd, buf, count)             mock__read(__FILE__, __LINE__, __func__, fd, buf, count)
        #define _write(fd, buf, count)            mock__write(__FILE__, __LINE__, __func__, fd, buf, count)
        #define _open_osfhandle(os_handle, flags) mock__open_osfhandle(__FILE__, __LINE__, __func__, os_handle, flags)
        #define _get_osfhandle(fd)                mock__get_osfhandle(__FILE__, __LINE__, __func__, fd)
        #define _waccess(path, mode)              mock__waccess(__FILE__, __LINE__, __func__, path, mode)
        #define _wsopen_s(pfh, path, oflag, shflag, pmode) \
            mock__wsopen_s(__FILE__, __LINE__, __func__, pfh, path, oflag, shflag, pmode)

    #endif // _WIN32

#else // _IN_OVERRIDE_HEADER_UNISTD_H || _IN_OVERRIDE_HEADER_IO_H

    #include <gmock/gmock.h>

    #ifndef _WIN32
extern int delegate_real_access(const char *, const int, const char *, const char *, int);
extern char *delegate_real_getcwd(const char *, const int, const char *, char *, size_t);
extern int delegate_real_ftruncate(const char *, const int, const char *, int, off_t);
extern int delegate_real_fsync(const char *, const int, const char *, int);
extern pid_t delegate_real_fork(const char *, const int, const char *);
extern int delegate_real_mkstemp(const char *, const int, const char *, char *);
extern int delegate_real_mkostemp(const char *, const int, const char *, char *, int);
extern int delegate_real_unlink(const char *, const int, const char *, const char *);
extern off_t delegate_real_lseek(const char *, const int, const char *, int, off_t, int);
extern int delegate_real_close(const char *, const int, const char *, int);
extern int delegate_real_dup(const char *, const int, const char *, int);
extern int delegate_real_dup2(const char *, const int, const char *, int, int);
extern ssize_t delegate_real_read(const char *, const int, const char *, int, void *, size_t);
extern ssize_t delegate_real_write(const char *, const int, const char *, int, const void *, size_t);
extern uid_t delegate_real_geteuid(const char *, const int, const char *);
extern uid_t delegate_real_getuid(const char *, const int, const char *);
extern gid_t delegate_real_getgid(const char *, const int, const char *);
extern gid_t delegate_real_getegid(const char *, const int, const char *);
extern int delegate_real_setresuid(const char *, const int, const char *, uid_t, uid_t, uid_t);
extern int delegate_real_setresgid(const char *, const int, const char *, gid_t, gid_t, gid_t);
extern pid_t delegate_real_getpid(const char *, const int, const char *);
extern int delegate_real_kill(const char *, const int, const char *, pid_t, int);
extern int delegate_real_pipe(const char *, const int, const char *, int[2]);
extern int delegate_real_pipe2(const char *, const int, const char *, int[2], int);
extern int delegate_real_setpgid(const char *, const int, const char *, pid_t, pid_t);
extern int delegate_real_execve(const char *, const int, const char *, const char *, char *const[], char *const[]);
extern ssize_t delegate_real_readlink(const char *, const int, const char *, const char *, char *, size_t);
extern int delegate_real_usleep(const char *, const int, const char *, useconds_t);
extern int delegate_real_sched_yield(const char *, const int, const char *);
extern int delegate_real_rmdir(const char *, const int, const char *, const char *);
extern int delegate_real_isatty(const char *, const int, const char *, int);
extern int delegate_real_gethostname(const char *, const int, const char *, char *, size_t);
extern long delegate_real_syscall(const char *, const int, const char *, long, intptr_t, intptr_t, intptr_t, intptr_t,
                                  intptr_t);
extern int delegate_real_chown(const char *, const int, const char *, const char *, uid_t, gid_t);

class Mock_unistd
{
  public:
    MOCK_METHOD(int, access, (const char *, const int, const char *, const char *, int));
    MOCK_METHOD(char *, getcwd, (const char *, const int, const char *, char *, size_t));
    MOCK_METHOD(int, ftruncate, (const char *, const int, const char *, int, off_t));
    MOCK_METHOD(int, fsync, (const char *, const int, const char *, int));
    MOCK_METHOD(pid_t, fork, (const char *, const int, const char *));
    MOCK_METHOD(int, mkstemp, (const char *, const int, const char *, char *));
    MOCK_METHOD(int, mkostemp, (const char *, const int, const char *, char *, int));
    MOCK_METHOD(int, unlink, (const char *, const int, const char *, const char *));
    MOCK_METHOD(off_t, lseek, (const char *, const int, const char *, int, off_t, int));
    MOCK_METHOD(int, close, (const char *, const int, const char *, int));
    MOCK_METHOD(int, dup, (const char *, const int, const char *, int));
    MOCK_METHOD(int, dup2, (const char *, const int, const char *, int, int));
    MOCK_METHOD(ssize_t, read, (const char *, const int, const char *, int, void *, size_t));
    MOCK_METHOD(ssize_t, write, (const char *, const int, const char *, int, const void *, size_t));
    MOCK_METHOD(uid_t, geteuid, (const char *, const int, const char *));
    MOCK_METHOD(uid_t, getuid, (const char *, const int, const char *));
    MOCK_METHOD(gid_t, getgid, (const char *, const int, const char *));
    MOCK_METHOD(gid_t, getegid, (const char *, const int, const char *));
    MOCK_METHOD(int, setresuid, (const char *, const int, const char *, uid_t, uid_t, uid_t));
    MOCK_METHOD(int, setresgid, (const char *, const int, const char *, gid_t, gid_t, gid_t));
    MOCK_METHOD(pid_t, getpid, (const char *, const int, const char *));
    MOCK_METHOD(int, kill, (const char *, const int, const char *, pid_t, int));
    MOCK_METHOD(int, pipe, (const char *, const int, const char *, int[2]));
    MOCK_METHOD(int, pipe2, (const char *, const int, const char *, int[2], int));
    MOCK_METHOD(int, setpgid, (const char *, const int, const char *, pid_t, pid_t));
    MOCK_METHOD(int, execve, (const char *, const int, const char *, const char *, char *const[], char *const[]));
    MOCK_METHOD(ssize_t, readlink, (const char *, const int, const char *, const char *, char *, size_t));
    MOCK_METHOD(int, usleep, (const char *, const int, const char *, useconds_t));
    MOCK_METHOD(int, sched_yield, (const char *, const int, const char *));
    MOCK_METHOD(int, rmdir, (const char *, const int, const char *, const char *));
    MOCK_METHOD(int, isatty, (const char *, const int, const char *, int));
    MOCK_METHOD(int, gethostname, (const char *, const int, const char *, char *, size_t));
    MOCK_METHOD(long, syscall,
                (const char *, const int, const char *, long, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t));
    MOCK_METHOD(int, chown, (const char *, const int, const char *, const char *, uid_t, gid_t));

    Mock_unistd();
    virtual ~Mock_unistd();
};
    #else  // _WIN32
extern __int64 delegate_real__lseeki64(const char *, const int, const char *, int, __int64, int);
extern int delegate_real__close(const char *, const int, const char *, int);
extern int delegate_real__dup(const char *, const int, const char *, int);
extern int delegate_real__dup2(const char *, const int, const char *, int, int);
extern int delegate_real__read(const char *, const int, const char *, int, void *, unsigned int);
extern int delegate_real__write(const char *, const int, const char *, int, const void *, unsigned int);
extern int delegate_real__open_osfhandle(const char *, const int, const char *, intptr_t, int);
extern intptr_t delegate_real__get_osfhandle(const char *, const int, const char *, int);
extern int delegate_real__waccess(const char *, const int, const char *, const wchar_t *, int);
extern errno_t delegate_real__wsopen_s(const char *, const int, const char *, int *, const wchar_t *, int, int, int);

class Mock_unistd
{
  public:
    MOCK_METHOD(__int64, _lseeki64, (const char *, const int, const char *, int, __int64, int));
    MOCK_METHOD(int, _close, (const char *, const int, const char *, int));
    MOCK_METHOD(int, _dup, (const char *, const int, const char *, int));
    MOCK_METHOD(int, _dup2, (const char *, const int, const char *, int, int));
    MOCK_METHOD(int, _read, (const char *, const int, const char *, int, void *, unsigned int));
    MOCK_METHOD(int, _write, (const char *, const int, const char *, int, const void *, unsigned int));
    MOCK_METHOD(int, _open_osfhandle, (const char *, const int, const char *, intptr_t, int));
    MOCK_METHOD(intptr_t, _get_osfhandle, (const char *, const int, const char *, int));
    MOCK_METHOD(int, _waccess, (const char *, const int, const char *, const wchar_t *, int));
    MOCK_METHOD(errno_t, _wsopen_s, (const char *, const int, const char *, int *, const wchar_t *, int, int, int));

    Mock_unistd();
    virtual ~Mock_unistd();
};
    #endif // _WIN32

extern Mock_unistd *_mock_unistd;

#endif // _IN_OVERRIDE_HEADER_UNISTD_H || _IN_OVERRIDE_HEADER_IO_H

#endif // _MOCK_UNISTD_H
