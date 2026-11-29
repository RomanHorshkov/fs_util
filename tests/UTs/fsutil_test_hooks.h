/**
 * @file fsutil_test_hooks.h
 * @brief Private syscall seam for the fs_util unit tests.
 *
 * Only exists in a build compiled with -DFS_UTIL_TESTING (see the FS_SYS_* macros in
 * fsutil.c). A release/production build never includes this header and exports none of
 * these symbols. The unit tests replace individual entries to make a kernel call fail
 * exactly where a real filesystem would not fail on demand, then call
 * fs_test_hooks_reset() to put the real libc functions back.
 *
 * @author  Roman Horshkov <github.com/RomanHorshkov>
 * @date    2026
 * (c) 2026
 */

#ifndef FSUTIL_TEST_HOOKS_H
#define FSUTIL_TEST_HOOKS_H

#include <dirent.h>
#include <stddef.h>
#include <sys/stat.h>
#include <sys/types.h>

typedef struct g_fs_test_hooks
{
    int (*open)(const char* path, int flags);
    int (*openat)(int dirfd, const char* name, int flags, mode_t mode);
    int (*mkdirat)(int dirfd, const char* name, mode_t mode);
    int (*fchmod)(int fd, mode_t mode);
    int (*fchmodat)(int dirfd, const char* name, mode_t mode);
    int (*fstat)(int fd, struct stat* st);
    int (*fcntl)(int fd, int cmd, int arg);
    int (*fsync)(int fd);
    int (*fdatasync)(int fd);
    ssize_t (*read)(int fd, void* buf, size_t len);
    ssize_t (*write)(int fd, const void* buf, size_t len);
    ssize_t (*pread)(int fd, void* buf, size_t len, off_t offset);
    ssize_t (*pwrite)(int fd, const void* buf, size_t len, off_t offset);
    int (*renameat)(int old_dirfd, const char* old_name, int new_dirfd, const char* new_name);
    int (*renameat2)(int old_dirfd, const char* old_name, int new_dirfd, const char* new_name, unsigned int flags);
    int (*unlinkat)(int dirfd, const char* name, int flags);
    int (*symlinkat)(const char* target, int dirfd, const char* name);
    int (*linkat)(int old_dirfd, const char* old_name, int new_dirfd, const char* new_name, int flags);
    int (*fstatat)(int dirfd, const char* name, struct stat* st, int flags);
    ssize_t (*readlinkat)(int dirfd, const char* name, char* buf, size_t size);
    DIR* (*fdopendir)(int fd);
    struct dirent* (*readdir)(DIR* dir);
} fs_test_hooks_t;

/** The live table consulted by every FS_SYS_* call in a test build. */
extern fs_test_hooks_t g_fs_test_hooks;

/** Restore every entry to the real libc function. Call from every test teardown. */
void fs_test_hooks_reset(void);

#endif /* FSUTIL_TEST_HOOKS_H */
