	.text
	.globaltype	__stack_pointer, i32
	.globaltype	__tls_base, i32
	.functype	__wali_clone_entry_C (i32) -> (i32)

	.hidden	__wali_clone_entry
	.globl	__wali_clone_entry
	.type	__wali_clone_entry,@function
# int __wali_clone_entry(struct __wali_clone_arg *a): runs in the clone child.
# Install the child stack and the caller's TLS before any C code runs.
#   offsetof(stack) = 0, offsetof(tls_base) = 4
__wali_clone_entry:
	.functype	__wali_clone_entry (i32) -> (i32)
	local.get	0
	i32.load	0
	global.set	__stack_pointer
	local.get	0
	i32.load	4
	global.set	__tls_base
	local.get	0
	call	__wali_clone_entry_C
	end_function
