#pragma once

// Protothreads via computed goto (GNU/Clang extension: `&&label`, `goto *ptr`).

struct protothread_state;

typedef void (*pt_fn)(struct protothread_state *pt_state);

typedef struct protothread_state {
  void *resume_label;
  pt_fn self;
  struct protothread_state *caller;
  void *locals;
  int error;
  bool done;
} protothread_state;

// Aliasing
#define PT_CONCAT_(a, b) a##b
#define PT_CONCAT(a, b) PT_CONCAT_(a, b)
// NOTE: Maybe transition to __COUNTER__
#define PT_LABEL_NAME PT_CONCAT(pt_resume_, __LINE__)

#define PT_BEGIN(pt_ptr, fn)                                                   \
  do {                                                                         \
    (pt_ptr)->self = fn;                                                       \
    if ((pt_ptr)->resume_label)                                                \
      goto *(pt_ptr)->resume_label;                                            \
  } while (0);

#define PT_ASYNC(pt_ptr, task)                                                 \
  do {                                                                         \
    (pt_ptr)->resume_label = &&PT_LABEL_NAME;                                  \
    task;                                                                      \
    return;                                                                    \
  PT_LABEL_NAME:;                                                              \
  } while (0)

#define PT_AWAIT(pt_ptr, poll_fn)                                              \
  while (!(pt_ptr)->done) {                                                    \
    poll_fn;                                                                   \
  }

#define PT_END(pt_ptr)                                                         \
  (pt_ptr)->resume_label = nullptr;                                            \
  (pt_ptr)->done = true;                                                       \
  if ((pt_ptr)->caller) {                                                      \
    (pt_ptr)->caller->self((pt_ptr)->caller);                                  \
  }
