/* Copyright Statement:
 *
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws. The information contained herein
 * is confidential and proprietary to MediaTek Inc. and/or its licensors.
 * Without the prior written permission of MediaTek inc. and/or its licensors,
 * any reproduction, modification, use or disclosure of MediaTek Software,
 * and information contained herein, in whole or in part, shall be strictly prohibited.
 */
/* MediaTek Inc. (C) 2024. All rights reserved.
 *
 * BY OPENING THIS FILE, RECEIVER HEREBY UNEQUIVOCALLY ACKNOWLEDGES AND AGREES
 * THAT THE SOFTWARE/FIRMWARE AND ITS DOCUMENTATIONS ("MEDIATEK SOFTWARE")
 * RECEIVED FROM MEDIATEK AND/OR ITS REPRESENTATIVES ARE PROVIDED TO RECEIVER ON
 * AN "AS-IS" BASIS ONLY. MEDIATEK EXPRESSLY DISCLAIMS ANY AND ALL WARRANTIES,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE OR NONINFRINGEMENT.
 * NEITHER DOES MEDIATEK PROVIDE ANY WARRANTY WHATSOEVER WITH RESPECT TO THE
 * SOFTWARE OF ANY THIRD PARTY WHICH MAY BE USED BY, INCORPORATED IN, OR
 * SUPPLIED WITH THE MEDIATEK SOFTWARE, AND RECEIVER AGREES TO LOOK ONLY TO SUCH
 * THIRD PARTY FOR ANY WARRANTY CLAIM RELATING THERETO. RECEIVER EXPRESSLY ACKNOWLEDGES
 * THAT IT IS RECEIVER\'S SOLE RESPONSIBILITY TO OBTAIN FROM ANY THIRD PARTY ALL PROPER LICENSES
 * CONTAINED IN MEDIATEK SOFTWARE. MEDIATEK SHALL ALSO NOT BE RESPONSIBLE FOR ANY MEDIATEK
 * SOFTWARE RELEASES MADE TO RECEIVER\'S SPECIFICATION OR TO CONFORM TO A PARTICULAR
 * STANDARD OR OPEN FORUM. RECEIVER\'S SOLE AND EXCLUSIVE REMEDY AND MEDIATEK\'S ENTIRE AND
 * CUMULATIVE LIABILITY WITH RESPECT TO THE MEDIATEK SOFTWARE RELEASED HEREUNDER WILL BE,
 * AT MEDIATEK\'S OPTION, TO REVISE OR REPLACE THE MEDIATEK SOFTWARE AT ISSUE,
 * OR REFUND ANY SOFTWARE LICENSE FEES OR SERVICE CHARGE PAID BY RECEIVER TO
 * MEDIATEK FOR SUCH MEDIATEK SOFTWARE AT ISSUE.
 *
 * The following software/firmware and/or related documentation ("MediaTek Software")
 * have been modified by MediaTek Inc. All revisions are subject to any receiver\'s
 * applicable license agreements with MediaTek Inc.
 */

#include <linux/module.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include "game_ec_private.h"
#include "game_lc_private.h"
#include <linux/of.h>

#define HWCODE_IDX		20
#define SEGMENT_IDX		30

/*
 * game_ec_private_quark.o_shipped and game_lc_private_quark.o_shipped were
 * built without -fsanitize-cfi-icall-experimental-normalize-integers.
 * Register freshly built wrappers instead of the stale indirect targets:
 *
 * - game_ec_private_quark registers its local sched_before_yield through
 *   game_register_func(). Fill both vendor-hook slots first so the shipped
 *   registration fails with -EBUSY, and forward to the shipped local target
 *   through a __nocfi wrapper (the local symbol cannot be referenced by name).
 * - lc_init() publishes its local lc_cal_freq through lc_cal_freq_fp. Replace
 *   that hook with a fresh wrapper that direct-calls the global lc_cal_freq.
 */
extern void game_register_func(void *funcPtr, void *data);
extern int lc_cal_freq(int *now_freq, int *now_freq_max, int tid,
		int cluster, int window_loading, int lc_ub, int lc_lb, int prev_freq,
		int limit_min_freq, int limit_max_freq, int bhr_opp_local);
extern int (*lc_cal_freq_fp)(int *now_freq, int *now_freq_max, int tid,
		int cluster, int window_loading, int lc_ub, int lc_lb, int prev_freq,
		int limit_min_freq, int limit_max_freq, int bhr_opp_local);

#define GAME_EC_SCHED_BEFORE_YIELD_OFFSET	0x38

typedef void (*game_sched_yield_hook_t)(void *data, long *skip);

static game_sched_yield_hook_t game_orig_sched_before_yield;
static bool game_sched_ec_ready;

static void __nocfi game_sched_before_yield_wrapper(void *data, long *skip)
{
	if (READ_ONCE(game_sched_ec_ready))
		game_orig_sched_before_yield(data, skip);
}

static void game_sched_before_yield_fill(void *data, long *skip)
{
}

static int game_lc_cal_freq(int *now_freq, int *now_freq_max, int tid,
		int cluster, int window_loading, int lc_ub, int lc_lb, int prev_freq,
		int limit_min_freq, int limit_max_freq, int bhr_opp_local)
{
	return lc_cal_freq(now_freq, now_freq_max, tid, cluster,
		window_loading, lc_ub, lc_lb, prev_freq,
		limit_min_freq, limit_max_freq, bhr_opp_local);
}

static int dev_initialized;
struct devinfo_tag {
	unsigned int data_size;
	unsigned int data[300];
};

static const struct devinfo_tag* get_devinfo_tag(void)
{
	static const struct devinfo_tag *tags;

	if (likely(dev_initialized))
		return tags;

	if (!dev_initialized) {
		struct device_node *np;

		np = of_find_node_by_path("/chosen");
		if (np) {
			tags = (struct devinfo_tag*) of_get_property(np, "atag,devinfo", NULL);
			of_node_put(np);
		}
		dev_initialized = 1;
	}

	return tags;
}

void get_devinfo_hwcode_segment(unsigned int *chip_code, unsigned int *segment_mask)
{
	const struct devinfo_tag *tags;

	tags = get_devinfo_tag();
	if (!tags) {
		pr_debug("%s: devinfo property missing\n", __func__);
		*chip_code = 0; // Set default or error value
		*segment_mask = 0; // Set default or error value
		return;
	}

	*chip_code = tags->data[HWCODE_IDX];
	*segment_mask = tags->data[SEGMENT_IDX];

	pr_debug("[%s] hw_code:0x%x seg:0x%x\n", __func__, *chip_code, *segment_mask);
}

static void __exit game_exit(void)
{
	engine_cooler_exit();
	lc_exit();
}

static int __init game_init(void)
{
	unsigned int chip_code = 0, segment_mask = 0;

	dev_initialized = 0;

	game_orig_sched_before_yield =
		(game_sched_yield_hook_t)((unsigned long)engine_cooler_init +
			GAME_EC_SCHED_BEFORE_YIELD_OFFSET);
	game_register_func(game_sched_before_yield_wrapper, NULL);
	game_register_func(game_sched_before_yield_fill, NULL);
	engine_cooler_init();
	WRITE_ONCE(game_sched_ec_ready, true);
	get_devinfo_hwcode_segment(&chip_code, &segment_mask);
	lc_init(chip_code, segment_mask);
	if (lc_cal_freq_fp)
		WRITE_ONCE(lc_cal_freq_fp, game_lc_cal_freq);
	return 0;
}

module_init(game_init);
module_exit(game_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("MediaTek GAME");
MODULE_AUTHOR("MediaTek Inc.");
