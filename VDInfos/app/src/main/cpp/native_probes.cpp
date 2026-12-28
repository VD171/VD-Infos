/*
 * ======================================================================
 *  VD INFOS  ::  method debugger
 *  Read every device info by every method, then compare.
 *
 *  Copyright (C) 2026  VD171
 *  SPDX-License-Identifier: AGPL-3.0-or-later
 *
 *  Free software under the GNU AGPL v3 or later. NETWORK COPYLEFT: run a
 *  modified version, even as a service, and you MUST offer its source.
 *
 *  Site           : https://vd171.ru
 *  Site           : https://vd.priv8.ru
 *  Source         : https://github.com/VD171/VD-Infos
 *  GitHub         : @VD171 https://github.com/VD171
 *  XDA-Developers : @VD171 https://xdaforums.com/m/vd171.4699873/
 *  XDA thread     : https://xdaforums.com/t/VD-Infos.4097379/
 *  Telegram       : @VD_Priv8 https://t.me/VD_Priv8
 *  Channel        : @Priv8_VD https://t.me/Priv8_VD
 *  Discord        : @VD.Priv8 https://discord.com/users/1296831918989639721
 *  E-mail         : vd.priv8@pm.me
 * ======================================================================
 */

#include <jni.h>
#include <string>
#include <cstring>
#include <cerrno>
#include <unistd.h>
#include <fcntl.h>
#include <sys/uio.h>
#include <sys/utsname.h>
#include <sys/statvfs.h>
#include <sys/statfs.h>
#include <sys/mman.h>
#include <sys/system_properties.h>
#include <sstream>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include <sys/auxv.h>
#include <cctype>
#include <unordered_set>
#include <algorithm>
#include <csignal>
#include <csetjmp>
#include <pthread.h>
#include <sys/wait.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/syscall.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <dlfcn.h>
#include <vulkan/vulkan_core.h>
#include <link.h>
#include <elf.h>
#include <atomic>
#include <chrono>
#include <map>
#include <unordered_map>
#include <set>
#include <sys/sysmacros.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/xattr.h>
#include <netinet/in.h>
#include <poll.h>
#include <linux/netlink.h>
#include <linux/sock_diag.h>
#include <linux/rtnetlink.h>
#include <linux/inet_diag.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>

namespace {

jstring toJstring(JNIEnv* env, const std::string& s) {
    return env->NewStringUTF(s.c_str());
}

std::string readFileRaw(const char* path, size_t cap = 65536) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return std::string();
    std::string out;
    out.reserve(4096);
    char buf[4096];
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        out.append(buf, static_cast<size_t>(n));
        if (out.size() >= cap) break;
    }
    close(fd);
    return out;
}

std::string trimNul(std::string s) {
    while (!s.empty() && (s.back() == '\n' || s.back() == '\0')) s.pop_back();
    return s;
}

static std::string safeReadCStr(const char* p, bool* terminated, size_t cap = 4096) {
    if (terminated) *terminated = false;
    if (p == nullptr) return std::string();
    int fds[2];
    if (pipe2(fds, O_CLOEXEC) != 0) return std::string();
    std::string out;
    size_t off = 0;
    while (off < cap) {
        size_t want = cap - off;
        if (want > 512) want = 512;
        ssize_t n = write(fds[1], p + off, want);
        if (n <= 0) break;
        char tmp[512];
        ssize_t rd = read(fds[0], tmp, static_cast<size_t>(n));
        if (rd <= 0) break;
        for (ssize_t i = 0; i < rd; ++i) {
            if (tmp[i] == '\0') {
                if (terminated) *terminated = true;
                close(fds[0]); close(fds[1]);
                return out;
            }
            out.push_back(tmp[i]);
        }
        off += static_cast<size_t>(rd);
        if (rd < n) break;
    }
    close(fds[0]); close(fds[1]);
    return out;
}

static void propCallback(void* cookie, const char* , const char* value,
                         uint32_t ) {
    if (value != nullptr) static_cast<std::string*>(cookie)->assign(value);
}

jstring nSysProp(JNIEnv* env, jobject, jstring jkey) {
    const char* key = env->GetStringUTFChars(jkey, nullptr);
    std::string value;
    const prop_info* pi = (key != nullptr) ? __system_property_find(key) : nullptr;
    if (pi != nullptr) __system_property_read_callback(pi, propCallback, &value);
    env->ReleaseStringUTFChars(jkey, key);
    if (value.empty()) return nullptr;
    return toJstring(env, value);
}

jstring nUname(JNIEnv* env, jobject) {
    struct utsname u {};
    if (uname(&u) != 0) return nullptr;
    std::string s = std::string(u.sysname) + "\t" + u.nodename + "\t" +
                    u.release + "\t" + u.version + "\t" + u.machine;
    return toJstring(env, s);
}

jstring nHostname(JNIEnv* env, jobject) {
    char host[256] = {0};
    if (gethostname(host, sizeof(host) - 1) != 0) return nullptr;
    return toJstring(env, std::string(host));
}

jstring nIfaceMac(JNIEnv* env, jobject, jstring jname) {
    const char* name = env->GetStringUTFChars(jname, nullptr);
    std::string path = std::string("/sys/class/net/") + name + "/address";
    env->ReleaseStringUTFChars(jname, name);
    std::string mac = trimNul(readFileRaw(path.c_str(), 64));
    if (mac.empty()) return nullptr;
    return toJstring(env, mac);
}

jstring nSysPropClassic(JNIEnv* env, jobject, jstring jkey) {
    const char* key = env->GetStringUTFChars(jkey, nullptr);
    char buf[PROP_VALUE_MAX] = {0};
    int n = __system_property_get(key, buf);
    env->ReleaseStringUTFChars(jkey, key);
    if (n <= 0) return nullptr;
    if (strstr(buf, "__system_property_read_callback") != nullptr) {
        return env->NewStringUTF("TOO_LONG_FOR_92B_API");
    }
    return env->NewStringUTF(buf);
}

jstring nExec(JNIEnv* env, jobject, jstring jcmd, jint cap) {
    const char* cmd = env->GetStringUTFChars(jcmd, nullptr);
    size_t limit = cap > 0 ? static_cast<size_t>(cap) : 8192;
    std::string full = "{ " + std::string(cmd) + " ; } 2>&1";
    env->ReleaseStringUTFChars(jcmd, cmd);

    FILE* f = popen(full.c_str(), "r");
    if (f == nullptr) return env->NewStringUTF("POPEN_FAILED");

    std::string data;
    char buf[4096];
    size_t n;
    while (data.size() < limit && (n = fread(buf, 1, sizeof(buf), f)) > 0) {
        data.append(buf, n);
    }
    int rc = pclose(f);

    while (!data.empty() && (data.back() == '\n' || data.back() == '\r' ||
                             data.back() == ' '  || data.back() == '\t')) {
        data.pop_back();
    }
    if (!data.empty()) return env->NewStringUTF(data.c_str());
    if (rc == -1)              return env->NewStringUTF("NO_STATUS");
    if (WIFSIGNALED(rc))       return env->NewStringUTF(
                                   ("SIGNAL:" + std::to_string(WTERMSIG(rc))).c_str());
    if (WIFEXITED(rc) && WEXITSTATUS(rc) != 0)
        return env->NewStringUTF(("EXIT:" + std::to_string(WEXITSTATUS(rc))).c_str());
    return env->NewStringUTF("");
}

jstring nReadFile(JNIEnv* env, jobject, jstring jpath, jint cap) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    std::string data = readFileRaw(path, cap > 0 ? static_cast<size_t>(cap) : 65536);
    env->ReleaseStringUTFChars(jpath, path);
    if (data.empty()) return nullptr;
    return toJstring(env, data);
}

jstring nReadFileOrReason(JNIEnv* env, jobject, jstring jpath, jint cap) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    size_t limit = cap > 0 ? static_cast<size_t>(cap) : 65536;
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    std::string out;
    if (fd < 0) {
        switch (errno) {
            case EACCES:  out = "EACCES";  break;
            case ENOENT:  out = "ENOENT";  break;
            case EPERM:   out = "EPERM";   break;
            case EISDIR:  out = "EISDIR";  break;
            case ENOTDIR: out = "ENOTDIR"; break;
            case ELOOP:   out = "ELOOP";   break;
            case ENXIO:   out = "ENXIO";   break;
            case EINVAL:  out = "EINVAL";  break;
            default:      out = "errno=" + std::to_string(errno); break;
        }
    } else {
        std::string data;
        char buf[4096];
        ssize_t n;
        while (data.size() < limit && (n = read(fd, buf, sizeof(buf))) > 0) {
            data.append(buf, static_cast<size_t>(n));
        }
        close(fd);
        out = data.empty() ? "(empty)" : data;
    }
    env->ReleaseStringUTFChars(jpath, path);
    return toJstring(env, out);
}

jboolean nExists(JNIEnv* env, jobject, jstring jpath) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    int r = access(path, F_OK);
    env->ReleaseStringUTFChars(jpath, path);
    return r == 0 ? JNI_TRUE : JNI_FALSE;
}

#ifndef __NR_openat2
#define __NR_openat2 437
#endif
#ifndef __NR_faccessat2
#define __NR_faccessat2 439
#endif
#if defined(__NR_newfstatat)
#define VD_NR_FSTATAT __NR_newfstatat
#define VD_FSTATAT_NAME "newfstatat"
#else
#define VD_NR_FSTATAT __NR_fstatat64
#define VD_FSTATAT_NAME "fstatat64"
#endif

static long kernelCall(long nr, long a, long b, long c, long d, long e = 0) {
#if defined(__aarch64__)
    register long x8 asm("x8") = nr;
    register long x0 asm("x0") = a;
    register long x1 asm("x1") = b;
    register long x2 asm("x2") = c;
    register long x3 asm("x3") = d;
    register long x4 asm("x4") = e;
    asm volatile("svc 0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3), "r"(x4) : "memory", "cc");
    return x0;
#elif defined(__arm__)
    register long r5 asm("r5") = nr;
    register long r0 asm("r0") = a;
    register long r1 asm("r1") = b;
    register long r2 asm("r2") = c;
    register long r3 asm("r3") = d;
    register long r4 asm("r4") = e;
    asm volatile("mov ip, r7\n mov r7, r5\n svc 0\n mov r7, ip" : "+r"(r0) : "r"(r5), "r"(r1), "r"(r2), "r"(r3), "r"(r4) : "memory", "cc", "ip");
    return r0;
#elif defined(__x86_64__)
    long ret;
    register long r10 asm("r10") = d;
    register long r8 asm("r8") = e;
    asm volatile("syscall" : "=a"(ret) : "a"(nr), "D"(a), "S"(b), "d"(c), "r"(r10), "r"(r8) : "rcx", "r11", "memory", "cc");
    return ret;
#else
    long ret;
    asm volatile("int $0x80" : "=a"(ret) : "a"(nr), "b"(a), "c"(b), "d"(c), "S"(d), "D"(e) : "memory", "cc");
    return ret;
#endif
}

static __thread sigjmp_buf g_sysJmp;
static __thread volatile sig_atomic_t g_sysArmed = 0;
static std::atomic<int> g_sysArmedThreads{0};
static struct sigaction g_sysPrevious;
static pthread_once_t g_sysOnce = PTHREAD_ONCE_INIT;

static void sigsysTrap(int sig, siginfo_t* info, void* context) {
    if (g_sysArmedThreads.load(std::memory_order_relaxed) > 0 && g_sysArmed) {
        g_sysArmed = 0;
        siglongjmp(g_sysJmp, 1);
    }
    if (g_sysPrevious.sa_flags & SA_SIGINFO) {
        if (g_sysPrevious.sa_sigaction != nullptr) g_sysPrevious.sa_sigaction(sig, info, context);
        return;
    }
    if (g_sysPrevious.sa_handler == SIG_IGN) return;
    if (g_sysPrevious.sa_handler != SIG_DFL) { g_sysPrevious.sa_handler(sig); return; }
    struct sigaction standard {};
    standard.sa_handler = SIG_DFL;
    sigemptyset(&standard.sa_mask);
    sigaction(sig, &standard, nullptr);
    raise(sig);
}

static void installSigsys() {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = sigsysTrap;
    sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSYS, &sa, &g_sysPrevious);
}

static void onSigsys(int) { _exit(2); }

static int rawSyscallGuarded(long* out, long nr, long a0, long a1, long a2, long a3, long a4 = 0) {
    pthread_once(&g_sysOnce, installSigsys);
    if (sigsetjmp(g_sysJmp, 1) != 0) { g_sysArmedThreads.fetch_sub(1); return 1; }
    g_sysArmedThreads.fetch_add(1);
    g_sysArmed = 1;
    errno = 0;
    long r = kernelCall(nr, a0, a1, a2, a3, a4);
    g_sysArmed = 0;
    g_sysArmedThreads.fetch_sub(1);
    if (r < 0 && r >= -4095) { errno = static_cast<int>(-r); r = -1; }
    *out = r;
    return 0;
}

static std::string presenceOf(int ret, int err) {
    if (ret == 0) return "present";
    switch (err) {
        case ENOENT: case ENOTDIR: return "absent";
        case EACCES: case EPERM:   return "present(denied)";
        case ENOSYS:               return "n/a";
        default: return "errno" + std::to_string(err);
    }
}

