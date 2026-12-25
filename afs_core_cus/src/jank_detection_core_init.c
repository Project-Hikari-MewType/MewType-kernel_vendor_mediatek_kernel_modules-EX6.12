/*
 * Copyright (c) 2024, MediaTek Inc. All rights reserved.
 *
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws.
 * The information contained herein is confidential and proprietary to
 * MediaTek Inc. and/or its licensors.
 * Except as otherwise provided in the applicable licensing terms with
 * MediaTek Inc. and/or its licensors, any reproduction, modification, use or
 * disclosure of MediaTek Software, and information contained herein, in whole
 * or in part, shall be strictly prohibited.
*/

#include <linux/module.h>

extern void model_init(void);
extern void model_exit(void);

/*
 * jank_detection_core.o_shipped was built without
 * -fsanitize-cfi-icall-experimental-normalize-integers, unlike the rest of
 * the kernel and jank_detection_common_utils.ko. The function pointers below
 * are called through normalized kCFI guards from the common module, so point
 * them at freshly built wrappers that call the global shipped entry points
 * directly.
 */
extern void collect_time_init(void);
extern void update_tree(int capacity_area, int frame_length);
extern void predict_tree(int perf_index, int buffer_count,
			 unsigned long long frame_id);
extern void init_tree(int pid);
extern void free_tree(void);
extern void forcepull(void);

extern void (*collect_time_init_fp)(void);
extern void (*update_tree_fp)(int capacity_area, int frame_length);
extern void (*predict_tree_fp)(int perf_index, int buffer_count,
			       unsigned long long frame_id);
extern void (*init_tree_fp)(int pid);
extern void (*free_tree_fp)(void);
extern void (*forcepull_fp)(void);

static void jank_collect_time_init(void)
{
	collect_time_init();
}

static void jank_update_tree(int capacity_area, int frame_length)
{
	update_tree(capacity_area, frame_length);
}

static void jank_predict_tree(int perf_index, int buffer_count,
			      unsigned long long frame_id)
{
	predict_tree(perf_index, buffer_count, frame_id);
}

static void jank_init_tree(int pid)
{
	init_tree(pid);
}

static void jank_free_tree(void)
{
	free_tree();
}

static void jank_forcepull(void)
{
	forcepull();
}

static void jank_override_common_hooks(void)
{
	WRITE_ONCE(collect_time_init_fp, jank_collect_time_init);
	WRITE_ONCE(update_tree_fp, jank_update_tree);
	WRITE_ONCE(predict_tree_fp, jank_predict_tree);
	WRITE_ONCE(init_tree_fp, jank_init_tree);
	WRITE_ONCE(free_tree_fp, jank_free_tree);
	WRITE_ONCE(forcepull_fp, jank_forcepull);
}

static int __init jank_detection_init(void) {
  model_init();
  jank_override_common_hooks();
  return 0;
}

static void __exit jank_detection_exit(void) { model_exit(); }

module_init(jank_detection_init);
module_exit(jank_detection_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("MediaTek Jank Detection");
MODULE_AUTHOR("MediaTek Inc.");
