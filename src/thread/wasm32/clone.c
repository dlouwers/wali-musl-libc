#include <stdint.h>
#include "pthread_impl.h"
#include <unistd.h>

struct __wali_clone_arg {
	void *stack;      /* offset 0, read by __wali_clone_entry */
	void *tls_base;   /* offset 4 */
	int (*func)(void *);
	void *arg;
};

hidden int __wali_clone_entry(struct __wali_clone_arg *);

static void *get_tls_base(void)
{
	void *p;
	__asm__ volatile(".globaltype __tls_base, i32\n"
	                 "global.get __tls_base\n"
	                 "local.set %0" : "=r"(p));
	return p;
}

hidden int __wali_clone_entry_C(struct __wali_clone_arg *a)
{
	int status = a->func(a->arg);
	_exit(status);
}

/* Marker for LinuxOnTab's worker: this module's clone sets the child's
 * stack pointer itself, so a CLONE_VM|CLONE_VFORK clone keeps CLONE_VM. */
__attribute__((export_name("__lot_clone_sets_sp"))) int __lot_clone_sets_sp(void) { return 1; }

int __clone(int (*func)(void *), void *stack, int flags, void *arg, ...)
{
	uintptr_t sp = (uintptr_t)stack & -16;
	sp -= (sizeof(struct __wali_clone_arg) + 15) & -16;
	struct __wali_clone_arg *a = (void *)sp;
	a->stack = (void *)sp;
	a->tls_base = get_tls_base();
	a->func = func;
	a->arg = arg;
	return __wali_clone_import((int (*)(void *))__wali_clone_entry, stack, flags, a);
}