jstring nStatPresence(JNIEnv* env, jobject, jstring jpath, jint method) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    std::string result;
    int ret = -1, err = 0;
    switch (method) {
        case 0: {
            using statx_fn = int (*)(int, const char*, int, unsigned, void*);
            static statx_fn statxp = reinterpret_cast<statx_fn>(dlsym(RTLD_DEFAULT, "statx"));
            if (!statxp) { result = "nosym"; break; }
            unsigned char buf[256];
            errno = 0;
            ret = statxp(AT_FDCWD, path, 0, 0x000007ffU, buf);
            result = presenceOf(ret, errno);
            break;
        }
        case 1: {
            struct stat st {};
            errno = 0;
            ret = fstatat(AT_FDCWD, path, &st, 0);
            result = presenceOf(ret, errno);
            break;
        }
        case 2: {
            errno = 0;
            ret = faccessat(AT_FDCWD, path, F_OK, 0);
            result = presenceOf(ret, errno);
            break;
        }
        case 3: {
            struct open_how_t { uint64_t flags; uint64_t mode; uint64_t resolve; } how {};
            how.flags = static_cast<uint64_t>(O_PATH | O_CLOEXEC);
            long fd = -1;
            int blocked = rawSyscallGuarded(&fd, __NR_openat2, AT_FDCWD,
                                            reinterpret_cast<long>(path),
                                            reinterpret_cast<long>(&how), sizeof(how));
            if (blocked) { result = "blocked"; break; }
            err = errno;
            if (fd >= 0) { close(static_cast<int>(fd)); result = "present"; }
            else result = presenceOf(-1, err);
            break;
        }
        case 4: {
            char lb[64];
            errno = 0;
            ssize_t n = readlinkat(AT_FDCWD, path, lb, sizeof(lb));
            err = errno;
            if (n >= 0 || err == EINVAL) result = "present";
            else result = presenceOf(-1, err);
            break;
        }
        case 5: {
            struct statvfs vf {};
            errno = 0;
            ret = statvfs(path, &vf);
            result = presenceOf(ret, errno);
            break;
        }
        case 6: {
            using stat64_fn = int (*)(const char*, void*);
            static stat64_fn s64 = reinterpret_cast<stat64_fn>(dlsym(RTLD_DEFAULT, "stat64"));
            if (!s64) { result = "nosym"; break; }
            unsigned char buf[256];
            errno = 0;
            ret = s64(path, buf);
            result = presenceOf(ret, errno);
            break;
        }
        case 7: {
            long r = -1;
            int blocked = rawSyscallGuarded(&r, __NR_faccessat2, AT_FDCWD,
                                            reinterpret_cast<long>(path), F_OK, 0);
            if (blocked) { result = "blocked"; break; }
            result = presenceOf(static_cast<int>(r), errno);
            break;
        }
        case 8: {
            struct stat st {};
            errno = 0;
            ret = stat(path, &st);
            result = presenceOf(ret, errno);
            break;
        }
        case 9: {
            struct stat st {};
            errno = 0;
            ret = lstat(path, &st);
            result = presenceOf(ret, errno);
            break;
        }
        case 10: {
            errno = 0;
            ret = access(path, F_OK);
            result = presenceOf(ret, errno);
            break;
        }
        case 11: {
            struct statfs sf {};
            errno = 0;
            ret = statfs(path, &sf);
            result = presenceOf(ret, errno);
            break;
        }
        case 12: {
            using lstat64_fn = int (*)(const char*, void*);
            static lstat64_fn l64 = reinterpret_cast<lstat64_fn>(dlsym(RTLD_DEFAULT, "lstat64"));
            if (!l64) { result = "nosym"; break; }
            unsigned char buf[256];
            errno = 0;
            ret = l64(path, buf);
            result = presenceOf(ret, errno);
            break;
        }
        case 13: {
            struct stat st {};
            errno = 0;
            ret = fstatat(AT_FDCWD, path, &st, AT_SYMLINK_NOFOLLOW);
            result = presenceOf(ret, errno);
            break;
        }
        case 14: {
            errno = 0;
            int fd = open(path, O_PATH | O_CLOEXEC);
            err = errno;
            if (fd >= 0) {
                struct stat st {};
                int fr = fstat(fd, &st);
                int fe = errno;
                close(fd);
                result = (fr == 0) ? "present" : presenceOf(-1, fe);
            } else {
                result = presenceOf(-1, err);
            }
            break;
        }
        case 15: {
            using eaccess_fn = int (*)(const char*, int);
            static eaccess_fn ea = reinterpret_cast<eaccess_fn>(dlsym(RTLD_DEFAULT, "euidaccess"));
            if (!ea) ea = reinterpret_cast<eaccess_fn>(dlsym(RTLD_DEFAULT, "eaccess"));
            if (!ea) { result = "nosym"; break; }
            errno = 0;
            ret = ea(path, F_OK);
            result = presenceOf(ret, errno);
            break;
        }
        case 16: {
            errno = 0;
            ret = faccessat(AT_FDCWD, path, F_OK, AT_EACCESS);
            result = presenceOf(ret, errno);
            break;
        }
        case 17: {
            using statfs64_fn = int (*)(const char*, void*);
            static statfs64_fn sf64 = reinterpret_cast<statfs64_fn>(dlsym(RTLD_DEFAULT, "statfs64"));
            if (!sf64) { result = "nosym"; break; }
            unsigned char buf[128];
            errno = 0;
            ret = sf64(path, buf);
            result = presenceOf(ret, errno);
            break;
        }
        case 18: {
            struct file_handle_t { unsigned int handle_bytes; int handle_type; unsigned char f_handle[128]; };
            using nth_fn = int (*)(int, const char*, void*, int*, int);
            static nth_fn nth = reinterpret_cast<nth_fn>(dlsym(RTLD_DEFAULT, "name_to_handle_at"));
            if (!nth) { result = "nosym"; break; }
            file_handle_t fh {};
            fh.handle_bytes = sizeof(fh.f_handle);
            int mount_id = 0;
            errno = 0;
            ret = nth(AT_FDCWD, path, &fh, &mount_id, 0);
            err = errno;
            if (ret == 0 || err == EOVERFLOW) result = "present";
            else result = presenceOf(-1, err);
            break;
        }
        case 19: {
            struct stat st {};
            long r = -1;
            int blocked = rawSyscallGuarded(&r, VD_NR_FSTATAT, AT_FDCWD,
                                            reinterpret_cast<long>(path),
                                            reinterpret_cast<long>(&st), 0);
            if (blocked) { result = "blocked"; break; }
            result = presenceOf(static_cast<int>(r), errno);
            break;
        }
        case 20: {
            struct stat st {};
            long r = -1;
            int blocked = rawSyscallGuarded(&r, VD_NR_FSTATAT, AT_FDCWD,
                                            reinterpret_cast<long>(path),
                                            reinterpret_cast<long>(&st), AT_SYMLINK_NOFOLLOW);
            if (blocked) { result = "blocked"; break; }
            result = presenceOf(static_cast<int>(r), errno);
            break;
        }
        case 21: {
            long r = -1;
            int blocked = rawSyscallGuarded(&r, __NR_faccessat, AT_FDCWD,
                                            reinterpret_cast<long>(path), F_OK, 0);
            if (blocked) { result = "blocked"; break; }
            result = presenceOf(static_cast<int>(r), errno);
            break;
        }
        case 22: {
            struct statfs sf {};
            long r = -1;
#if defined(__NR_statfs64)
            int blocked = rawSyscallGuarded(&r, __NR_statfs64, reinterpret_cast<long>(path),
                                            static_cast<long>(sizeof(sf)), reinterpret_cast<long>(&sf), 0);
#else
            int blocked = rawSyscallGuarded(&r, __NR_statfs, reinterpret_cast<long>(path),
                                            reinterpret_cast<long>(&sf), 0, 0);
#endif
            if (blocked) { result = "blocked"; break; }
            result = presenceOf(static_cast<int>(r), errno);
            break;
        }
        case 23: {
            unsigned char buf[256];
            long r = -1;
            int blocked = rawSyscallGuarded(&r, __NR_statx, AT_FDCWD,
                                            reinterpret_cast<long>(path), 0, 0x000007ffU,
                                            reinterpret_cast<long>(buf));
            if (blocked) { result = "blocked"; break; }
            result = presenceOf(static_cast<int>(r), errno);
            break;
        }
        case 24: {
            long fd = -1;
            int blocked = rawSyscallGuarded(&fd, __NR_openat, AT_FDCWD,
                                            reinterpret_cast<long>(path),
                                            O_PATH | O_CLOEXEC, 0);
            if (blocked) { result = "blocked"; break; }
            err = errno;
            if (fd >= 0) { close(static_cast<int>(fd)); result = "present"; }
            else result = presenceOf(-1, err);
            break;
        }
        case 25: {
            char lb[64];
            long r = -1;
            int blocked = rawSyscallGuarded(&r, __NR_readlinkat, AT_FDCWD,
                                            reinterpret_cast<long>(path),
                                            reinterpret_cast<long>(lb), sizeof(lb));
            if (blocked) { result = "blocked"; break; }
            err = errno;
            if (r >= 0 || err == EINVAL) result = "present";
            else result = presenceOf(-1, err);
            break;
        }
        default: result = "n/a";
    }
    env->ReleaseStringUTFChars(jpath, path);
    return toJstring(env, result);
}

jstring nReadlink(JNIEnv* env, jobject, jstring jpath) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    char buf[512] = {0};
    ssize_t n = readlink(path, buf, sizeof(buf) - 1);
    env->ReleaseStringUTFChars(jpath, path);
    if (n <= 0) return nullptr;
    return toJstring(env, std::string(buf, static_cast<size_t>(n)));
}

jstring nIds(JNIEnv* env, jobject) {
    std::string s = std::to_string(getuid()) + "\t" + std::to_string(geteuid()) + "\t" +
                    std::to_string(getgid()) + "\t" + std::to_string(getegid()) + "\t" +
                    std::to_string(getpid()) + "\t" + std::to_string(getppid());
    return toJstring(env, s);
}

jstring nStatfs(JNIEnv* env, jobject, jstring jpath) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    struct statvfs st {};
    int r = statvfs(path, &st);
    env->ReleaseStringUTFChars(jpath, path);
    if (r != 0) return nullptr;
    unsigned long long total = static_cast<unsigned long long>(st.f_blocks) * st.f_frsize;
    unsigned long long free_ = static_cast<unsigned long long>(st.f_bfree) * st.f_frsize;
    unsigned long long avail = static_cast<unsigned long long>(st.f_bavail) * st.f_frsize;
    std::string s = std::to_string(total) + "\t" + std::to_string(free_) + "\t" + std::to_string(avail);
    return toJstring(env, s);
}

jstring nArch(JNIEnv* env, jobject) {
#if defined(__aarch64__)
    return toJstring(env, "arm64-v8a");
#elif defined(__arm__)
    return toJstring(env, "armeabi-v7a");
#elif defined(__x86_64__)
    return toJstring(env, "x86_64");
#elif defined(__i386__)
    return toJstring(env, "x86");
#else
    return toJstring(env, "unknown");
#endif
}

namespace propscan {

constexpr const char* kDirTag  = "/dev/__properties__/";
constexpr uint32_t    kMagic   = 0x504f5250u;
constexpr uint32_t    kVersion = 0xfc6ed0abu;
constexpr uint32_t    kLongFlag = 1u << 16;
constexpr size_t      kAlign    = 4;
constexpr size_t      kBackup   = PROP_VALUE_MAX;

struct AreaHeader { uint32_t bytes_used, serial, magic, version, reserved[28]; };
struct TrieNode   { uint32_t namelen, prop, left, right, children; };
struct PropRecord { uint32_t serial; char value[PROP_VALUE_MAX]; };
constexpr size_t kLongOffsetPos = 56;

inline size_t alignUp(size_t v) { return (v + (kAlign - 1)) & ~(kAlign - 1); }
inline bool fits(size_t off, size_t need, size_t used) { return off <= used && used - off >= need; }

long holesInArea(const uint8_t* data, size_t used) {
    std::vector<uint8_t> live(used, 0);
    auto mark = [&](uint32_t off, size_t size) -> bool {
        if (size == 0) return true;
        if (off % kAlign || size % kAlign) return false;
        if (off > used || size > used - off) return false;
        std::fill(live.begin() + off, live.begin() + off + size, 1);
        return true;
    };
    auto cstrlen = [&](uint32_t off) -> long {
        if (off >= used) return -1;
        const void* z = memchr(data + off, 0, used - off);
        return z ? static_cast<long>(static_cast<const uint8_t*>(z) - (data + off)) : -1;
    };

    if (!fits(0, sizeof(TrieNode), used)) return -1;
    const auto* root = reinterpret_cast<const TrieNode*>(data);
    if (root->namelen != 0) return -1;
    if (!mark(0, sizeof(TrieNode)) || !mark(sizeof(TrieNode), kBackup)) return -1;

    std::unordered_set<uint32_t> seenNode, seenProp;
    std::vector<uint32_t> nstack, pstack;
    auto pushNode = [&](uint32_t o) { if (o && seenNode.insert(o).second) nstack.push_back(o); };
    auto pushProp = [&](uint32_t o) { if (o && seenProp.insert(o).second) pstack.push_back(o); };
    pushNode(root->left); pushNode(root->right); pushNode(root->children); pushProp(root->prop);

    while (!nstack.empty()) {
        uint32_t off = nstack.back(); nstack.pop_back();
        if (!fits(off, sizeof(TrieNode), used)) return -1;
        const auto* n = reinterpret_cast<const TrieNode*>(data + off);
        long nl = cstrlen(off + sizeof(TrieNode));
        if (nl < 0 || static_cast<uint32_t>(nl) != n->namelen) return -1;
        if (!mark(off, alignUp(sizeof(TrieNode) + n->namelen + 1))) return -1;
        pushNode(n->left); pushNode(n->right); pushNode(n->children); pushProp(n->prop);
    }
    while (!pstack.empty()) {
        uint32_t off = pstack.back(); pstack.pop_back();
        if (!fits(off, sizeof(PropRecord), used)) return -1;
        const auto* pr = reinterpret_cast<const PropRecord*>(data + off);
        long nl = cstrlen(off + sizeof(PropRecord));
        if (nl < 0) return -1;
        if (!mark(off, alignUp(sizeof(PropRecord) + nl + 1))) return -1;
        if (pr->serial & kLongFlag) {
            uint32_t rel; memcpy(&rel, pr->value + kLongOffsetPos, sizeof(rel));
            if (rel < sizeof(PropRecord)) return -1;
            uint32_t lo = off + rel;
            if (lo >= used) return -1;
            long vl = cstrlen(lo);
            if (vl < 0 || !mark(lo, alignUp(vl + 1))) return -1;
        }
    }

    long holes = 0;
    for (size_t i = 0; i < used; ) {
        if (live[i]) { ++i; continue; }
        size_t start = i;
        while (i < used && !live[i]) ++i;
        size_t len = i - start;
        if (start % kAlign || len < kAlign || len % kAlign) return -1;
        ++holes;
    }
    return holes;
}

std::string scan() {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    if (maps.empty()) return "AVAILABLE=0";

    int contexts = 0;
    long totalHoles = 0;
    std::vector<std::string> perCtx;
    std::unordered_set<std::string> seenCtx;

    size_t pos = 0;
    while (pos < maps.size()) {
        size_t eol = maps.find('\n', pos);
        if (eol == std::string::npos) eol = maps.size();
        std::string line = maps.substr(pos, eol - pos);
        pos = eol + 1;

        size_t tag = line.find(kDirTag);
        if (tag == std::string::npos) continue;
        std::string ctx = line.substr(tag + strlen(kDirTag));
        if (ctx == "properties_serial" || ctx == "property_info") continue;
        size_t sp = line.find(' ');
        if (sp == std::string::npos || sp + 1 >= line.size() || line[sp + 1] != 'r') continue;
        if (!seenCtx.insert(ctx).second) continue;

        char* dash = nullptr;
        unsigned long start = strtoul(line.c_str(), &dash, 16);
        if (!dash || *dash != '-') continue;
        unsigned long end = strtoul(dash + 1, nullptr, 16);
        if (end <= start) continue;
        size_t region = static_cast<size_t>(end - start);
        if (region < sizeof(AreaHeader)) continue;

        const auto* h = reinterpret_cast<const AreaHeader*>(static_cast<uintptr_t>(start));
        size_t dataMax = region - sizeof(AreaHeader);
        if (h->magic != kMagic || h->version != kVersion ||
            h->bytes_used > dataMax || h->bytes_used < sizeof(TrieNode) + kBackup) {
            continue;
        }
        long holes = holesInArea(reinterpret_cast<const uint8_t*>(h) + sizeof(AreaHeader), h->bytes_used);
        if (holes < 0) continue;
        ++contexts;
        if (holes > 0) {
            totalHoles += holes;
            perCtx.push_back(ctx + ": holes=" + std::to_string(holes));
        }
    }

    if (contexts == 0) return "AVAILABLE=0";
    std::ostringstream o;
    o << "AVAILABLE=1 CONTEXTS=" << contexts << " HOLES=" << totalHoles;
    for (const auto& c : perCtx) o << "\n" << c;
    return o.str();
}

}

jstring nPropAreaHoles(JNIEnv* env, jobject) {
    return toJstring(env, propscan::scan());
}

jboolean nRawExists(JNIEnv* env, jobject, jstring jpath) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    long r = -1, out = 0;
#if defined(SYS_faccessat)
    if (rawSyscallGuarded(&out, SYS_faccessat, AT_FDCWD, (long) path, F_OK, 0) == 0) r = out;
#else
    if (rawSyscallGuarded(&out, SYS_access, (long) path, F_OK, 0) == 0) r = out;
#endif
    env->ReleaseStringUTFChars(jpath, path);
    return r == 0 ? JNI_TRUE : JNI_FALSE;
}

#ifndef __NR_pidfd_open
#define __NR_pidfd_open 434
#endif
#ifndef __NR_close_range
#define __NR_close_range 436
#endif
#ifndef __NR_openat2
#define __NR_openat2 437
#endif
#ifndef __NR_faccessat2
#define __NR_faccessat2 439
#endif
#ifndef IOPRIO_WHO_USER
#define IOPRIO_WHO_USER 3
#endif
#ifndef __NR_ioprio_get
#if defined(__aarch64__)
#define __NR_ioprio_get 31
#elif defined(__arm__)
#define __NR_ioprio_get 315
#elif defined(__x86_64__)
#define __NR_ioprio_get 252
#elif defined(__i386__)
#define __NR_ioprio_get 290
#endif
#endif
#ifndef __NR_ioprio_set
#if defined(__aarch64__)
#define __NR_ioprio_set 30
#elif defined(__arm__)
#define __NR_ioprio_set 314
#elif defined(__x86_64__)
#define __NR_ioprio_set 251
#elif defined(__i386__)
#define __NR_ioprio_set 289
#endif
#endif

static void onFatalProbe(int) { _exit(2); }

static int syscallPresent(long nr) {
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        struct sigaction sa {};
        sa.sa_handler = onFatalProbe;
        sigemptyset(&sa.sa_mask);
        const int fatal[] = { SIGSYS, SIGSEGV, SIGBUS, SIGILL, SIGABRT };
        for (int s : fatal) sigaction(s, &sa, nullptr);
        errno = 0;
        long r = syscall(nr, -1, -1, -1, -1, -1, -1);
        _exit((r >= 0 || errno != ENOSYS) ? 1 : 0);
    }
    int st = 0;
    if (waitpid(pid, &st, 0) < 0) return -1;
    if (!WIFEXITED(st)) return -1;
    int code = WEXITSTATUS(st);
    return (code == 2) ? -1 : (code ? 1 : 0);
}

jstring nKernelSpoof(JNIEnv* env, jobject) {
    struct utsname u {};
    int maj = -1, min = -1;
    if (uname(&u) == 0) sscanf(u.release, "%d.%d", &maj, &min);
    struct Probe { const char* name; int major; int minor; long nr; };
    const Probe probes[] = {
        {"pidfd_open",  5, 3, __NR_pidfd_open},
        {"openat2",     5, 6, __NR_openat2},
        {"faccessat2",  5, 8, __NR_faccessat2},
        {"close_range", 5, 9, __NR_close_range},
    };
    std::string claimed = (maj >= 0) ? (std::to_string(maj) + "." + std::to_string(min)) : "unknown";
    std::string contradict;
    int refused = 0;
    for (const auto& p : probes) {
        int present = syscallPresent(p.nr);
        if (present < 0) { refused++; continue; }
        if (present == 1) continue;
        bool claimedHasIt = (maj >= 0) && (maj > p.major || (maj == p.major && min >= p.minor));
        if (claimedHasIt) {
            if (!contradict.empty()) contradict += ",";
            contradict += std::string(p.name) + "(missing,claimed>=" + std::to_string(p.major) + "." +
                          std::to_string(p.minor) + ")";
        }
    }
    const int total = (int) (sizeof(probes) / sizeof(probes[0]));
    std::string verdict;
    if (!contradict.empty()) verdict = "SPOOF version_downgrade=" + contradict;
    else if (refused == total) verdict = "no_answer";
    else verdict = "coherent";
    if (refused > 0 && refused < total) verdict += " refused=" + std::to_string(refused);
    return toJstring(env, "uname=" + claimed + " " + verdict);
}

