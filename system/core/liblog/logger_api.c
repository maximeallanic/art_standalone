/*
 * The logger API liblog gained in Android 11 (<android/log.h>, LIBLOG_R): pluggable logger and
 * aborter, a process-wide minimum priority and default tag. Android system libraries built
 * since then (a native bridge, for one) call it; the messages end up in this liblog's
 * __android_log_buf_write, like every other log line.
 */

#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <android/log.h>

int __android_log_buf_write(int bufID, int prio, const char *tag, const char *msg);

struct __android_log_message {
    size_t struct_size;
    int32_t buffer_id;
    int32_t priority;
    const char *tag;
    const char *file;
    uint32_t line;
    const char *message;
};

typedef void (*__android_logger_function)(const struct __android_log_message *log_message);
typedef void (*__android_aborter_function)(const char *abort_message);

#define LOG_ID_DEFAULT (-1)
#define LOG_ID_MAIN 0

void __android_log_logd_logger(const struct __android_log_message *log_message);
void __android_log_default_aborter(const char *abort_message);

static _Atomic(__android_logger_function) logger = __android_log_logd_logger;
static _Atomic(__android_aborter_function) aborter = __android_log_default_aborter;
static _Atomic int32_t minimum_priority = ANDROID_LOG_DEFAULT;
static _Atomic(char *) default_tag;

void __android_log_logd_logger(const struct __android_log_message *log_message)
{
    int buffer_id = log_message->buffer_id == LOG_ID_DEFAULT ? LOG_ID_MAIN : log_message->buffer_id;

    __android_log_buf_write(buffer_id, log_message->priority, log_message->tag, log_message->message);
}

void __android_log_stderr_logger(const struct __android_log_message *log_message)
{
    fprintf(stderr, "%s: %s\n", log_message->tag ? log_message->tag : "", log_message->message);
}

void __android_log_set_logger(__android_logger_function new_logger)
{
    logger = new_logger;
}

void __android_log_write_log_message(struct __android_log_message *log_message)
{
    int32_t minimum = minimum_priority;

    if (minimum != ANDROID_LOG_DEFAULT && log_message->priority < minimum)
        return;
    if (log_message->tag == NULL)
        log_message->tag = default_tag;
    logger(log_message);
}

void __android_log_default_aborter(const char *abort_message)
{
    abort();
}

void __android_log_set_aborter(__android_aborter_function new_aborter)
{
    aborter = new_aborter;
}

void __android_log_call_aborter(const char *abort_message)
{
    aborter(abort_message);
}

int32_t __android_log_set_minimum_priority(int32_t priority)
{
    return atomic_exchange(&minimum_priority, priority);
}

int32_t __android_log_get_minimum_priority(void)
{
    return minimum_priority;
}

void __android_log_set_default_tag(const char *tag)
{
    /* kept for the life of the process, as callers may still be logging with the old one */
    atomic_store(&default_tag, strdup(tag));
}

/* Android writes these to the event log as a "SafetyNet" event; there is no event log here, so
 * they go to the main log, readable. */
int __android_log_error_write(int tag, const char *sub_tag, int32_t uid, const char *data, uint32_t data_len)
{
    return __android_log_print(ANDROID_LOG_WARN, "SafetyNet", "0x%x %s uid=%d: %.*s", tag, sub_tag, uid,
                               (int)data_len, data ? data : "");
}
