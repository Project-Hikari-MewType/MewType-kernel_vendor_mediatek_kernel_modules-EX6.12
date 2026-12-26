// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2023 MediaTek Inc.
 */

#include <linux/module.h>
#include <linux/version.h>
#include <linux/slab.h>
#include <linux/types.h>

#include "task_turbo_ko.h"

/*
 * task_turbo_hook.o_shipped and task_turbo_api.o_shipped were built without
 * -fsanitize-cfi-icall-experimental-normalize-integers. Route the hooks that
 * point at shipped task_turbo_api functions through freshly built wrappers
 * that call those global entry points directly. Hooks pointing at freshly
 * built kernel functions are left as initialized.
 */
extern int tt_vip_algo(int ct_vip_qualified, int inputDispatcher_tgid,
		       int systemui_tgid, int surfaceFlinger_tgid, bool touching);
extern int disable_tt_vip(u64 enforced_qualified_mask);
extern int wi_add_tgid(int pid);
extern int wi_del_tgid(int pid);
extern int is_target_found(const char *comm, int target);
extern void set_tid_tgid_vip(int pid);
extern void unset_tid_tgid_vip(int pid);
extern void binder_start_vip_inherit(int to_pid, int inherited_vip_prio);
extern void binder_stop_vip_inherit(int pid, int inherited_vip_prio);

extern int (*tt_vip_algo_hook)(int, int, int, int, bool);
extern int (*disable_tt_vip_hook)(u64);
extern int (*wi_add_tgid_hook)(int);
extern int (*wi_del_tgid_hook)(int);
extern int (*is_target_found_hook)(const char *, int);
extern void (*set_tdtgd_hook)(int);
extern void (*unset_tdtgd_hook)(int);
extern void (*binder_start_vip_inherit_hook)(int, int);
extern void (*binder_stop_vip_inherit_hook)(int, int);

static int task_turbo_tt_vip_algo(int ct_vip_qualified, int inputDispatcher_tgid,
				  int systemui_tgid, int surfaceFlinger_tgid,
				  bool touching)
{
	return tt_vip_algo(ct_vip_qualified, inputDispatcher_tgid,
			   systemui_tgid, surfaceFlinger_tgid, touching);
}

static int task_turbo_disable_tt_vip(u64 enforced_qualified_mask)
{
	return disable_tt_vip(enforced_qualified_mask);
}

static int task_turbo_wi_add_tgid(int pid)
{
	return wi_add_tgid(pid);
}

static int task_turbo_wi_del_tgid(int pid)
{
	return wi_del_tgid(pid);
}

static int task_turbo_is_target_found(const char *comm, int target)
{
	return is_target_found(comm, target);
}

static void task_turbo_set_tid_tgid_vip(int pid)
{
	set_tid_tgid_vip(pid);
}

static void task_turbo_unset_tid_tgid_vip(int pid)
{
	unset_tid_tgid_vip(pid);
}

static void task_turbo_binder_start_vip_inherit(int to_pid,
						 int inherited_vip_prio)
{
	binder_start_vip_inherit(to_pid, inherited_vip_prio);
}

static void task_turbo_binder_stop_vip_inherit(int pid,
						int inherited_vip_prio)
{
	binder_stop_vip_inherit(pid, inherited_vip_prio);
}

static void task_turbo_override_hooks(void)
{
	WRITE_ONCE(tt_vip_algo_hook, task_turbo_tt_vip_algo);
	WRITE_ONCE(disable_tt_vip_hook, task_turbo_disable_tt_vip);
	WRITE_ONCE(wi_add_tgid_hook, task_turbo_wi_add_tgid);
	WRITE_ONCE(wi_del_tgid_hook, task_turbo_wi_del_tgid);
	WRITE_ONCE(is_target_found_hook, task_turbo_is_target_found);
	WRITE_ONCE(set_tdtgd_hook, task_turbo_set_tid_tgid_vip);
	WRITE_ONCE(unset_tdtgd_hook, task_turbo_unset_tid_tgid_vip);
	WRITE_ONCE(binder_start_vip_inherit_hook,
		   task_turbo_binder_start_vip_inherit);
	WRITE_ONCE(binder_stop_vip_inherit_hook,
		   task_turbo_binder_stop_vip_inherit);
}

#if (KERNEL_VERSION(6, 12, 0) <= LINUX_VERSION_CODE)
void *kmalloc_trace(struct kmem_cache *s, gfp_t flags, size_t size);
void *kmalloc_trace(struct kmem_cache *s, gfp_t flags, size_t size)
{
	return __kmalloc_cache_noprof(s, flags, size);
}
#endif

#line __LINE__ "vendor/mediatek/kernel_modules/task_turbo_int/src/task_turbo_main.c"

static void __exit task_turbo_v_exit(void) {}

static int __init task_turbo_v_init(void)
{
	init_task_turbo_hook();
	task_turbo_override_hooks();
	pr_info("%s %d: task turbo hook done", __func__, __LINE__);
	return 0;
}

module_init(task_turbo_v_init);
module_exit(task_turbo_v_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("MediaTek task_turbo_v");
MODULE_AUTHOR("MediaTek Inc.");