jstring nGetGroups(JNIEnv* env, jobject) {
    int n = getgroups(0, nullptr);
    if (n < 0) return toJstring(env, "err");
    if (n == 0) return toJstring(env, "");
    std::vector<gid_t> g(static_cast<size_t>(n));
    int r = getgroups(n, g.data());
    if (r < 0) return toJstring(env, "err");
    std::sort(g.begin(), g.end());
    std::string out;
    for (gid_t x : g) { if (!out.empty()) out += ","; out += std::to_string(x); }
    return toJstring(env, out);
}

jstring nAtexitDrift(JNIEnv* env, jobject) {
    const char* syms[] = {"__cxa_atexit", "__cxa_finalize", "__cxa_thread_atexit_impl"};
    std::string out;
    for (const char* s : syms) {
        void* p = dlsym(RTLD_DEFAULT, s);
        if (p == nullptr) continue;
        Dl_info info {};
        if (dladdr(p, &info) == 0 || info.dli_fname == nullptr) continue;
        bool ok = false;
        std::string owner = safeReadCStr(info.dli_fname, &ok);
        if (!ok) continue;
        if (owner.find("libc.so") == std::string::npos) {
            if (!out.empty()) out += " ";
            out += std::string(s) + "@" + owner;
        }
    }
    return toJstring(env, out.empty() ? std::string("clean") : ("DRIFT " + out));
}

jstring nSelfPath(JNIEnv* env, jobject) {
    Dl_info info {};
    if (dladdr(reinterpret_cast<void*>(&nSelfPath), &info) == 0 || info.dli_fname == nullptr)
        return env->NewStringUTF("");
    bool ok = false;
    std::string name = safeReadCStr(info.dli_fname, &ok);
    if (!ok) return env->NewStringUTF("<unreadable-name>");
    return toJstring(env, name);
}

jstring nLibcIdentity(JNIEnv* env, jobject) {
    void* sym = dlsym(RTLD_DEFAULT, "__cxa_atexit");
    Dl_info info {};
    if (sym == nullptr || dladdr(sym, &info) == 0 || info.dli_fname == nullptr)
        return toJstring(env, "n/a (libc entry not resolvable)");
    std::string path(info.dli_fname);
    std::string base = path.substr(path.find_last_of('/') + 1);
    if (base != "libc.so")
        return toJstring(env, "n/a (entry not in libc.so)");
    struct stat st {};
    if (stat(path.c_str(), &st) != 0)
        return toJstring(env, "n/a (cannot stat libc)");
    unsigned long long fileIno = (unsigned long long) st.st_ino;
    unsigned fileMaj = major(st.st_dev), fileMin = minor(st.st_dev);
    unsigned long long addr = (unsigned long long) reinterpret_cast<uintptr_t>(sym);
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    std::string mapline;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t eol = maps.find('\n', pos);
        if (eol == std::string::npos) eol = maps.size();
        std::string line = maps.substr(pos, eol - pos);
        pos = eol + 1;
        unsigned long long s = 0, e = 0;
        if (sscanf(line.c_str(), "%llx-%llx", &s, &e) == 2 && addr >= s && addr < e) { mapline = line; break; }
    }
    if (mapline.empty())
        return toJstring(env, "n/a (no mapping for libc entry)");
    char perms[8] = {0}; unsigned long long off = 0, ino = 0; unsigned maj = 0, mn = 0;
    int n = sscanf(mapline.c_str(), "%*llx-%*llx %7s %llx %x:%x %llu", perms, &off, &maj, &mn, &ino);
    if (n < 5)
        return toJstring(env, "n/a (map parse failed)");
    if (ino == fileIno && maj == fileMaj && mn == fileMin)
        return toJstring(env, "clean");
    return toJstring(env, "mapping dev=" + std::to_string(maj) + ":" + std::to_string(mn) + " inode=" + std::to_string(ino) +
        " != file dev=" + std::to_string(fileMaj) + ":" + std::to_string(fileMin) + " inode=" + std::to_string(fileIno));
}

jstring nStatOwner(JNIEnv* env, jobject, jstring jpath) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    struct stat st {};
    int r = stat(path, &st);
    env->ReleaseStringUTFChars(jpath, path);
    if (r != 0) return nullptr;
    return toJstring(env, std::to_string(st.st_uid) + "\t" + std::to_string(st.st_gid));
}

jstring nStatMode(JNIEnv* env, jobject, jstring jpath) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    struct stat st {};
    int r = stat(path, &st);
    env->ReleaseStringUTFChars(jpath, path);
    if (r != 0) return nullptr;
    return toJstring(env, std::to_string(st.st_uid) + "\t" + std::to_string(st.st_gid) + "\t" +
                          std::to_string(static_cast<unsigned>(st.st_mode)));
}

static bool diskFuncBytes(const char* lib, const char* sym, uint8_t* out, size_t n, uint64_t* outVaddr = nullptr) {
    int fd = open(lib, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return false;
    bool ok = false;
    do {
        Elf64_Ehdr eh{};
        if (pread(fd, &eh, sizeof(eh), 0) != (ssize_t) sizeof(eh)) break;
        if (memcmp(eh.e_ident, ELFMAG, SELFMAG) != 0 || eh.e_ident[EI_CLASS] != ELFCLASS64) break;
        std::vector<Elf64_Shdr> sh(eh.e_shnum);
        if (pread(fd, sh.data(), sizeof(Elf64_Shdr) * eh.e_shnum, eh.e_shoff) !=
            (ssize_t) (sizeof(Elf64_Shdr) * eh.e_shnum)) break;
        int dynsym = -1, dynstr = -1;
        for (int i = 0; i < eh.e_shnum; i++)
            if (sh[i].sh_type == SHT_DYNSYM) { dynsym = i; dynstr = (int) sh[i].sh_link; }
        if (dynsym < 0 || dynstr < 0 || dynstr >= eh.e_shnum) break;
        std::vector<Elf64_Phdr> ph(eh.e_phnum);
        if (pread(fd, ph.data(), sizeof(Elf64_Phdr) * eh.e_phnum, eh.e_phoff) !=
            (ssize_t) (sizeof(Elf64_Phdr) * eh.e_phnum)) break;
        std::string str(sh[dynstr].sh_size, '\0');
        if (pread(fd, &str[0], sh[dynstr].sh_size, sh[dynstr].sh_offset) != (ssize_t) sh[dynstr].sh_size) break;
        size_t cnt = sh[dynsym].sh_size / sizeof(Elf64_Sym);
        uint64_t vaddr = 0;
        for (size_t i = 0; i < cnt && !vaddr; i++) {
            Elf64_Sym s{};
            if (pread(fd, &s, sizeof(s), sh[dynsym].sh_offset + i * sizeof(s)) != (ssize_t) sizeof(s)) continue;
            if (s.st_value == 0 || s.st_name >= str.size()) continue;
            if (strcmp(str.c_str() + s.st_name, sym) == 0) vaddr = s.st_value;
        }
        if (!vaddr) break;
        if (outVaddr) *outVaddr = vaddr;
        for (auto& p : ph) {
            if (p.p_type == PT_LOAD && vaddr >= p.p_vaddr && vaddr < p.p_vaddr + p.p_filesz) {
                if (pread(fd, out, n, (off_t) (vaddr - p.p_vaddr + p.p_offset)) == (ssize_t) n) ok = true;
                break;
            }
        }
    } while (false);
    close(fd);
    return ok;
}

#if defined(__aarch64__)
static bool arm64Trampoline(const uint32_t* c) {
    uint32_t w = c[0];
    if ((w & 0xFC000000u) == 0x14000000u) return true;
    if ((w & 0xFF000000u) == 0x58000000u) { uint32_t rt = w & 0x1F; if (rt == 16 || rt == 17) return true; }
    if (w == 0xD61F0200u || w == 0xD61F0220u) return true;
    return false;
}
#endif

static size_t safeReadableLen(const char* p, size_t max) {
    if (p == nullptr || max == 0) return 0;
    int fds[2];
    if (pipe(fds) != 0) return 0;
    fcntl(fds[1], F_SETFL, O_NONBLOCK);
    const size_t pg = (size_t) sysconf(_SC_PAGESIZE);
    if (max > 4096) max = 4096;
    size_t total = 0;
    while (total < max) {
        const uintptr_t at = reinterpret_cast<uintptr_t>(p + total);
        size_t chunk = pg - (at % pg);
        if (chunk > max - total) chunk = max - total;
        ssize_t n = write(fds[1], p + total, chunk);
        if (n <= 0) break;
        const bool nul = memchr(p + total, 0, (size_t) n) != nullptr;
        total += (size_t) n;
        if (nul || (size_t) n < chunk) break;
    }
    close(fds[0]);
    close(fds[1]);
    return total;
}

static bool safeContains(const char* p, const char* needle) {
    size_t n = safeReadableLen(p, 4096);
    if (n == 0) return false;
    size_t sl = strnlen(p, n), sn = strlen(needle);
    return sl >= sn && sn > 0 && memmem(p, sl, needle, sn) != nullptr;
}

struct LibBaseCtx { const char* soname; uintptr_t base; };
static int libBaseCb(struct dl_phdr_info* info, size_t, void* data) {
    auto* c = reinterpret_cast<LibBaseCtx*>(data);
    if (safeContains(info->dlpi_name, c->soname)) { c->base = (uintptr_t) info->dlpi_addr; return 1; }
    return 0;
}
static uintptr_t libLoadBias(const char* soname) {
    LibBaseCtx c{soname, 0};
    dl_iterate_phdr(libBaseCb, &c);
    return c.base;
}

struct HookTarget { const char* display; const char* sym; const char* soname; const char* const* libs; };

jstring nInlineHookScan(JNIEnv* env, jobject) {
    static const char* kLibc[] = {"/apex/com.android.runtime/lib64/bionic/libc.so",
                                  "/apex/com.android.runtime/lib/bionic/libc.so", nullptr};
    static const char* kBinder[] = {"/system/lib64/libbinder.so", "/system/lib/libbinder.so", nullptr};
    static const char* kGui[] = {"/system/lib64/libgui.so", "/system/lib/libgui.so", nullptr};
    static const HookTarget targets[] = {
        {"access", "access", nullptr, kLibc},
        {"faccessat", "faccessat", nullptr, kLibc},
        {"stat", "stat", nullptr, kLibc},
        {"lstat", "lstat", nullptr, kLibc},
        {"open", "open", nullptr, kLibc},
        {"openat", "openat", nullptr, kLibc},
        {"syscall", "syscall", nullptr, kLibc},
        {"getifaddrs", "getifaddrs", nullptr, kLibc},
        {"newfstatat", "newfstatat", nullptr, kLibc},
        {"fstatat", "fstatat", nullptr, kLibc},
        {"statx", "statx", nullptr, kLibc},
        {"bpbinder_transact", "_ZN7android8BpBinder8transactEjRKNS_6ParcelEPS1_j", "libbinder.so", kBinder},
        {"bbinder_transact", "_ZN7android7BBinder8transactEjRKNS_6ParcelEPS1_j", "libbinder.so", kBinder},
        {"surface_setflags", "_ZN7android21SurfaceComposerClient11Transaction8setFlagsERKNS_2spINS_14SurfaceControlEEEjj", "libgui.so", kGui},
    };
    std::string detail;
    int hooked = 0;
    for (auto& t : targets) {
        uint8_t disk[16];
        uint64_t vaddr = 0;
        bool haveDisk = false;
        for (int l = 0; t.libs[l] && !haveDisk; l++) haveDisk = diskFuncBytes(t.libs[l], t.sym, disk, 16, &vaddr);
        void* addr = dlsym(RTLD_DEFAULT, t.sym);
        if (!addr && t.soname) {
            void* h = dlopen(t.soname, RTLD_NOLOAD | RTLD_NOW);
            if (h) addr = dlsym(h, t.sym);
        }
        if (!addr && t.soname && vaddr) {
            uintptr_t base = libLoadBias(t.soname);
            if (base) addr = reinterpret_cast<void*>(base + vaddr);
        }
        std::string st;
        if (!addr) {
            st = "nosym";
        } else {
            bool tramp = false;
#if defined(__aarch64__)
            tramp = arm64Trampoline(reinterpret_cast<const uint32_t*>(addr));
#endif
            bool diff = haveDisk && memcmp(addr, disk, 16) != 0;
            if (tramp) st = "trampoline";
            else if (diff) st = "patched";
            else if (!haveDisk) st = "clean?";
            else st = "clean";
            if (tramp || diff) hooked++;
        }
        if (!detail.empty()) detail += ",";
        detail += std::string(t.display) + ":" + st;
    }
    return toJstring(env, std::to_string(hooked) + "\t" + detail);
}

static int utf8Next(const unsigned char** pp, const unsigned char* end) {
    const unsigned char* p = *pp;
    unsigned char c = p[0];
    if (c < 0x80) { *pp = p + 1; return c; }
    if ((c & 0xE0) == 0xC0 && p + 1 < end && (p[1] & 0xC0) == 0x80) {
        *pp = p + 2; return ((c & 0x1F) << 6) | (p[1] & 0x3F);
    }
    if ((c & 0xF0) == 0xE0 && p + 2 < end && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80) {
        *pp = p + 3; return ((c & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
    }
    if ((c & 0xF8) == 0xF0 && p + 3 < end && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80 && (p[3] & 0xC0) == 0x80) {
        *pp = p + 4; return ((c & 0x07) << 18) | ((p[1] & 0x3F) << 12) | ((p[2] & 0x3F) << 6) | (p[3] & 0x3F);
    }
    *pp = p + 1; return -1;
}
static bool inRanges(int cp, const int* r, int n) {
    for (int i = 0; i + 1 < n; i += 2) if (cp >= r[i] && cp <= r[i + 1]) return true;
    return false;
}
static bool hasInvisible(const char* name, const int* ranges, int nr) {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(name);
    const unsigned char* end = p + strlen(name);
    while (p < end) {
        int cp = utf8Next(&p, end);
        if (cp > 0 && inRanges(cp, ranges, nr)) return true;
    }
    return false;
}
jstring nDirZeroWidth(JNIEnv* env, jobject, jstring jdir, jintArray jranges) {
    const char* dir = env->GetStringUTFChars(jdir, nullptr);
    int fd = open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    env->ReleaseStringUTFChars(jdir, dir);
    if (fd < 0) {
        std::string t = (errno == EACCES) ? "EACCES"
                      : (errno == ENOENT) ? "ENOENT"
                      : ("errno=" + std::to_string(errno));
        return toJstring(env, t);
    }
    struct linux_dirent64 {
        uint64_t d_ino; int64_t d_off; unsigned short d_reclen; unsigned char d_type; char d_name[];
    };
    jsize nr = env->GetArrayLength(jranges);
    jint* ranges = env->GetIntArrayElements(jranges, nullptr);
    char buf[8192];
    bool found = false;
    for (;;) {
        long n;
        if (rawSyscallGuarded(&n, SYS_getdents64, fd, (long) buf, sizeof(buf), 0) != 0) break;
        if (n <= 0) break;
        for (long off = 0; off < n;) {
            auto* d = reinterpret_cast<linux_dirent64*>(buf + off);
            if (hasInvisible(d->d_name, reinterpret_cast<const int*>(ranges), static_cast<int>(nr))) { found = true; break; }
            off += d->d_reclen;
        }
        if (found) break;
    }
    env->ReleaseIntArrayElements(jranges, ranges, JNI_ABORT);
    close(fd);
    return toJstring(env, found ? "1" : "0");
}

jstring nSockDiag(JNIEnv* env, jobject) {
    int fd = socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_SOCK_DIAG);
    if (fd < 0) {
        if (errno == EACCES || errno == EPERM) return toJstring(env, "denied");
        return toJstring(env, std::string("ERR(socket:") + std::to_string(errno) + ")");
    }
    struct Req { struct nlmsghdr nlh; struct inet_diag_req_v2 req; } r{};
    r.nlh.nlmsg_len = sizeof(r);
    r.nlh.nlmsg_type = SOCK_DIAG_BY_FAMILY;
    r.nlh.nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP;
    r.nlh.nlmsg_seq = 1;
    r.req.sdiag_family = AF_INET;
    r.req.sdiag_protocol = IPPROTO_TCP;
    r.req.idiag_states = 0xffffffffu;
    struct sockaddr_nl sa{};
    sa.nl_family = AF_NETLINK;
    ssize_t s = sendto(fd, &r, sizeof(r), 0,
                       reinterpret_cast<struct sockaddr*>(&sa), sizeof(sa));
    if (s < 0) {
        int e = errno; close(fd);
        if (e == EACCES || e == EPERM) return toJstring(env, "denied");
        return toJstring(env, std::string("ERR(send:") + std::to_string(e) + ")");
    }
    struct pollfd pfd { fd, POLLIN, 0 };
    if (poll(&pfd, 1, 400) <= 0) { close(fd); return toJstring(env, "no-reply"); }
    char buf[8192];
    ssize_t got = recv(fd, buf, sizeof(buf), 0);
    close(fd);
    if (got < 0) {
        if (errno == EACCES || errno == EPERM) return toJstring(env, "denied");
        return toJstring(env, std::string("ERR(recv:") + std::to_string(errno) + ")");
    }
    int len = static_cast<int>(got);
    for (auto* h = reinterpret_cast<struct nlmsghdr*>(buf);
         NLMSG_OK(h, len); h = NLMSG_NEXT(h, len)) {
        if (h->nlmsg_type == NLMSG_ERROR) {
            auto* err = static_cast<struct nlmsgerr*>(NLMSG_DATA(h));
            if (err->error == -EACCES || err->error == -EPERM)
                return toJstring(env, "denied");
            return toJstring(env, std::string("nlerr:") + std::to_string(err->error));
        }
        if (h->nlmsg_type == SOCK_DIAG_BY_FAMILY) return toJstring(env, "leak");
        if (h->nlmsg_type == NLMSG_DONE) return toJstring(env, "leak-empty");
    }
    return toJstring(env, "leak-empty");
}

jstring nNetlinkRoute(JNIEnv* env, jobject) {
    int fd = socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC, NETLINK_ROUTE);
    if (fd < 0) {
        if (errno == EACCES || errno == EPERM) return toJstring(env, "denied");
        return toJstring(env, std::string("ERR(socket:") + std::to_string(errno) + ")");
    }
    struct Req { struct nlmsghdr nlh; struct rtgenmsg gen; } r{};
    r.nlh.nlmsg_len = sizeof(r);
    r.nlh.nlmsg_type = RTM_GETLINK;
    r.nlh.nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP;
    r.nlh.nlmsg_seq = 1;
    r.gen.rtgen_family = AF_PACKET;
    struct sockaddr_nl sa{};
    sa.nl_family = AF_NETLINK;
    ssize_t s = sendto(fd, &r, sizeof(r), 0,
                       reinterpret_cast<struct sockaddr*>(&sa), sizeof(sa));
    if (s < 0) {
        int e = errno; close(fd);
        if (e == EACCES || e == EPERM) return toJstring(env, "denied");
        return toJstring(env, std::string("ERR(send:") + std::to_string(e) + ")");
    }
    struct pollfd pfd { fd, POLLIN, 0 };
    if (poll(&pfd, 1, 400) <= 0) { close(fd); return toJstring(env, "no-reply"); }
    char buf[8192];
    ssize_t got = recv(fd, buf, sizeof(buf), 0);
    close(fd);
    if (got < 0) {
        if (errno == EACCES || errno == EPERM) return toJstring(env, "denied");
        return toJstring(env, std::string("ERR(recv:") + std::to_string(errno) + ")");
    }
    int len = static_cast<int>(got);
    for (auto* h = reinterpret_cast<struct nlmsghdr*>(buf);
         NLMSG_OK(h, len); h = NLMSG_NEXT(h, len)) {
        if (h->nlmsg_type == NLMSG_ERROR) {
            auto* err = static_cast<struct nlmsgerr*>(NLMSG_DATA(h));
            if (err->error == -EACCES || err->error == -EPERM)
                return toJstring(env, "denied");
            if (err->error == 0) return toJstring(env, "leak");
            return toJstring(env, std::string("nlerr:") + std::to_string(err->error));
        }
        if (h->nlmsg_type == RTM_NEWLINK) return toJstring(env, "leak");
        if (h->nlmsg_type == NLMSG_DONE) return toJstring(env, "leak-empty");
    }
    return toJstring(env, "leak-empty");
}

jstring nSetresuidKill(JNIEnv* env, jobject) {
#if !defined(__NR_setresuid)
    return toJstring(env, "restricted");
#else
    uid_t cur = getuid();
    if (cur == 0) return toJstring(env, "restricted");
    uid_t target = (cur > 10000) ? 10000 : (cur - 1);
    if (target >= cur) return toJstring(env, "restricted");
    pid_t pid = fork();
    if (pid < 0) return toJstring(env, "restricted");
    if (pid == 0) {
        struct sigaction sa {};
        sa.sa_handler = onSigsys;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGSYS, &sa, nullptr);
        errno = 0;
        long r = syscall(__NR_setresuid, (long) target, (long) target, (long) target);
        _exit(r == 0 ? 100 : 0);
    }
    int st = 0;
    while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
    if (WIFSIGNALED(st) && WTERMSIG(st) == SIGKILL) return toJstring(env, "sigkill");
    if (WIFEXITED(st)) {
        int code = WEXITSTATUS(st);
        if (code == 0) return toJstring(env, "clean");
        if (code == 100) return toJstring(env, "success");
    }
    return toJstring(env, "restricted");
#endif
}

