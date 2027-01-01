// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.

#ifndef HAVE_MINIPAL_THREAD_H
#define HAVE_MINIPAL_THREAD_H

#ifndef HOST_WINDOWS

#include <stdbool.h>
#include <stddef.h>
#include <pthread.h>
#include <minipal/utils.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Get the current thread ID without caching in a TLS variable.
 *
 * @return The current thread ID as a size_t value.
 */
size_t minipal_get_current_thread_id_no_cache(void);

#if !defined(__wasm) || defined(_REENTRANT)
extern PLATFORM_THREAD_LOCAL size_t minipal_cached_thread_id;
#endif

/**
 * Get the current thread ID.
 *
 * @return The current thread ID as a size_t value.
 */
inline size_t minipal_get_current_thread_id(void)
{
#if defined(__wasm) && !defined(_REENTRANT)
    return minipal_get_current_thread_id_no_cache();

#else // !__wasm || _REENTRANT
    if (!minipal_cached_thread_id)
    {
        minipal_cached_thread_id = minipal_get_current_thread_id_no_cache();
    }

    return minipal_cached_thread_id;
#endif // __wasm && !_REENTRANT
}

/**
 * Set the name of the specified thread. Names longer than the platform limit are truncated.
 *
 * @param thread The thread for which to set the name.
 * @param name The desired name for the thread.
 * @return 0 on success, or an error code if the operation fails.
 */
int minipal_set_thread_name(pthread_t thread, const char* name);

/**
 * Get the full range of memory reserved for the current thread's stack.
 *
 * @param low Receives the lowest address of the stack, which is its limit.
 * @param high Receives the highest address of the stack, which is its base.
 * @return true on success, false if the bounds can't be determined.
 */
bool minipal_get_current_thread_stack_bounds(void** low, void** high);

#ifdef __cplusplus
}
#endif // extern "C"

#else // !HOST_WINDOWS

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Get the current thread ID.
 *
 * @return The current thread ID as a size_t value.
 */
size_t minipal_get_current_thread_id(void);

// Use plain types for the parameters to avoid including Windows headers in this file.
/**
 * Wraps the Windows API SetThreadpoolWait function and catches exceptions of type STATUS_THREADPOOL_HANDLE_EXCEPTION,
 * returning their inner status. Exceptions with other codes are not caught.
 *
 * @param pwa Pointer to a TP_WAIT structure that represents the wait object.
 * @param h Optional handle to the wait object. Can be NULL.
 * @param pftTimeout Optional pointer to a FILETIME structure that specifies the timeout. Can be NULL.
 * @return The NTSTATUS code resulting from the operation. If the operation is successful, returns STATUS_SUCCESS.
 * If an error occurs, returns the corresponding NTSTATUS error code.
 */
long minipal_set_win32_threadpool_wait_checked(_Inout_ void* pwa, _In_opt_ void* h, _In_opt_ void* pftTimeout);

#ifdef __cplusplus
}
#endif // extern "C"

#endif // !HOST_WINDOWS

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Get the current process ID.
 *
 * @return The current process ID.
 */
uint32_t minipal_get_current_process_id(void);

#ifdef __cplusplus
}
#endif // extern "C"

#endif // HAVE_MINIPAL_THREAD_H