jstring nStatMeta(JNIEnv* env, jobject, jstring jpath) {
    const char* path = env->GetStringUTFChars(jpath, nullptr);
    struct stat st {};
    int r = stat(path, &st);
    env->ReleaseStringUTFChars(jpath, path);
    if (r != 0) return nullptr;
    return toJstring(env, std::to_string(static_cast<long long>(st.st_mtime)) + "\t" +
                              std::to_string(static_cast<long long>(st.st_size)));
}

jstring nGpuInfo(JNIEnv* env, jobject) {
    EGLDisplay dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (dpy == EGL_NO_DISPLAY) return nullptr;
    if (!eglInitialize(dpy, nullptr, nullptr)) return nullptr;
    const EGLint cfgAttr[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8,
        EGL_NONE,
    };
    EGLConfig cfg;
    EGLint num = 0;
    if (!eglChooseConfig(dpy, cfgAttr, &cfg, 1, &num) || num < 1) { eglTerminate(dpy); return nullptr; }
    const EGLint pbAttr[] = { EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE };
    EGLSurface surf = eglCreatePbufferSurface(dpy, cfg, pbAttr);
    if (surf == EGL_NO_SURFACE) { eglTerminate(dpy); return nullptr; }
    const EGLint ctxAttr[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
    EGLContext ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ctxAttr);
    if (ctx == EGL_NO_CONTEXT) { eglDestroySurface(dpy, surf); eglTerminate(dpy); return nullptr; }
    if (!eglMakeCurrent(dpy, surf, surf, ctx)) {
        eglDestroyContext(dpy, ctx); eglDestroySurface(dpy, surf); eglTerminate(dpy); return nullptr;
    }
    auto g = [](GLenum n) -> std::string {
        const GLubyte* s = glGetString(n);
        return s ? reinterpret_cast<const char*>(s) : std::string();
    };
    std::string out = g(GL_VENDOR) + "\t" + g(GL_RENDERER) + "\t" +
                      g(GL_VERSION) + "\t" + g(GL_SHADING_LANGUAGE_VERSION);
    eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroyContext(dpy, ctx);
    eglDestroySurface(dpy, surf);
    eglTerminate(dpy);
    return toJstring(env, out);
}

jstring nVulkanDevice(JNIEnv* env, jobject) {
    void* lib = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    if (lib == nullptr) return toJstring(env, "no-vulkan");
    auto fpCreate = reinterpret_cast<PFN_vkCreateInstance>(dlsym(lib, "vkCreateInstance"));
    auto fpEnum = reinterpret_cast<PFN_vkEnumeratePhysicalDevices>(dlsym(lib, "vkEnumeratePhysicalDevices"));
    auto fpProps = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(dlsym(lib, "vkGetPhysicalDeviceProperties"));
    auto fpDestroy = reinterpret_cast<PFN_vkDestroyInstance>(dlsym(lib, "vkDestroyInstance"));
    if (fpCreate == nullptr || fpEnum == nullptr || fpProps == nullptr) {
        dlclose(lib);
        return toJstring(env, "no-vulkan");
    }
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.apiVersion = VK_API_VERSION_1_0;
    VkInstanceCreateInfo ci{};
    ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ci.pApplicationInfo = &appInfo;
    VkInstance inst = VK_NULL_HANDLE;
    if (fpCreate(&ci, nullptr, &inst) != VK_SUCCESS || inst == VK_NULL_HANDLE) {
        dlclose(lib);
        return toJstring(env, "no-vulkan");
    }
    uint32_t count = 0;
    if (fpEnum(inst, &count, nullptr) != VK_SUCCESS || count == 0) {
        if (fpDestroy != nullptr) fpDestroy(inst, nullptr);
        dlclose(lib);
        return toJstring(env, "no-device");
    }
    if (count > 16) count = 16;
    std::vector<VkPhysicalDevice> devs(count, VK_NULL_HANDLE);
    fpEnum(inst, &count, devs.data());
    int gpu = 0, cpu = 0, other = 0;
    std::string names;
    for (uint32_t i = 0; i < count; i++) {
        if (devs[i] == VK_NULL_HANDLE) continue;
        VkPhysicalDeviceProperties p{};
        fpProps(devs[i], &p);
        switch (p.deviceType) {
            case VK_PHYSICAL_DEVICE_TYPE_CPU: cpu++; break;
            case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
            case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: gpu++; break;
            default: other++; break;
        }
        if (!names.empty()) names += ",";
        names += p.deviceName;
    }
    if (fpDestroy != nullptr) fpDestroy(inst, nullptr);
    dlclose(lib);
    std::string out = "n=" + std::to_string(count) + " gpu=" + std::to_string(gpu) +
                      " cpu=" + std::to_string(cpu) + " other=" + std::to_string(other) +
                      " [" + names + "]";
    return toJstring(env, out);
}

static void propListCb(void* cookie, const char* name, const char* value, uint32_t) {
    auto* out = static_cast<std::string*>(cookie);
    out->append(name ? name : "");
    out->push_back('\t');
    out->append(value ? value : "");
    out->push_back('\n');
}

static void propListEach(const prop_info* pi, void* cookie) {
    __system_property_read_callback(pi, propListCb, cookie);
}

jbyteArray nPropList(JNIEnv* env, jobject) {
    std::string out;
    __system_property_foreach(propListEach, &out);
    jbyteArray arr = env->NewByteArray(static_cast<jsize>(out.size()));
    if (arr == nullptr) return nullptr;
    env->SetByteArrayRegion(arr, 0, static_cast<jsize>(out.size()), reinterpret_cast<const jbyte*>(out.data()));
    return arr;
}

static bool pathAllowed(const char* p) {
    if (!p || !*p) return true;
    if (p[0] == '[') return true;
    if (std::strcmp(p, "linux-vdso.so.1") == 0) return true;
    static const char* ok[] = {"/system/", "/apex/", "/vendor/", "/product/", "/system_ext/",
                               "/data/app/", "/data/misc/apexdata/", "/data/dalvik-cache/", nullptr};
    for (int i = 0; ok[i]; i++) if (std::strncmp(p, ok[i], std::strlen(ok[i])) == 0) return true;
    if (std::strstr(p, "linker64") || std::strcmp(p, "libc.so") == 0 || std::strcmp(p, "libdl.so") == 0) return true;
    return false;
}

static const char* kDlNeedles[] = {"magisk", "zygisk", "lsposed", "riru", "frida",
                                   "substrate", "edxposed", "/data/adb", "memfd", "(deleted)", nullptr};

struct DlAcc { int nhits = 0; int noutside = 0; std::string hits; std::string outside; };

static int dlCb(struct dl_phdr_info* info, size_t, void* data) {
    DlAcc* a = static_cast<DlAcc*>(data);
    const char* raw = info->dlpi_name;
    size_t len = safeReadableLen(raw, 4096);
    if (raw != nullptr && len == 0) {
        a->noutside++;
        if (a->outside.size() < 400) { if (!a->outside.empty()) a->outside += "|"; a->outside += "<unreadable-name>"; }
        return 0;
    }
    std::string name = (raw && len) ? std::string(raw, len) : std::string();
    size_t z = name.find('\0');
    if (z != std::string::npos) name.resize(z);
    for (int i = 0; kDlNeedles[i]; i++) {
        if (name.find(kDlNeedles[i]) != std::string::npos) {
            if (!a->hits.empty()) a->hits += "|";
            a->hits += name; a->nhits++; break;
        }
    }
    if (!pathAllowed(name.c_str())) {
        a->noutside++;
        if (a->outside.size() < 400) { if (!a->outside.empty()) a->outside += "|"; a->outside += name; }
    }
    return 0;
}

jstring nDlPhdr(JNIEnv* env, jobject) {
    DlAcc a;
    dl_iterate_phdr(dlCb, &a);
    std::string out = std::to_string(a.nhits) + "\t" + (a.hits.empty() ? "-" : a.hits) + "\t" +
                      std::to_string(a.noutside) + "\t" + (a.outside.empty() ? "-" : a.outside);
    return toJstring(env, out);
}

struct LibRange { std::string name; uintptr_t execAddr; };

static int linkerCb(struct dl_phdr_info* info, size_t, void* data) {
    auto* v = static_cast<std::vector<LibRange>*>(data);
    const char* raw = info->dlpi_name;
    size_t len = safeReadableLen(raw, 4096);
    std::string nm = (raw && len) ? std::string(raw, len) : std::string();
    size_t z = nm.find('\0');
    if (z != std::string::npos) nm.resize(z);
    for (int i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)* p = &info->dlpi_phdr[i];
        if (p->p_type == PT_LOAD && (p->p_flags & PF_X)) {
            v->push_back({nm, static_cast<uintptr_t>(info->dlpi_addr) + p->p_vaddr});
            break;
        }
    }
    return 0;
}

jstring nLinkerMapsGap(JNIEnv* env, jobject) {
    std::vector<LibRange> libs;
    dl_iterate_phdr(linkerCb, &libs);
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    struct M { uintptr_t s, e; bool path; };
    std::vector<M> ranges;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t eol = maps.find('\n', pos);
        std::string line = maps.substr(pos, (eol == std::string::npos ? maps.size() : eol) - pos);
        pos = (eol == std::string::npos) ? maps.size() : eol + 1;
        uintptr_t s = 0, e = 0;
        char perms[8] = {0};
        if (sscanf(line.c_str(), "%lx-%lx %7s", &s, &e, perms) < 3) continue;
        ranges.push_back({s, e, line.find('/') != std::string::npos});
    }
    std::string hidden;
    int n = 0;
    for (auto& L : libs) {
        if (L.name.empty() || L.name.find("vdso") != std::string::npos ||
            L.name.find("/linker") != std::string::npos) continue;
        bool found = false, backed = false;
        for (auto& r : ranges)
            if (L.execAddr >= r.s && L.execAddr < r.e) { found = true; backed = r.path; break; }
        if (found && !backed) {
            std::string base = L.name;
            size_t s = base.rfind('/');
            if (s != std::string::npos) base = base.substr(s + 1);
            if (base.empty()) base = "<anon-lib>";
            if (!hidden.empty()) hidden += ",";
            hidden += base;
            n++;
        }
    }
    return toJstring(env, std::to_string(n) + "\t" + (hidden.empty() ? "clean" : hidden));
}

static bool portOpen(const char* ip, int port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return false;
    fcntl(fd, F_SETFL, O_NONBLOCK);
    struct sockaddr_in sa {};
    sa.sin_family = AF_INET;
    sa.sin_port = htons((uint16_t) port);
    sa.sin_addr.s_addr = inet_addr(ip);
    bool open = false;
    int r = connect(fd, reinterpret_cast<struct sockaddr*>(&sa), sizeof(sa));
    if (r == 0) open = true;
    else {
        struct pollfd pfd { fd, POLLOUT, 0 };
        if (poll(&pfd, 1, 250) > 0 && (pfd.revents & POLLOUT)) {
            int err = 0; socklen_t l = sizeof(err);
            getsockopt(fd, SOL_SOCKET, SO_ERROR, &err, &l);
            open = (err == 0);
        }
    }
    close(fd);
    return open;
}

jstring nFridaPorts(JNIEnv* env, jobject) {
    std::string out;
    int ports[] = {27042, 27043};
    for (int i = 0; i < 2; i++) {
        if (i) out += "\t";
        out += std::to_string(ports[i]) + ":" + (portOpen("127.0.0.1", ports[i]) ? "open" : "closed");
    }
    return toJstring(env, out);
}

static bool kernelTunnel(const std::string& name) {
    static const size_t stem = strlen("tunl");
    if (name.size() <= stem || name.rfind("tunl", 0) != 0) return false;
    return std::all_of(name.begin() + stem, name.end(), [](unsigned char c) { return isdigit(c) != 0; });
}

static void collectVpnIface(const std::string& name, std::set<std::string>& out) {
    static const char* pfx[] = {"tun", "ppp", "tap", "pptp"};
    if (kernelTunnel(name)) return;
    for (auto p : pfx) if (name.rfind(p, 0) == 0) { out.insert(name); return; }
}

static bool readNet(const char* path, std::string& out) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return false;
    out.clear();
    char buf[65536];
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) out.append(buf, (size_t) n);
    close(fd);
    return true;
}

jstring nProcNetScan(JNIEnv* env, jobject) {
    std::set<int> frida;
    const int fridaPorts[] = {27042, 27043};
    bool tcpReadable = false;
    for (const char* f : {"/proc/net/tcp", "/proc/net/tcp6"}) {
        std::string data;
        if (!readNet(f, data)) continue;
        tcpReadable = true;
        std::istringstream ls(data);
        std::string line;
        bool header = true;
        while (std::getline(ls, line)) {
            if (header) { header = false; continue; }
            std::istringstream is(line);
            std::string sl, local, rem, st;
            if (!(is >> sl >> local >> rem >> st)) continue;
            if (st != "0A") continue;
            size_t c = local.rfind(':');
            if (c == std::string::npos) continue;
            int port = (int) strtol(local.c_str() + c + 1, nullptr, 16);
            for (int fp : fridaPorts) if (port == fp) frida.insert(port);
        }
    }
    std::set<std::string> tun;
    bool ifReadable = false;
    std::string data;
    if (readNet("/proc/net/if_inet6", data)) {
        ifReadable = true;
        std::istringstream ls(data);
        std::string line;
        while (std::getline(ls, line)) {
            std::istringstream is(line);
            std::string a, b, cc, d, e, dev;
            if (is >> a >> b >> cc >> d >> e >> dev) collectVpnIface(dev, tun);
        }
    }
    if (readNet("/proc/net/route", data)) {
        ifReadable = true;
        std::istringstream ls(data);
        std::string line;
        bool header = true;
        while (std::getline(ls, line)) {
            if (header) { header = false; continue; }
            std::istringstream is(line);
            std::string ifc;
            if (is >> ifc) collectVpnIface(ifc, tun);
        }
    }
    if (readNet("/proc/net/dev", data)) {
        ifReadable = true;
        std::istringstream ls(data);
        std::string line;
        while (std::getline(ls, line)) {
            size_t c = line.find(':');
            if (c == std::string::npos) continue;
            std::string ifc = line.substr(0, c);
            size_t b = ifc.find_first_not_of(" \t");
            if (b == std::string::npos) continue;
            collectVpnIface(ifc.substr(b), tun);
        }
    }
    std::string out;
    if (!tcpReadable) out = "EACCES";
    else if (frida.empty()) out = "none";
    else { bool first = true; for (int p : frida) { if (!first) out += ","; out += std::to_string(p); first = false; } }
    out += "\t";
    if (!ifReadable) out += "EACCES";
    else if (tun.empty()) out += "none";
    else { bool first = true; for (auto& n : tun) { if (!first) out += ","; out += n; first = false; } }
    return toJstring(env, out);
}

static int pipePeek(unsigned long long addr, unsigned char* out, int n);

jstring nMapsDeletedExec(JNIEnv* env, jobject) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    int mdel = 0, mout = 0, mbenign = 0;
    std::string delhits, outhits;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t nl = maps.find('\n', pos);
        std::string line = maps.substr(pos, (nl == std::string::npos ? maps.size() : nl) - pos);
        pos = (nl == std::string::npos) ? maps.size() : nl + 1;
        size_t sp = line.find(' ');
        if (sp == std::string::npos || sp + 4 > line.size()) continue;
        if (line[sp + 3] != 'x') continue;
        bool wx = (line[sp + 2] == 'w');
        size_t slash = line.find('/');
        std::string pth = (slash != std::string::npos) ? line.substr(slash) : std::string();
        bool deleted = pth.find("(deleted)") != std::string::npos || pth.find("memfd:") != std::string::npos
                       || pth.find("/dev/ashmem") != std::string::npos;
        if (deleted) {
            bool isElf = false;
            if (line[sp + 1] == 'r') {
                unsigned long long start = std::strtoull(line.c_str(), nullptr, 16);
                if (start) {
                    unsigned char hdr[4];
                    if (pipePeek(start, hdr, 4) == 4 &&
                        hdr[0] == 0x7f && hdr[1] == 'E' && hdr[2] == 'L' && hdr[3] == 'F') isElf = true;
                }
            }
            if (wx || isElf) {
                mdel++;
                if (delhits.size() < 300) { if (!delhits.empty()) delhits += "|"; delhits += (isElf ? "ELF:" : "RWX:"); delhits += pth.empty() ? "<anon>" : pth; }
            } else {
                mbenign++;
            }
        } else if (!pth.empty() && pth[0] == '/' && !pathAllowed(pth.c_str())) {
            mout++;
            if (outhits.size() < 300) { if (!outhits.empty()) outhits += "|"; outhits += pth; }
        }
    }
    std::string out = std::to_string(mdel) + "\t" + (delhits.empty() ? "-" : delhits) + "\t" +
                      std::to_string(mout) + "\t" + (outhits.empty() ? "-" : outhits) + "\t" +
                      std::to_string(mbenign);
    return toJstring(env, out);
}

jstring nAnonExecElf(JNIEnv* env, jobject) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    int anonExec = 0, elfAnon = 0;
    std::string elfHits, anonExecHits;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t nl = maps.find('\n', pos);
        std::string line = maps.substr(pos, (nl == std::string::npos ? maps.size() : nl) - pos);
        pos = (nl == std::string::npos) ? maps.size() : nl + 1;
        size_t sp = line.find(' ');
        if (sp == std::string::npos || sp + 4 > line.size()) continue;
        char rp = line[sp + 1], xp = line[sp + 3];
        if (line.find('/', sp) != std::string::npos || line.find('[', sp) != std::string::npos) continue;
        unsigned long long start = std::strtoull(line.c_str(), nullptr, 16);
        unsigned long long end = 0;
        size_t dash = line.find('-');
        if (dash != std::string::npos) end = std::strtoull(line.c_str() + dash + 1, nullptr, 16);
        unsigned long long sz = (end > start) ? (end - start) : 0;
        bool isElf = false;
        if (rp == 'r' && start) {
            unsigned char hdr[4];
            if (pipePeek(start, hdr, 4) == 4 &&
                hdr[0] == 0x7f && hdr[1] == 'E' && hdr[2] == 'L' && hdr[3] == 'F') isElf = true;
        }
        char b[48];
        if (xp == 'x') {
            anonExec++;
            if (anonExecHits.size() < 220) { snprintf(b, sizeof(b), "0x%llx/%lluK", start, sz / 1024); if (!anonExecHits.empty()) anonExecHits += "|"; anonExecHits += b; }
        }
        if (isElf) {
            elfAnon++;
            if (elfHits.size() < 220) { snprintf(b, sizeof(b), "0x%llx/%lluK", start, sz / 1024); if (!elfHits.empty()) elfHits += "|"; elfHits += b; }
        }
    }
    std::string out = std::to_string(anonExec) + "\t" + std::to_string(elfAnon) + "\t" +
                      (elfHits.empty() ? "-" : elfHits) + "\t" + (anonExecHits.empty() ? "-" : anonExecHits);
    return toJstring(env, out);
}

static int pipePeek(unsigned long long addr, unsigned char* out, int n) {
    int pf[2];
    if (pipe(pf) != 0) return 0;
    fcntl(pf[1], F_SETFL, O_NONBLOCK);
    int got = 0;
    ssize_t w = write(pf[1], reinterpret_cast<const void*>(addr), (size_t) n);
    if (w > 0) { ssize_t r = read(pf[0], out, (size_t) w); if (r > 0) got = (int) r; }
    close(pf[0]); close(pf[1]);
    return got;
}

jstring nAnonElfStruct(JNIEnv* env, jobject) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    std::vector<std::pair<unsigned long long, std::string>> execAnon;
    std::vector<std::pair<unsigned long long, bool>> all;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t nl = maps.find('\n', pos);
        std::string line = maps.substr(pos, (nl == std::string::npos ? maps.size() : nl) - pos);
        pos = (nl == std::string::npos) ? maps.size() : nl + 1;
        size_t sp = line.find(' ');
        if (sp == std::string::npos || sp + 4 > line.size()) continue;
        unsigned long long start = std::strtoull(line.c_str(), nullptr, 16);
        if (!start) continue;
        char rp = line[sp + 1], xp = line[sp + 3];
        std::string tail = line.substr(sp);
        bool fileBacked = tail.find('/') != std::string::npos;
        bool anon = !fileBacked;
        all.push_back({start, rp == 'r'});
        if (xp == 'x' && anon) {
            std::string name = "(nameless)";
            size_t ap = line.find("[anon:", sp);
            if (ap != std::string::npos) { name = line.substr(ap); while (!name.empty() && (name.back()==' '||name.back()=='\r'||name.back()=='\t')) name.pop_back(); }
            execAnon.push_back({start, name});
        }
    }
    auto structElfNoMagic = [&](unsigned long long b) -> bool {
        unsigned char h[64] = {0};
        if (pipePeek(b, h, 64) < 64) return false;
        bool magic = (h[0] == 0x7f && h[1] == 'E' && h[2] == 'L' && h[3] == 'F');
        if (magic) return false;
        unsigned int e_machine = h[0x12] | (h[0x13] << 8);
        unsigned int e_ehsize = h[0x34] | (h[0x35] << 8);
        unsigned int e_phentsize = h[0x36] | (h[0x37] << 8);
        return e_machine == 0xB7 && e_ehsize == 64 && e_phentsize == 56;
    };
    int scrubbed = 0;
    std::string hits;
    for (auto& e : execAnon) {
        bool hit = structElfNoMagic(e.first);
        if (!hit) {
            auto it = std::lower_bound(all.begin(), all.end(), std::make_pair(e.first, false),
                                       [](const std::pair<unsigned long long,bool>&a, const std::pair<unsigned long long,bool>&b){ return a.first < b.first; });
            if (it != all.begin()) { --it; if (it->second) hit = structElfNoMagic(it->first); }
        }
        if (hit) { scrubbed++; if (hits.size() < 300) { char b[24]; snprintf(b, sizeof(b), "0x%llx", e.first); if (!hits.empty()) hits += "|"; hits += b; hits += e.second; } }
    }
    std::string out = std::to_string(scrubbed) + "\t" + std::to_string((int) execAnon.size()) + "\t" + (hits.empty() ? "-" : hits);
    return toJstring(env, out);
}

jstring nNamedAnonElf(JNIEnv* env, jobject) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    int elfNamed = 0, execNamed = 0;
    std::string elfHits, names;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t nl = maps.find('\n', pos);
        std::string line = maps.substr(pos, (nl == std::string::npos ? maps.size() : nl) - pos);
        pos = (nl == std::string::npos) ? maps.size() : nl + 1;
        size_t sp = line.find(' ');
        if (sp == std::string::npos || sp + 4 > line.size()) continue;
        char rp = line[sp + 1], xp = line[sp + 3];
        if (xp != 'x') continue;
        size_t namePos = line.find("[anon:", sp);
        if (namePos == std::string::npos) continue;
        std::string name = line.substr(namePos);
        while (!name.empty() && (name.back() == ' ' || name.back() == '\r' || name.back() == '\t')) name.pop_back();
        execNamed++;
        unsigned long long start = std::strtoull(line.c_str(), nullptr, 16);
        bool isElf = false;
        if (rp == 'r' && start) {
            unsigned char hdr[4];
            if (pipePeek(start, hdr, 4) == 4 &&
                hdr[0] == 0x7f && hdr[1] == 'E' && hdr[2] == 'L' && hdr[3] == 'F') isElf = true;
        }
        if (isElf) {
            elfNamed++;
            if (elfHits.size() < 300) { if (!elfHits.empty()) elfHits += "|"; elfHits += name; }
        }
        if (names.size() < 400) { if (!names.empty()) names += "|"; names += name; }
    }
    std::string out = std::to_string(elfNamed) + "\t" + std::to_string(execNamed) + "\t" +
                      (elfHits.empty() ? "-" : elfHits) + "\t" + (names.empty() ? "-" : names);
    return toJstring(env, out);
}

jstring nZygiskFootprint(JNIEnv* env, jobject) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    int memfdExecSusp = 0, memfdExecTotal = 0, zygiskHits = 0;
    std::string memfdNames, zygiskPaths;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t nl = maps.find('\n', pos);
        std::string line = maps.substr(pos, (nl == std::string::npos ? maps.size() : nl) - pos);
        pos = (nl == std::string::npos) ? maps.size() : nl + 1;
        size_t sp = line.find(' ');
        if (sp == std::string::npos || sp + 4 > line.size()) continue;
        char xp = line[sp + 3];
        std::string tail = line.substr(sp);
        size_t mp = tail.find("/memfd:");
        if (xp == 'x' && mp != std::string::npos) {
            memfdExecTotal++;
            std::string nm = tail.substr(mp);
            while (!nm.empty() && (nm.back() == ' ' || nm.back() == '\r' || nm.back() == '\t')) nm.pop_back();
            std::string after = nm.size() > 7 ? nm.substr(7) : "";
            bool named = !after.empty() && after[0] != ' ' && after[0] != '(';
            bool benign = !named || after.find("jit") != std::string::npos;
            if (!benign) memfdExecSusp++;
            if (memfdNames.size() < 350) { if (!memfdNames.empty()) memfdNames += "|"; memfdNames += nm + (benign ? (named ? "(jit)" : "(bare)") : "(SUSP)"); }
        }
        if (tail.find("zygisk") != std::string::npos) {
            zygiskHits++;
            size_t zp = tail.find('/');
            std::string nm = (zp != std::string::npos) ? tail.substr(zp) : tail;
            while (!nm.empty() && (nm.back() == ' ' || nm.back() == '\r' || nm.back() == '\t')) nm.pop_back();
            if (zygiskPaths.size() < 350) { if (!zygiskPaths.empty()) zygiskPaths += "|"; zygiskPaths += std::string(1, xp == 'x' ? 'x' : '-') + ":" + nm; }
        }
    }
    std::string out = std::to_string(memfdExecSusp) + "\t" + std::to_string(zygiskHits) + "\t" +
                      std::to_string(memfdExecTotal) + "\t" + (memfdNames.empty() ? "-" : memfdNames) +
                      "\t" + (zygiskPaths.empty() ? "-" : zygiskPaths);
    return toJstring(env, out);
}

static size_t peekPage(int wfd, int rfd, unsigned long long addr, char* dst, size_t len) {
    struct iovec local { dst, len };
    struct iovec remote { reinterpret_cast<void*>(static_cast<uintptr_t>(addr)), len };
    ssize_t direct = process_vm_readv(getpid(), &local, 1, &remote, 1, 0);
    if (direct > 0) return (size_t) direct;
    if (direct < 0 && errno == EFAULT) return 0;
    ssize_t w = write(wfd, reinterpret_cast<const void*>(addr), len);
    if (w <= 0) return 0;
    size_t total = 0;
    while (total < (size_t) w) {
        ssize_t r = read(rfd, dst + total, (size_t) w - total);
        if (r <= 0) break;
        total += (size_t) r;
    }
    return total;
}

struct HeapRange { unsigned long long lo, hi; bool native; };

static bool heapRange(const std::string& tail, unsigned long long lo, unsigned long long hi, std::vector<HeapRange>& out) {
    const bool native = tail.find("[anon:libc_malloc") != std::string::npos || tail.find("[anon:scudo") != std::string::npos ||
                        tail.find("[anon:GWP-ASan") != std::string::npos || tail.find("[heap]") != std::string::npos;
    if (!native && tail.find("[anon:dalvik-") == std::string::npos) return false;
    out.push_back({lo, hi, native});
    return true;
}

static constexpr unsigned long long kNativeHeapBudget = 64ull << 20;
static constexpr unsigned long long kJavaHeapBudget = 32ull << 20;
static constexpr std::chrono::milliseconds kHiddenPageTestTime{5000};

template <typename OnWord>
static std::string scanHeapWords(int wfd, int rfd, const std::vector<HeapRange>& heaps, OnWord onWord) {
    const size_t psz = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    std::vector<char> page(psz);
    unsigned long long readBytes[2] = {0, 0};
    unsigned long long refused = 0;
    int refusal = 0;
    for (int kind = 0; kind < 2; kind++) {
        const bool native = kind == 0;
        const unsigned long long budget = native ? kNativeHeapBudget : kJavaHeapBudget;
        for (const auto& heap : heaps) {
            if (heap.native != native) continue;
            unsigned char resident[256];
            for (unsigned long long at = heap.lo; at < heap.hi && readBytes[kind] < budget;) {
                const size_t pages = static_cast<size_t>(std::min<unsigned long long>(sizeof(resident), (heap.hi - at) / psz));
                if (pages == 0) break;
                const bool known = mincore(reinterpret_cast<void*>(static_cast<uintptr_t>(at)), pages * psz, resident) == 0;
                for (size_t n = 0; n < pages && readBytes[kind] < budget; n++) {
                    if (known && (resident[n] & 1) == 0) continue;
                    errno = 0;
                    const size_t got = peekPage(wfd, rfd, at + n * psz, page.data(), psz);
                    if (got == 0 && errno != EFAULT) { refused++; refusal = errno; }
                    readBytes[kind] += got;
                    for (size_t off = 0; off + sizeof(uintptr_t) <= got; off += sizeof(uintptr_t)) {
                        uintptr_t word;
                        memcpy(&word, page.data() + off, sizeof(word));
                        onWord(static_cast<unsigned long long>(word));
                    }
                }
                at += static_cast<unsigned long long>(pages) * psz;
            }
        }
    }
    std::string coverage = "native=" + std::to_string(readBytes[0] >> 10) + "K java=" + std::to_string(readBytes[1] >> 10) + "K";
    if (refused > 0) coverage += " refused=" + std::to_string(refused) + " errno=" + std::to_string(refusal);
    return coverage;
}

jstring nHeapHookXref(JNIEnv* env, jobject) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    struct Range { unsigned long long lo, hi; std::string name; };
    std::vector<Range> suspectExec;
    std::vector<HeapRange> heaps;
    std::vector<std::string> hitNames;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t nl = maps.find('\n', pos);
        std::string line = maps.substr(pos, (nl == std::string::npos ? maps.size() : nl) - pos);
        pos = (nl == std::string::npos) ? maps.size() : nl + 1;
        size_t sp = line.find(' ');
        if (sp == std::string::npos || sp + 4 > line.size()) continue;
        char rp = line[sp + 1], wp = line[sp + 2], xp = line[sp + 3];
        unsigned long long start = std::strtoull(line.c_str(), nullptr, 16), end = 0;
        size_t dash = line.find('-');
        if (dash != std::string::npos) end = std::strtoull(line.c_str() + dash + 1, nullptr, 16);
        if (end <= start) continue;
        std::string tail = line.substr(sp);
        if (xp == 'x') {
            bool legit = tail.find("/system/") != std::string::npos || tail.find("/apex/") != std::string::npos ||
                         tail.find("/vendor/") != std::string::npos || tail.find("/product/") != std::string::npos ||
                         tail.find("/system_ext/") != std::string::npos || tail.find("/data/app/") != std::string::npos ||
                         tail.find("/memfd:jit") != std::string::npos || tail.find("[vdso]") != std::string::npos ||
                         tail.find("[vectors]") != std::string::npos || tail.find("[sigpage]") != std::string::npos ||
                         tail.find("/dev/ashmem/dalvik-jit-code-cache") != std::string::npos ||
                         tail.find("/dev/ashmem/jit-") != std::string::npos || tail.find("/linkerconfig") != std::string::npos ||
                         tail.find("/dalvik-cache/") != std::string::npos || tail.find("[anon:dalvik-") != std::string::npos;
            if (!legit) {
                size_t n = line.find_first_of("/[", sp);
                suspectExec.push_back({start, end, n == std::string::npos ? std::string("nameless") : line.substr(n, 60)});
            }
        }
        if (rp == 'r' && wp == 'w') heapRange(tail, start, end, heaps);
    }
    if (suspectExec.empty()) return toJstring(env, "0\t0\t-\tnot needed");
    int pfd[2];
    if (pipe(pfd) != 0) return nullptr;
    fcntl(pfd[1], F_SETFL, O_NONBLOCK);
    int xrefs = 0;
    std::vector<unsigned long long> hitRegions;
    const std::string coverage = scanHeapWords(pfd[1], pfd[0], heaps, [&](unsigned long long v) {
        for (const auto& region : suspectExec) {
            if (v < region.lo || v >= region.hi) continue;
            xrefs++;
            if (hitRegions.size() < 16 && std::find(hitRegions.begin(), hitRegions.end(), region.lo) == hitRegions.end()) {
                hitRegions.push_back(region.lo);
                hitNames.push_back(region.name);
            }
            break;
        }
    });
    close(pfd[0]);
    close(pfd[1]);
    std::string regs;
    for (size_t r = 0; r < hitRegions.size(); r++) { char b[24]; snprintf(b, sizeof(b), "0x%llx", hitRegions[r]); if (!regs.empty()) regs += "|"; regs += std::string(b) + "(" + hitNames[r] + ")"; }
    std::string out = std::to_string(xrefs) + "\t" + std::to_string((int) suspectExec.size()) + "\t" + (regs.empty() ? "-" : regs) + "\t" + coverage;
    return toJstring(env, out);
}

static std::vector<std::pair<unsigned long long, unsigned long long>> parseMapsRegions();

jstring nHiddenRegionXref(JNIEnv* env, jobject) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    std::vector<std::pair<unsigned long long, unsigned long long>> regions;
    std::vector<HeapRange> heaps;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t nl = maps.find('\n', pos);
        std::string line = maps.substr(pos, (nl == std::string::npos ? maps.size() : nl) - pos);
        pos = (nl == std::string::npos ? maps.size() : nl + 1);
        size_t sp = line.find(' ');
        if (sp == std::string::npos || sp + 4 > line.size()) continue;
        unsigned long long lo = std::strtoull(line.c_str(), nullptr, 16), hi = 0;
        size_t dash = line.find('-');
        if (dash != std::string::npos) hi = std::strtoull(line.c_str() + dash + 1, nullptr, 16);
        if (hi <= lo) continue;
        regions.push_back({lo, hi});
        char rp = line[sp + 1], wp = line[sp + 2];
        std::string tail = line.substr(sp);
        if (rp == 'r' && wp == 'w') heapRange(tail, lo, hi, heaps);
    }
    std::sort(regions.begin(), regions.end());
    auto inRegion = [&](unsigned long long v) -> bool {
        auto it = std::upper_bound(regions.begin(), regions.end(),
                                   std::make_pair(v, (unsigned long long) ~0ULL));
        if (it == regions.begin()) return false;
        --it;
        return v >= it->first && v < it->second;
    };
    int pfd[2];
    if (pipe(pfd) != 0) return nullptr;
    fcntl(pfd[1], F_SETFL, O_NONBLOCK);
    auto readable = [&](unsigned long long v) -> bool {
        char word[8];
        return peekPage(pfd[1], pfd[0], v, word, sizeof(word)) > 0;
    };
    std::unordered_map<unsigned long long, int> cited;
    std::map<unsigned long long, int> hiddenPages;
    int hiddenPtrs = 0;
    std::string coverage = scanHeapWords(pfd[1], pfd[0], heaps, [&](unsigned long long v) {
        if (v < 0x10000ULL || v >= 0x800000000000ULL || inRegion(v)) return;
        cited[v & ~0xfffULL]++;
    });
    std::vector<std::pair<unsigned long long, int>> candidates(cited.begin(), cited.end());
    std::sort(candidates.begin(), candidates.end(), [](const auto& x, const auto& y) {
        return x.second != y.second ? x.second > y.second : x.first < y.first;
    });
    const auto deadline = std::chrono::steady_clock::now() + kHiddenPageTestTime;
    size_t tested = 0;
    for (const auto& candidate : candidates) {
        if ((tested & 0xff) == 0 && std::chrono::steady_clock::now() >= deadline) break;
        tested++;
        if (readable(candidate.first)) hiddenPages[candidate.first] = candidate.second;
    }
    coverage += " candidates=" + std::to_string(candidates.size()) + " untested=" + std::to_string(candidates.size() - tested);
    for (int pass = 0; pass < 3 && !hiddenPages.empty(); pass++) {
        if (pass > 0) usleep(150000);
        regions = parseMapsRegions();
        for (auto it = hiddenPages.begin(); it != hiddenPages.end();) {
            if (inRegion(it->first) || !readable(it->first)) it = hiddenPages.erase(it);
            else ++it;
        }
    }
    close(pfd[0]);
    close(pfd[1]);
    std::string pgs;
    int pageCount = 0;
    for (const auto& p : hiddenPages) {
        hiddenPtrs += p.second;
        if (++pageCount > 32) continue;
        char b[24];
        snprintf(b, sizeof(b), "0x%llx", p.first);
        if (!pgs.empty()) pgs += "|";
        pgs += b;
    }
    std::string out = std::to_string(hiddenPtrs) + "\t" + std::to_string(pageCount) + "\t" + (pgs.empty() ? "-" : pgs) + "\t" + coverage;
    return toJstring(env, out);
}

static std::vector<std::pair<unsigned long long, unsigned long long>> parseMapsRegions() {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    std::vector<std::pair<unsigned long long, unsigned long long>> regions;
    size_t pos = 0;
    while (pos < maps.size()) {
        size_t nl = maps.find('\n', pos);
        std::string line = maps.substr(pos, (nl == std::string::npos ? maps.size() : nl) - pos);
        pos = (nl == std::string::npos ? maps.size() : nl + 1);
        unsigned long long lo = std::strtoull(line.c_str(), nullptr, 16), hi = 0;
        size_t dash = line.find('-');
        if (dash != std::string::npos) hi = std::strtoull(line.c_str() + dash + 1, nullptr, 16);
        if (hi <= lo) continue;
        regions.push_back({lo, hi});
    }
    std::sort(regions.begin(), regions.end());
    return regions;
}

jstring nGapMapped(JNIEnv* env, jobject) {
    auto regions = parseMapsRegions();
    long psz = sysconf(_SC_PAGESIZE);
    unsigned long long PG = (psz > 0) ? (unsigned long long) psz : 4096ULL;
    int gapMapped = 0, gapElf = 0, gapsScanned = 0;
    std::vector<unsigned long long> cand;
    auto mapped = [&](unsigned long long a) -> bool {
        unsigned char vec = 0;
        return mincore(reinterpret_cast<void*>(a), (size_t) PG, &vec) == 0;
    };
    auto elfAt = [&](unsigned long long a) -> bool {
        int pf[2];
        if (pipe(pf) != 0) return false;
        fcntl(pf[1], F_SETFL, O_NONBLOCK);
        unsigned char hdr[4] = {0};
        bool ok = (write(pf[1], reinterpret_cast<const void*>(a), 4) == 4 && read(pf[0], hdr, 4) == 4 &&
                   hdr[0] == 0x7f && hdr[1] == 'E' && hdr[2] == 'L' && hdr[3] == 'F');
        close(pf[0]); close(pf[1]);
        return ok;
    };
    for (size_t i = 0; i + 1 < regions.size(); i++) {
        unsigned long long gs = regions[i].second, ge = regions[i + 1].first;
        if (ge <= gs) continue;
        unsigned long long gap = ge - gs;
        gapsScanned++;
        unsigned long long npg = gap / PG, samples = (npg < 16) ? npg : 16;
        bool hitThisGap = false;
        for (unsigned long long k = 0; k <= samples && !hitThisGap; k++) {
            unsigned long long a = (k < samples) ? ((gs + (gap / samples) * k) & ~(PG - 1)) : (ge - PG);
            if (a < gs || a + PG > ge) continue;
            if (mapped(a)) { cand.push_back(a); hitThisGap = true; }
        }
    }
    auto regionsB = parseMapsRegions();
    auto inB = [&](unsigned long long v) -> bool {
        auto it = std::upper_bound(regionsB.begin(), regionsB.end(),
                                   std::make_pair(v, (unsigned long long) ~0ULL));
        if (it == regionsB.begin()) return false;
        --it; return v >= it->first && v < it->second;
    };
    std::set<unsigned long long> runStarts, elfStarts;
    for (unsigned long long a : cand) {
        if (inB(a)) continue;
        unsigned long long start = a;
        for (int step = 0; step < 4096; step++) {
            unsigned long long p = start - PG;
            if (p >= start || !mapped(p) || inB(p)) break;
            start = p;
        }
        gapMapped++;
        if (runStarts.insert(start).second && elfAt(start)) { gapElf++; elfStarts.insert(start); }
    }
    std::string pgs;
    int shown = 0;
    const std::set<unsigned long long>& show = elfStarts.empty() ? runStarts : elfStarts;
    for (auto p : show) { if (shown++ >= 32) break; char b[24]; snprintf(b, sizeof(b), "0x%llx", p); if (!pgs.empty()) pgs += "|"; pgs += b; }
    std::string out = std::to_string(gapMapped) + "\t" + std::to_string(gapElf) + "\t" +
                      std::to_string((int) runStarts.size()) + "\t" + std::to_string(gapsScanned) + "\t" +
                      (pgs.empty() ? "-" : pgs);
    return toJstring(env, out);
}

static bool statAnonMinor(const char* path, int& out) {
    struct stat st {};
    if (stat(path, &st) != 0) return false;
    if (major(st.st_dev) != 0) return false;
    out = static_cast<int>(minor(st.st_dev));
    return true;
}

static std::set<int> anonPresentSet(const std::string& pkg) {
    std::set<int> present;
    std::string mi = readFileRaw("/proc/self/mountinfo", 1u << 20);
    size_t pos = 0;
    while (pos < mi.size()) {
        size_t eol = mi.find('\n', pos);
        std::string line = mi.substr(pos, (eol == std::string::npos ? mi.size() : eol) - pos);
        pos = (eol == std::string::npos) ? mi.size() : eol + 1;
        int id, parent, mj, mn; char root[4096] = {}, tgt[4096] = {};
        if (sscanf(line.c_str(), "%d %d %d:%d %4095s %4095s", &id, &parent, &mj, &mn, root, tgt) < 6) continue;
        if (mj != 0) continue;
        std::string t = tgt, rt = root;
        bool appPriv = t.rfind("/data/data", 0) == 0 || t.rfind("/data/user", 0) == 0 ||
                       t.rfind("/data/misc/profiles", 0) == 0 ||
                       (pkg.find('.') != std::string::npos && rt.find(pkg) != std::string::npos);
        if (!appPriv) present.insert(mn);
    }
    return present;
}

static std::set<int> anonShortHoles(const std::set<int>& present, int flr, int ceil, int& churnRuns, int& churnMin) {
    std::set<int> holes; churnRuns = 0; churnMin = 0;
    int m = flr + 1;
    while (m < ceil) {
        if (present.find(m) != present.end()) { m++; continue; }
        int run = m; while (run < ceil && present.find(run) == present.end()) run++;
        int len = run - m;
        if (len > 10) { churnRuns++; churnMin += len; }
        else for (int k = m; k < run; k++) holes.insert(k);
        m = run;
    }
    return holes;
}

jstring nAnonHoles(JNIEnv* env, jobject) {
    int flr = -1;
    const char* floors[] = {"/tmp", "/dev/cpuset", "/sys/fs/cgroup", nullptr};
    for (int i = 0; floors[i]; i++) { int m; if (statAnonMinor(floors[i], m) && m > flr) flr = m; }
    std::string pkg = readFileRaw("/proc/self/cmdline", 512);
    size_t nul = pkg.find('\0'); if (nul != std::string::npos) pkg.resize(nul);
    size_t colon = pkg.find(':'); if (colon != std::string::npos) pkg.resize(colon);
    std::vector<std::string> ceils = {"/storage/emulated/0/Android/data/.nomedia",
                                      "/storage/emulated/0/Android/obb/.nomedia"};
    if (!pkg.empty()) ceils.push_back("/storage/emulated/0/Android/data/" + pkg);
    ceils.push_back("/storage/emulated/0"); ceils.push_back("/storage/emulated");
    int ceil = -1;
    for (auto& cp : ceils) { int m; if (statAnonMinor(cp.c_str(), m)) { ceil = m; break; } }
    if (flr < 0 || ceil <= flr) return toJstring(env, "0\tNOT_READ\t0\t0\t0\t0\t0");
    int churnRuns = 0, churnMin = 0, churnRuns2 = 0, churnMin2 = 0;
    std::set<int> firstHoles = anonShortHoles(anonPresentSet(pkg), flr, ceil, churnRuns, churnMin);
    usleep(25000);
    std::set<int> secondHoles = anonShortHoles(anonPresentSet(pkg), flr, ceil, churnRuns2, churnMin2);
    std::string holes; int stable = 0;
    for (int k : firstHoles) if (secondHoles.find(k) != secondHoles.end()) {
        if (!holes.empty()) holes += ","; holes += std::to_string(k); stable++;
    }
    int nearStorage = 0;
    for (int k = ceil - 1; firstHoles.count(k) != 0 && secondHoles.count(k) != 0; k--) nearStorage++;
    std::string out = std::to_string(stable) + "\t" + (holes.empty() ? "NONE(ok)" : holes) + "\t" +
                      std::to_string(churnRuns) + "\t" + std::to_string(churnMin) + "\t" +
                      std::to_string(ceil - flr - 1) + "\t" + std::to_string(static_cast<int>(firstHoles.size())) + "\t" + std::to_string(nearStorage);
    return toJstring(env, out);
}

jstring nDirList(JNIEnv* env, jobject, jstring jdir) {
    const char* dir = env->GetStringUTFChars(jdir, nullptr);
    int fd = open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    env->ReleaseStringUTFChars(jdir, dir);
    if (fd < 0) return toJstring(env, errno == EACCES ? "EACCES"
                                    : (errno == ENOENT ? "ENOENT" : ("errno=" + std::to_string(errno))));
    struct linux_dirent64 { uint64_t d_ino; int64_t d_off; unsigned short d_reclen; unsigned char d_type; char d_name[]; };
    char buf[8192];
    std::string out;
    int n = 0;
    for (;;) {
        long r;
        if (rawSyscallGuarded(&r, SYS_getdents64, fd, (long) buf, sizeof(buf), 0) != 0) break;
        if (r <= 0) break;
        for (long off = 0; off < r;) {
            auto* d = reinterpret_cast<linux_dirent64*>(buf + off);
            std::string nm = d->d_name;
            if (nm != "." && nm != ".." && n++ < 50) { if (!out.empty()) out += "|"; out += nm; }
            off += d->d_reclen;
        }
    }
    close(fd);
    return toJstring(env, out.empty() ? "empty" : out);
}

static bool liveScanIoprioForked(int start, int end, int sel, std::vector<int>& out) {
#if !defined(__NR_ioprio_get) || !defined(__NR_ioprio_set)
    (void) start; (void) end; (void) sel; (void) out;
    return false;
#else
    int pfd[2];
    if (pipe(pfd) != 0) return false;
    pid_t pid = fork();
    if (pid < 0) { close(pfd[0]); close(pfd[1]); return false; }
    if (pid == 0) {
        struct sigaction sa {};
        sa.sa_handler = onSigsys;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGSYS, &sa, nullptr);
        close(pfd[0]);
        uid_t self = getuid();
        for (int uid = start; uid <= end; uid++) {
            bool alive = false;
            if (sel == 2) {
                errno = 0;
                long r = syscall(__NR_ioprio_get, IOPRIO_WHO_USER, (long) uid);
                alive = !(r == -1 && (errno == ESRCH || errno == EINVAL));
            } else {
                if ((uid_t) uid == self) {
                    alive = true;
                } else {
                    errno = 0;
                    syscall(__NR_ioprio_set, IOPRIO_WHO_USER, (long) uid, (long) ((2 << 13) | 4));
                    alive = !(errno == ESRCH || errno == EINVAL);
                }
            }
            if (alive) { int u = uid; write(pfd[1], &u, sizeof(u)); }
        }
        close(pfd[1]);
        _exit(0);
    }
    close(pfd[1]);
    std::string acc;
    char rb[4096];
    ssize_t got;
    while ((got = read(pfd[0], rb, sizeof(rb))) > 0) acc.append(rb, (size_t) got);
    close(pfd[0]);
    int st = 0;
    waitpid(pid, &st, 0);
    if (WIFEXITED(st) && WEXITSTATUS(st) == 2) return false;
    for (size_t i = 0; i + sizeof(int) <= acc.size(); i += sizeof(int)) {
        int v;
        memcpy(&v, acc.data() + i, sizeof(int));
        out.push_back(v);
    }
    return true;
#endif
}

jintArray nUidLiveScanSel(JNIEnv* env, jobject, jint start, jint end, jint sel) {
    std::vector<int> live;
    if (sel == 2 || sel == 3) {
        liveScanIoprioForked(start, end, sel, live);
    } else {
        uid_t self = getuid();
        for (int uid = start; uid <= end; uid++) {
            bool alive = false;
            errno = 0;
            switch (sel) {
                case 0: {
                    int p = getpriority(PRIO_USER, (id_t) uid);
                    alive = !(p == -1 && errno == ESRCH);
                    break;
                }
                case 1: {
                    if ((uid_t) uid == self) { alive = true; break; }
                    setpriority(PRIO_USER, (id_t) uid, 0);
                    alive = (errno != ESRCH);
                    break;
                }
            }
            if (alive) live.push_back(uid);
        }
    }
    jintArray arr = env->NewIntArray((jsize) live.size());
    if (arr && !live.empty()) env->SetIntArrayRegion(arr, 0, (jsize) live.size(), (const jint*) live.data());
    return arr;
}

jstring nUidPriorityScanSel(JNIEnv* env, jobject, jintArray juids, jint sel) {
    jsize n = env->GetArrayLength(juids);
    jint* uids = env->GetIntArrayElements(juids, nullptr);
    if (uids == nullptr) return toJstring(env, "restricted");

    int pipefd[2];
    if (pipe(pipefd) != 0) {
        env->ReleaseIntArrayElements(juids, uids, JNI_ABORT);
        return toJstring(env, "restricted");
    }
    pid_t pid = fork();
    if (pid < 0) {
        close(pipefd[0]); close(pipefd[1]);
        env->ReleaseIntArrayElements(juids, uids, JNI_ABORT);
        return toJstring(env, "restricted");
    }
    if (pid == 0) {
        struct sigaction sa {};
        sa.sa_handler = onSigsys;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGSYS, &sa, nullptr);
        close(pipefd[0]);
        uid_t self = getuid();
        for (jsize i = 0; i < n; i++) {
            long uid = (long) uids[i];
            bool einval = false;
            switch (sel) {
                case 0:
                    errno = 0;
                    getpriority(PRIO_USER, (id_t) uid);
                    einval = (errno == EINVAL);
                    break;
                case 1:
                    if ((uid_t) uid == self) break;
                    errno = 0;
                    setpriority(PRIO_USER, (id_t) uid, 0);
                    einval = (errno == EINVAL);
                    break;
                case 2:
                    errno = 0;
                    syscall(__NR_ioprio_get, IOPRIO_WHO_USER, uid);
                    einval = (errno == EINVAL);
                    break;
                case 3:
                    if ((uid_t) uid == self) break;
                    errno = 0;
                    syscall(__NR_ioprio_set, IOPRIO_WHO_USER, uid, (long) ((2 << 13) | 4));
                    einval = (errno == EINVAL);
                    break;
            }
            if (einval) {
                int32_t ruid = (int32_t) uid;
                write(pipefd[1], &ruid, sizeof(ruid));
            }
        }
        close(pipefd[1]);
        _exit(0);
    }
    close(pipefd[1]);
    std::string raw;
    char rb[4096];
    ssize_t got;
    while ((got = read(pipefd[0], rb, sizeof(rb))) > 0) raw.append(rb, (size_t) got);
    close(pipefd[0]);
    int st = 0;
    while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
    env->ReleaseIntArrayElements(juids, uids, JNI_ABORT);

    if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) return toJstring(env, "restricted");
    std::string leak;
    for (size_t off = 0; off + 4 <= raw.size(); off += 4) {
        int32_t ruid;
        memcpy(&ruid, raw.data() + off, 4);
        if (!leak.empty()) leak += ",";
        leak += "uid=" + std::to_string(ruid);
    }
    if (leak.empty()) return toJstring(env, "clean");
    return toJstring(env, "UID_FAKE EINVAL(valid selector) " + leak);
}

#ifndef PR_SET_PTRACER
#define PR_SET_PTRACER 0x59616d61
#endif
#ifndef PR_GET_SECCOMP
#define PR_GET_SECCOMP 21
#endif

static int asUtoa(unsigned v, char* buf) {
    char tmp[16]; int n = 0;
    if (v == 0) { buf[0] = '0'; return 1; }
    while (v > 0 && n < 16) { tmp[n++] = (char)('0' + (v % 10)); v /= 10; }
    for (int i = 0; i < n; i++) buf[i] = tmp[n - 1 - i];
    return n;
}

static int asTracerPid(pid_t pid) {
    char path[32]; int p = 0;
    for (const char* s = "/proc/"; *s; s++) path[p++] = *s;
    p += asUtoa((unsigned)pid, path + p);
    for (const char* s = "/status"; *s; s++) path[p++] = *s;
    path[p] = '\0';
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;
    char buf[4096]; ssize_t total = 0, r;
    while (total < (ssize_t)sizeof(buf) - 1 &&
           (r = read(fd, buf + total, sizeof(buf) - 1 - total)) > 0) total += r;
    close(fd);
    if (total <= 0) return -1;
    for (ssize_t i = 0; i + 10 <= total; i++) {
        bool m = true;
        for (int k = 0; k < 10; k++) if (buf[i + k] != "TracerPid:"[k]) { m = false; break; }
        if (!m) continue;
        ssize_t j = i + 10;
        while (j < total && (buf[j] == ' ' || buf[j] == '\t')) j++;
        int val = 0; bool any = false;
        while (j < total && buf[j] >= '0' && buf[j] <= '9') { val = val * 10 + (buf[j] - '0'); j++; any = true; }
        return any ? val : -1;
    }
    return -1;
}

static ssize_t asReadProc(int pid, const char* leaf, char* out, size_t cap) {
    char path[48]; int p = 0;
    for (const char* s = "/proc/"; *s; s++) path[p++] = *s;
    p += asUtoa((unsigned) pid, path + p);
    for (const char* s = leaf; *s; s++) path[p++] = *s;
    path[p] = '\0';
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return 0;
    ssize_t n = read(fd, out, cap);
    close(fd);
    return n > 0 ? n : 0;
}

static sigjmp_buf g_ifaceJmp;
static void ifaceTrap(int sig) { siglongjmp(g_ifaceJmp, sig == SIGSYS ? 2 : 1); }

jstring nSyscallInterposed(JNIEnv* env, jobject) {
    struct Entry { const char* name; long nr; };
    static const Entry entries[] = {
        {"openat", __NR_openat}, {"faccessat", __NR_faccessat}, {"readlinkat", __NR_readlinkat},
        {VD_FSTATAT_NAME, VD_NR_FSTATAT}, {"statx", __NR_statx},
    };
    constexpr size_t count = sizeof(entries) / sizeof(entries[0]);
    int pfd[2];
    if (pipe2(pfd, O_CLOEXEC | O_NONBLOCK) != 0) return toJstring(env, "restricted");
    pid_t child = fork();
    if (child < 0) { close(pfd[0]); close(pfd[1]); return toJstring(env, "restricted"); }
    if (child == 0) {
        struct sigaction sa {};
        sa.sa_handler = ifaceTrap;
        sa.sa_flags = SA_NODEFER;
        sigemptyset(&sa.sa_mask);
        for (int sig : {SIGSEGV, SIGBUS, SIGSYS}) sigaction(sig, &sa, nullptr);
        alarm(5);
        for (size_t i = 0; i < count; i++) {
            volatile char mark = 'r';
            if (entries[i].nr >= 0) {
                volatile bool viaLibc = false;
                int trap = sigsetjmp(g_ifaceJmp, 1);
                if (trap == 0) {
                    long direct = kernelCall(entries[i].nr, -1, -1, 0, 0);
                    viaLibc = true;
                    errno = 0;
                    long wrapped = syscall(entries[i].nr, -1L, -1L, 0L, 0L);
                    mark = (wrapped < 0 ? -static_cast<long>(errno) : wrapped) == direct ? 'c' : 'd';
                } else if (trap == 1 && viaLibc) {
                    mark = 'x';
                }
            }
            char out = mark;
            (void) !write(pfd[1], &out, 1);
        }
        _exit(0);
    }
    int st = 0;
    while (waitpid(child, &st, 0) < 0 && errno == EINTR) {}
    close(pfd[1]);
    char marks[count];
    ssize_t n = read(pfd[0], marks, sizeof(marks));
    close(pfd[0]);
    std::string crashed, differs;
    int clean = 0;
    for (ssize_t i = 0; i < n; i++) {
        std::string* to = marks[i] == 'x' ? &crashed : marks[i] == 'd' ? &differs : nullptr;
        if (marks[i] == 'c') clean++;
        if (to == nullptr) continue;
        if (!to->empty()) *to += ",";
        *to += entries[i].name;
    }
    if (crashed.empty() && differs.empty()) return toJstring(env, clean > 0 ? "clean" : "restricted");
    std::string out;
    if (!crashed.empty()) out += "faults: " + crashed;
    if (!differs.empty()) out += (out.empty() ? "" : " | ") + std::string("answers differ: ") + differs;
    return toJstring(env, out);
}

static constexpr int kTracerChecks = 5;
static constexpr useconds_t kTracerCheckUs = 500000;
static std::string g_tracer;

jstring nTracerIdentity(JNIEnv* env, jobject) {
    return toJstring(env, g_tracer);
}

jint nPtraceSelfAttach(JNIEnv*, jobject) {
    pid_t parent = getpid();
    int pfd[2], ipc[2];
    g_tracer.clear();
    if (pipe(pfd) != 0) return -1;
    if (pipe2(ipc, O_CLOEXEC | O_NONBLOCK) != 0) { close(pfd[0]); close(pfd[1]); return -1; }
    pid_t child = fork();
    if (child < 0) { close(pfd[0]); close(pfd[1]); close(ipc[0]); close(ipc[1]); return -1; }
    if (child == 0) {
        close(pfd[1]);
        close(ipc[0]);
        char g;
        while (read(pfd[0], &g, 1) < 0 && errno == EINTR) {}
        close(pfd[0]);
        installSigsys();
        if (sigsetjmp(g_sysJmp, 1) != 0) _exit(3);
        g_sysArmed = 1;
        errno = 0;
        long r = ptrace(PTRACE_ATTACH, parent, nullptr, nullptr);
        int e = errno;
        g_sysArmed = 0;
        if (r == 0) {
            int st;
            while (waitpid(parent, &st, 0) < 0 && errno == EINTR) {}
            ptrace(PTRACE_DETACH, parent, nullptr, nullptr);
            _exit(0);
        }
        if (e == EPERM) {
            int tp = asTracerPid(parent);
            if (tp <= 0) _exit(2);
            char who[64];
            ssize_t n = asReadProc(tp, "/comm", who, sizeof(who));
            if (n > 0) (void) !write(ipc[1], who, (size_t) n);
            for (int i = 0; i < kTracerChecks; i++) {
                usleep(kTracerCheckUs);
                if (asTracerPid(parent) != tp) _exit(4);
            }
            _exit(1);
        }
        _exit(2);
    }
    close(pfd[0]);
    close(ipc[1]);
    prctl(PR_SET_PTRACER, (unsigned long)child, 0, 0, 0);
    while (write(pfd[1], "g", 1) < 0 && errno == EINTR) {}
    close(pfd[1]);
    int st = 0;
    while (waitpid(child, &st, 0) < 0 && errno == EINTR) {}
    prctl(PR_SET_PTRACER, 0, 0, 0, 0);
    char who[64];
    ssize_t wn = read(ipc[0], who, sizeof(who));
    close(ipc[0]);
    if (wn > 0) g_tracer.assign(who, (size_t) wn);
    while (!g_tracer.empty() && g_tracer.back() == '\n') g_tracer.pop_back();
    if (WIFEXITED(st)) return (jint) WEXITSTATUS(st);
    return 2;
}

jint nSeccompMode(JNIEnv*, jobject) {
    long r;
    int blocked = rawSyscallGuarded(&r, __NR_prctl, PR_GET_SECCOMP, 0, 0, 0);
    if (blocked) return -2;
    return (jint) r;
}

static int procStatusInt(const char* key) {
    int klen = (int)strlen(key);
    int fd = open("/proc/self/status", O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;
    char buf[8192]; ssize_t total = 0, r;
    while (total < (ssize_t)sizeof(buf) - 1 &&
           (r = read(fd, buf + total, sizeof(buf) - 1 - total)) > 0) total += r;
    close(fd);
    if (total <= 0) return -1;
    for (ssize_t i = 0; i + klen <= total; i++) {
        if ((i == 0 || buf[i - 1] == '\n') && strncmp(buf + i, key, klen) == 0) {
            ssize_t j = i + klen;
            while (j < total && (buf[j] == ' ' || buf[j] == '\t')) j++;
            int val = 0; bool any = false;
            while (j < total && buf[j] >= '0' && buf[j] <= '9') { val = val * 10 + (buf[j] - '0'); j++; any = true; }
            return any ? val : -1;
        }
    }
    return -1;
}

jint nSeccompProcMode(JNIEnv*, jobject) { return (jint) procStatusInt("Seccomp:"); }
jint nSeccompFilters(JNIEnv*, jobject)  { return (jint) procStatusInt("Seccomp_filters:"); }

jstring nVdsoAnomalies(JNIEnv* env, jclass) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    unsigned long auxv = getauxval(AT_SYSINFO_EHDR);
    int count = 0; bool writable = false; unsigned long start = 0;
    std::istringstream ls(maps); std::string line;
    while (std::getline(ls, line)) {
        if (line.find("[vdso]") == std::string::npos) continue;
        count++;
        unsigned long a = 0, b = 0; char perms[5] = {0};
        if (sscanf(line.c_str(), "%lx-%lx %4s", &a, &b, perms) >= 3) {
            if (start == 0) start = a;
            if (perms[1] == 'w') writable = true;
        }
    }
    std::string r;
    if (count == 0 && auxv == 0) {
        r = "n/a";
    } else {
        if (count != 1) r += "count=" + std::to_string(count) + " ";
        if (writable) r += "writable ";
        if (auxv != 0 && start != 0 && auxv != start) r += "base-mismatch ";
        if (r.empty()) r = "ok";
    }
    return env->NewStringUTF(r.c_str());
}

jstring nSignalHandlers(JNIEnv* env, jclass) {
    std::string maps = readFileRaw("/proc/self/maps", 8u << 20);
    struct Rg { unsigned long a, b; std::string path; };
    std::vector<Rg> rgs;
    { std::istringstream ls(maps); std::string line;
      while (std::getline(ls, line)) {
          unsigned long a = 0, b = 0; char perms[5] = {0}; int n = 0;
          if (sscanf(line.c_str(), "%lx-%lx %4s %*x %*x:%*x %*u %n", &a, &b, perms, &n) >= 3) {
              std::string path = (n > 0 && (size_t) n <= line.size()) ? line.substr(n) : "";
              rgs.push_back({a, b, path});
          }
      }
    }
    int sigs[] = {SIGTRAP, SIGBUS, SIGSEGV, SIGILL};
    const char* names[] = {"TRAP", "BUS", "SEGV", "ILL"};
    std::string r;
    for (int i = 0; i < 4; i++) {
        struct sigaction sa {};
        if (sigaction(sigs[i], nullptr, &sa) != 0) continue;
        void* h = (sa.sa_flags & SA_SIGINFO) ? (void*) sa.sa_sigaction : (void*) sa.sa_handler;
        if (h == (void*) SIG_DFL || h == (void*) SIG_IGN || h == nullptr) continue;
        unsigned long addr = (unsigned long) h;
        std::string path; bool found = false;
        for (auto& g : rgs) if (addr >= g.a && addr < g.b) { path = g.path; found = true; break; }
        std::string low = path;
        for (auto& c : low) c = (char) tolower((unsigned char) c);
        bool anon = !found || path.empty() || path[0] == '[';
        bool susp = low.find("frida") != std::string::npos || low.find("gadget") != std::string::npos;
        if (anon || susp)
            r += std::string(names[i]) + "@" + (path.empty() ? "[anon]" : path) + " ";
    }
    return env->NewStringUTF(r.empty() ? "clean" : r.c_str());
}

jstring nJdwpControlSocket(JNIEnv* env, jclass) {
    int fd = socket(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0);
    if (fd < 0) return env->NewStringUTF("err:socket");
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    const char* name = "jdwp-control";
    addr.sun_path[0] = '\0';
    memcpy(addr.sun_path + 1, name, strlen(name));
    socklen_t len = (socklen_t)(sizeof(sa_family_t) + 1 + strlen(name));
    int r = connect(fd, reinterpret_cast<struct sockaddr*>(&addr), len);
    int e = errno;
    close(fd);
    if (r == 0) return env->NewStringUTF("observed");
    if (e == EACCES || e == EPERM) return env->NewStringUTF("observed");
    if (e == ECONNREFUSED || e == ENOENT) return env->NewStringUTF("not-observed");
    return env->NewStringUTF((std::string("err:") + std::to_string(e)).c_str());
}

jstring nSmapsDirtySystemCode(JNIEnv* env, jclass) {
    std::string sm = readFileRaw("/proc/self/smaps", 16u << 20);
    if (sm.empty()) return env->NewStringUTF("n/a");
    std::istringstream ls(sm); std::string line;
    bool inSys = false; long curDirty = 0; std::string curPath;
    std::string worst; long worstKb = 0;
    auto flush = [&]() {
        if (inSys && curDirty >= 16 && curDirty > worstKb) { worstKb = curDirty; worst = curPath; }
    };
    while (std::getline(ls, line)) {
        unsigned long a = 0, b = 0; char perms[5] = {0}; int n = 0;
        if (sscanf(line.c_str(), "%lx-%lx %4s %*x %*x:%*x %*u %n", &a, &b, perms, &n) >= 3) {
            flush();
            std::string pp = (n > 0 && (size_t) n <= line.size()) ? line.substr(n) : "";
            size_t s = pp.find_first_not_of(' ');
            pp = (s != std::string::npos) ? pp.substr(s) : "";
            inSys = (perms[2] == 'x') &&
                (pp.rfind("/system/", 0) == 0 || pp.rfind("/vendor/", 0) == 0 ||
                 pp.rfind("/apex/", 0) == 0 || pp.rfind("/system_ext/", 0) == 0 ||
                 pp.rfind("/product/", 0) == 0);
            curPath = pp; curDirty = 0;
        } else if (inSys && (line.rfind("Private_Dirty:", 0) == 0 || line.rfind("Shared_Dirty:", 0) == 0)) {
            long kb = 0; sscanf(line.c_str(), "%*[^0-9]%ld", &kb); curDirty += kb;
        }
    }
    flush();
    if (worstKb >= 16) {
        std::string base = worst.substr(worst.find_last_of('/') + 1);
        return env->NewStringUTF((base + " dirty=" + std::to_string(worstKb) + "kB").c_str());
    }
    return env->NewStringUTF("clean");
}

static int seValidateContext(const char* ctx) {
    int fd = open("/sys/fs/selinux/context", O_RDWR | O_CLOEXEC);
    if (fd < 0) return -errno;
    ssize_t w = write(fd, ctx, strlen(ctx));
    int e = errno;
    close(fd);
    if (w >= 0) return 1;
    return (e == EINVAL) ? 0 : -e;
}

jstring nSelinuxOracle(JNIEnv* env, jclass) {
    char self[256] = {0};
    int f = open("/proc/self/attr/current", O_RDONLY | O_CLOEXEC);
    if (f >= 0) {
        ssize_t n = read(f, self, sizeof(self) - 1);
        close(f);
        if (n > 0) { self[n] = 0; for (ssize_t i = 0; i < n; i++) if (self[i] == '\n' || self[i] == 0) { self[i] = 0; break; } }
    }
    int posV = seValidateContext(self[0] ? self : "u:r:untrusted_app:s0");
    int negV = seValidateContext("u:r:vd_sentinel_absent_domain:s0");
    if (!(posV == 1 && negV == 0)) return env->NewStringUTF("controls=0");
    int ksu1 = seValidateContext("u:r:ksu:s0");
    int ksuf1 = seValidateContext("u:object_r:ksu_file:s0");
    std::string r = "controls=1 ksu=" + std::to_string(ksu1) + " ksufile=" + std::to_string(ksuf1);
    return env->NewStringUTF(r.c_str());
}

static int seReadSmall(const char* path, char* buf, size_t n) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    ssize_t r = read(fd, buf, n - 1);
    close(fd);
    if (r < 0) return -errno;
    buf[r] = 0;
    return (int) r;
}

jstring nSelinuxComputeAv(JNIEnv* env, jclass, jstring jscon, jstring jtcon, jstring jtclass, jstring jperm) {
    const char* scon = env->GetStringUTFChars(jscon, nullptr);
    const char* tcon = env->GetStringUTFChars(jtcon, nullptr);
    const char* tclass = env->GetStringUTFChars(jtclass, nullptr);
    const char* perm = env->GetStringUTFChars(jperm, nullptr);
    const char* out = "na";
    char path[256], buf[128];
    if (scon && tcon && tclass && perm) {
        snprintf(path, sizeof(path), "/sys/fs/selinux/class/%s/index", tclass);
        if (seReadSmall(path, buf, sizeof(buf)) > 0) {
            unsigned clsnum = (unsigned) strtoul(buf, nullptr, 10);
            snprintf(path, sizeof(path), "/sys/fs/selinux/class/%s/perms/%s", tclass, perm);
            if (seReadSmall(path, buf, sizeof(buf)) > 0) {
                unsigned bitnum = (unsigned) strtoul(buf, nullptr, 10);
                if (clsnum > 0 && bitnum >= 1 && bitnum <= 32) {
                    unsigned av = 1u << (bitnum - 1);
                    int fd = open("/sys/fs/selinux/access", O_RDWR | O_CLOEXEC);
                    if (fd >= 0) {
                        char q[512];
                        int qn = snprintf(q, sizeof(q), "%s %s %u %x", scon, tcon, clsnum, av);
                        if (qn > 0 && (size_t) qn < sizeof(q) && write(fd, q, (size_t) qn) == qn) {
                            char resp[256] = {0};
                            ssize_t rr = read(fd, resp, sizeof(resp) - 1);
                            if (rr > 0) { resp[rr] = 0; unsigned allowed = (unsigned) strtoul(resp, nullptr, 16); out = (allowed & av) ? "allowed" : "denied"; }
                        }
                        close(fd);
                    }
                }
            }
        }
    }
    if (scon) env->ReleaseStringUTFChars(jscon, scon);
    if (tcon) env->ReleaseStringUTFChars(jtcon, tcon);
    if (tclass) env->ReleaseStringUTFChars(jtclass, tclass);
    if (perm) env->ReleaseStringUTFChars(jperm, perm);
    return env->NewStringUTF(out);
}

jstring nCgroupUidScan(JNIEnv* env, jclass, jstring jbase, jint lo, jint hi) {
    const char* base = env->GetStringUTFChars(jbase, nullptr);
    if (!base) return env->NewStringUTF("na");
    struct stat bs{};
    bool usable = (stat(base, &bs) == 0 && S_ISDIR(bs.st_mode));
    if (!usable || hi < lo || (long) hi - (long) lo > 100000) {
        env->ReleaseStringUTFChars(jbase, base);
        return env->NewStringUTF("na");
    }
    std::string found;
    int foundCount = 0, eacces = 0;
    char path[256];
    for (int uid = lo; uid <= hi; uid++) {
        snprintf(path, sizeof(path), "%s/uid_%d", base, uid);
        struct stat st{};
        if (stat(path, &st) == 0) {
            foundCount++;
            if (found.size() < 60000) {
                if (!found.empty()) found += ' ';
                found += std::to_string(uid);
                if (st.st_nlink > 2) found += '+';
            }
        } else if (errno == EACCES || errno == EPERM) {
            eacces++;
        }
    }
    env->ReleaseStringUTFChars(jbase, base);
    if (foundCount == 0 && eacces > 0) return env->NewStringUTF("na");
    return env->NewStringUTF(found.c_str());
}

static std::string seReadAttrFile(const char* path) {
    char buf[512] = {0};
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return std::string();
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return std::string();
    buf[n] = 0;
    for (ssize_t i = 0; i < n; i++) if (buf[i] == '\n' || buf[i] == 0) { buf[i] = 0; break; }
    return std::string(buf);
}

jstring nSelinuxCrossSurface(JNIEnv* env, jobject, jstring jdir) {
    std::string current = seReadAttrFile("/proc/self/attr/current");
    std::string prev = seReadAttrFile("/proc/self/attr/prev");
    std::string peersec;
    int sv[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0) {
        char pbuf[512];
        socklen_t plen = sizeof(pbuf);
        if (getsockopt(sv[0], SOL_SOCKET, SO_PEERSEC, pbuf, &plen) == 0 && plen > 0) {
            peersec.assign(pbuf, strnlen(pbuf, plen));
        }
        close(sv[0]);
        close(sv[1]);
    }
    std::string fcon;
    if (jdir) {
        const char* dir = env->GetStringUTFChars(jdir, nullptr);
        if (dir) {
            char xbuf[512];
            ssize_t xn = lgetxattr(dir, "security.selinux", xbuf, sizeof(xbuf) - 1);
            if (xn > 0) { xbuf[xn] = 0; fcon.assign(xbuf, strnlen(xbuf, static_cast<size_t>(xn))); }
            env->ReleaseStringUTFChars(jdir, dir);
        }
    }
    bool selinuxfs = (access("/sys/fs/selinux", F_OK) == 0);
    std::string out = "current=" + current + "\tprev=" + prev + "\tpeersec=" + peersec +
                      "\tfcon=" + fcon + "\tselinuxfs=" + (selinuxfs ? "1" : "0");
    return toJstring(env, out);
}

const JNINativeMethod kMethods[] = {
    {"nSysProp",  "(Ljava/lang/String;)Ljava/lang/String;",  reinterpret_cast<void*>(nSysProp)},
    {"nUname",    "()Ljava/lang/String;",                     reinterpret_cast<void*>(nUname)},
    {"nHostname", "()Ljava/lang/String;",                     reinterpret_cast<void*>(nHostname)},
    {"nIfaceMac", "(Ljava/lang/String;)Ljava/lang/String;",   reinterpret_cast<void*>(nIfaceMac)},
    {"nExec", "(Ljava/lang/String;I)Ljava/lang/String;", reinterpret_cast<void*>(nExec)},
    {"nSysPropClassic", "(Ljava/lang/String;)Ljava/lang/String;", reinterpret_cast<void*>(nSysPropClassic)},
    {"nReadFile", "(Ljava/lang/String;I)Ljava/lang/String;",  reinterpret_cast<void*>(nReadFile)},
    {"nReadFileOrReason", "(Ljava/lang/String;I)Ljava/lang/String;", reinterpret_cast<void*>(nReadFileOrReason)},
    {"nExists",   "(Ljava/lang/String;)Z",                    reinterpret_cast<void*>(nExists)},
    {"nStatPresence", "(Ljava/lang/String;I)Ljava/lang/String;", reinterpret_cast<void*>(nStatPresence)},
    {"nReadlink", "(Ljava/lang/String;)Ljava/lang/String;",   reinterpret_cast<void*>(nReadlink)},
    {"nIds",      "()Ljava/lang/String;",                     reinterpret_cast<void*>(nIds)},
    {"nStatfs",   "(Ljava/lang/String;)Ljava/lang/String;",   reinterpret_cast<void*>(nStatfs)},
    {"nArch",     "()Ljava/lang/String;",                     reinterpret_cast<void*>(nArch)},
    {"nPropAreaHoles", "()Ljava/lang/String;",              reinterpret_cast<void*>(nPropAreaHoles)},
    {"nRawExists",   "(Ljava/lang/String;)Z",               reinterpret_cast<void*>(nRawExists)},
    {"nKernelSpoof", "()Ljava/lang/String;",                reinterpret_cast<void*>(nKernelSpoof)},
    {"nGetGroups",   "()Ljava/lang/String;",                reinterpret_cast<void*>(nGetGroups)},
    {"nAtexitDrift", "()Ljava/lang/String;",                reinterpret_cast<void*>(nAtexitDrift)},
    {"nSelfPath",    "()Ljava/lang/String;",                reinterpret_cast<void*>(nSelfPath)},
    {"nLibcIdentity", "()Ljava/lang/String;",               reinterpret_cast<void*>(nLibcIdentity)},
    {"nStatOwner",   "(Ljava/lang/String;)Ljava/lang/String;", reinterpret_cast<void*>(nStatOwner)},
    {"nStatMode",    "(Ljava/lang/String;)Ljava/lang/String;", reinterpret_cast<void*>(nStatMode)},
    {"nInlineHookScan", "()Ljava/lang/String;", reinterpret_cast<void*>(nInlineHookScan)},
    {"nLinkerMapsGap", "()Ljava/lang/String;", reinterpret_cast<void*>(nLinkerMapsGap)},
    {"nDirZeroWidth","(Ljava/lang/String;[I)Ljava/lang/String;", reinterpret_cast<void*>(nDirZeroWidth)},
    {"nSockDiag",   "()Ljava/lang/String;",                   reinterpret_cast<void*>(nSockDiag)},
    {"nNetlinkRoute", "()Ljava/lang/String;",                 reinterpret_cast<void*>(nNetlinkRoute)},
    {"nSetresuidKill", "()Ljava/lang/String;",                reinterpret_cast<void*>(nSetresuidKill)},
    {"nStatMeta",   "(Ljava/lang/String;)Ljava/lang/String;", reinterpret_cast<void*>(nStatMeta)},
    {"nGpuInfo",    "()Ljava/lang/String;",                   reinterpret_cast<void*>(nGpuInfo)},
    {"nVulkanDevice", "()Ljava/lang/String;",                 reinterpret_cast<void*>(nVulkanDevice)},
    {"nDlPhdr",     "()Ljava/lang/String;",                   reinterpret_cast<void*>(nDlPhdr)},
    {"nFridaPorts", "()Ljava/lang/String;",                   reinterpret_cast<void*>(nFridaPorts)},
    {"nProcNetScan", "()Ljava/lang/String;",                  reinterpret_cast<void*>(nProcNetScan)},
    {"nMapsDeletedExec", "()Ljava/lang/String;",              reinterpret_cast<void*>(nMapsDeletedExec)},
    {"nAnonHoles",  "()Ljava/lang/String;",                   reinterpret_cast<void*>(nAnonHoles)},
    {"nAnonExecElf", "()Ljava/lang/String;",                  reinterpret_cast<void*>(nAnonExecElf)},
    {"nNamedAnonElf", "()Ljava/lang/String;",                 reinterpret_cast<void*>(nNamedAnonElf)},
    {"nAnonElfStruct", "()Ljava/lang/String;",                reinterpret_cast<void*>(nAnonElfStruct)},
    {"nZygiskFootprint", "()Ljava/lang/String;",              reinterpret_cast<void*>(nZygiskFootprint)},
    {"nHeapHookXref", "()Ljava/lang/String;",                 reinterpret_cast<void*>(nHeapHookXref)},
    {"nHiddenRegionXref", "()Ljava/lang/String;",             reinterpret_cast<void*>(nHiddenRegionXref)},
    {"nGapMapped", "()Ljava/lang/String;",                    reinterpret_cast<void*>(nGapMapped)},
    {"nDirList",    "(Ljava/lang/String;)Ljava/lang/String;", reinterpret_cast<void*>(nDirList)},
    {"nUidLiveScanSel", "(III)[I",                            reinterpret_cast<void*>(nUidLiveScanSel)},
    {"nUidPriorityScanSel", "([II)Ljava/lang/String;",        reinterpret_cast<void*>(nUidPriorityScanSel)},
    {"nPropList",   "()[B",                                   reinterpret_cast<void*>(nPropList)},
    {"nSyscallInterposed", "()Ljava/lang/String;",            reinterpret_cast<void*>(nSyscallInterposed)},
    {"nTracerIdentity", "()Ljava/lang/String;",               reinterpret_cast<void*>(nTracerIdentity)},
    {"nPtraceSelfAttach", "()I",                              reinterpret_cast<void*>(nPtraceSelfAttach)},
    {"nSeccompMode",      "()I",                              reinterpret_cast<void*>(nSeccompMode)},
    {"nSeccompProcMode",  "()I",                              reinterpret_cast<void*>(nSeccompProcMode)},
    {"nSeccompFilters",   "()I",                              reinterpret_cast<void*>(nSeccompFilters)},
    {"nVdsoAnomalies",    "()Ljava/lang/String;",             reinterpret_cast<void*>(nVdsoAnomalies)},
    {"nSignalHandlers",   "()Ljava/lang/String;",             reinterpret_cast<void*>(nSignalHandlers)},
    {"nJdwpControlSocket", "()Ljava/lang/String;",            reinterpret_cast<void*>(nJdwpControlSocket)},
    {"nSmapsDirtySystemCode", "()Ljava/lang/String;",         reinterpret_cast<void*>(nSmapsDirtySystemCode)},
    {"nSelinuxOracle",    "()Ljava/lang/String;",             reinterpret_cast<void*>(nSelinuxOracle)},
    {"nSelinuxComputeAv", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;", reinterpret_cast<void*>(nSelinuxComputeAv)},
    {"nSelinuxCrossSurface", "(Ljava/lang/String;)Ljava/lang/String;", reinterpret_cast<void*>(nSelinuxCrossSurface)},
    {"nCgroupUidScan", "(Ljava/lang/String;II)Ljava/lang/String;", reinterpret_cast<void*>(nCgroupUidScan)},
};

}

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void*) {
    JNIEnv* env = nullptr;
    if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK) {
        return JNI_ERR;
    }
    jclass cls = env->FindClass("ru/vd171/vdinfos/probe/NativeBridge");
    if (cls == nullptr) return JNI_ERR;
    if (env->RegisterNatives(cls, kMethods,
                             sizeof(kMethods) / sizeof(kMethods[0])) != JNI_OK) {
        return JNI_ERR;
    }
    return JNI_VERSION_1_6;
}
