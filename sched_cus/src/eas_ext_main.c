/*
* Copyright Statement:
* This software/firmware and related documentation ("MediaTek Software") are
* protected under relevant copyright laws. The information contained herein
* is confidential and proprietary to MediaTek Inc. and/or its licensors.
* Without the prior written permission of MediaTek inc. and/or its licensors,
* any reproduction, modification, use or disclosure of MediaTek Software,
* and information contained herein, in whole or in part, shall be strictly prohibited.
*
* Copyright  (c) 2023 MediaTek Inc. All rights reserved.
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
* THAT IT IS RECEIVER'S SOLE RESPONSIBILITY TO OBTAIN FROM ANY THIRD PARTY ALL PROPER LICENSESss
* CONTAINED IN MEDIATEK SOFTWARE. MEDIATEK SHALL ALSO NOT BE RESPONSIBLE FOR ANY MEDIATEK
* SOFTWARE RELEASES MADE TO RECEIVER'S SPECIFICATION OR TO CONFORM TO A PARTICULAR
* STANDARD OR OPEN FORUM. RECEIVER'S SOLE AND EXCLUSIVE REMEDY AND MEDIATEK'S ENTIRE AND
* CUMULATIVE LIABILITY WITH RESPECT TO THE MEDIATEK SOFTWARE RELEASED HEREUNDER WILL BE,
* AT MEDIATEK'S OPTION, TO REVISE OR REPLACE THE MEDIATEK SOFTWARE AT ISSUE,
* OR REFUND ANY SOFTWARE LICENSE FEES OR SERVICE CHARGE PAID BY RECEIVER TO
* MEDIATEK FOR SUCH MEDIATEK SOFTWARE AT ISSUE.
* The following software/firmware and/or related documentation ("MediaTek Software")
* have been modified by MediaTek Inc. All revisions are subject to any receiver's
* applicable license agreements with MediaTek Inc.
*/

#include <linux/module.h>

#include "eas_ext_ko.h"

#line __LINE__ "vendor/mediatek/kernel_modules/sched_int/src/eas_ext_main.c"

#if IS_ENABLED(CONFIG_MTK_SCHED_GROUP_AWARE)
/*
 * eas_ext_grp.o_shipped was built without
 * -fsanitize-cfi-icall-experimental-normalize-integers. Install freshly built
 * wrappers in the exported hooks so indirect calls from grp_awr.c, flt_cal.c
 * and flt_utility_v2.c see normalized kCFI hashes. The shipped local targets
 * cannot be referenced by name, so capture their pointers after the shipped
 * init publishes them and call them from __nocfi wrappers.
 */
extern void (*grp_awr_update_group_util_hook)(int nr_cpus,
	int nr_grps, int **pcpu_pgrp_u, int **pger_pgrp_u,
	int *pgrp_hint, int **pcpu_pgrp_marg, int **pcpu_pgrp_adpt_rto,
	int **pcpu_pgrp_tar_u, int *map_cpu_ger,
	int top_grp_aware, int **pcpu_pgrp_wetin, int *pcpu_grp_wetin_sum,
	int **pcpu_pgrp_tar_u_grp_m, int *pcpu_o_u, int **margin_for_min_opp,
	int **converge_thr_cap, int **grp_margin, int *cap_min, int *pgrp_tar_u_m,
	int *cpu_tar_util, int shift, int weighting, int *pgrp_parallel_u);
extern void (*grp_awr_update_cpu_tar_util_hook)(int cpu, int nr_grps,
	int *pcpu_tar_u, int *group_nr_running, int **pcpu_pgrp_tar_u,
	int *pcpu_o_u);
extern unsigned int (*grp_cal_rat)(unsigned long long x,
	unsigned long long y);
extern int (*grp_cal_tra)(int x, unsigned int y);

static void (*eas_ext_orig_update_group_util)(int nr_cpus,
	int nr_grps, int **pcpu_pgrp_u, int **pger_pgrp_u,
	int *pgrp_hint, int **pcpu_pgrp_marg, int **pcpu_pgrp_adpt_rto,
	int **pcpu_pgrp_tar_u, int *map_cpu_ger,
	int top_grp_aware, int **pcpu_pgrp_wetin, int *pcpu_grp_wetin_sum,
	int **pcpu_pgrp_tar_u_grp_m, int *pcpu_o_u, int **margin_for_min_opp,
	int **converge_thr_cap, int **grp_margin, int *cap_min, int *pgrp_tar_u_m,
	int *cpu_tar_util, int shift, int weighting, int *pgrp_parallel_u);
static void (*eas_ext_orig_update_cpu_tar_util)(int cpu, int nr_grps,
	int *pcpu_tar_u, int *group_nr_running, int **pcpu_pgrp_tar_u,
	int *pcpu_o_u);
static unsigned int (*eas_ext_orig_cal_rat)(unsigned long long x,
	unsigned long long y);
static int (*eas_ext_orig_cal_tra)(int x, unsigned int y);

static void __nocfi eas_ext_update_group_util(int nr_cpus,
	int nr_grps, int **pcpu_pgrp_u, int **pger_pgrp_u,
	int *pgrp_hint, int **pcpu_pgrp_marg, int **pcpu_pgrp_adpt_rto,
	int **pcpu_pgrp_tar_u, int *map_cpu_ger,
	int top_grp_aware, int **pcpu_pgrp_wetin, int *pcpu_grp_wetin_sum,
	int **pcpu_pgrp_tar_u_grp_m, int *pcpu_o_u, int **margin_for_min_opp,
	int **converge_thr_cap, int **grp_margin, int *cap_min, int *pgrp_tar_u_m,
	int *cpu_tar_util, int shift, int weighting, int *pgrp_parallel_u)
{
	eas_ext_orig_update_group_util(nr_cpus, nr_grps, pcpu_pgrp_u,
		pger_pgrp_u, pgrp_hint, pcpu_pgrp_marg, pcpu_pgrp_adpt_rto,
		pcpu_pgrp_tar_u, map_cpu_ger, top_grp_aware, pcpu_pgrp_wetin,
		pcpu_grp_wetin_sum, pcpu_pgrp_tar_u_grp_m, pcpu_o_u,
		margin_for_min_opp, converge_thr_cap, grp_margin, cap_min,
		pgrp_tar_u_m, cpu_tar_util, shift, weighting, pgrp_parallel_u);
}

static void __nocfi eas_ext_update_cpu_tar_util(int cpu, int nr_grps,
	int *pcpu_tar_u, int *group_nr_running, int **pcpu_pgrp_tar_u,
	int *pcpu_o_u)
{
	eas_ext_orig_update_cpu_tar_util(cpu, nr_grps, pcpu_tar_u,
		group_nr_running, pcpu_pgrp_tar_u, pcpu_o_u);
}

static unsigned int __nocfi eas_ext_cal_rat(unsigned long long x,
	unsigned long long y)
{
	return eas_ext_orig_cal_rat(x, y);
}

static int __nocfi eas_ext_cal_tra(int x, unsigned int y)
{
	return eas_ext_orig_cal_tra(x, y);
}

static void eas_ext_override_hooks(void)
{
	eas_ext_orig_update_group_util = grp_awr_update_group_util_hook;
	eas_ext_orig_update_cpu_tar_util = grp_awr_update_cpu_tar_util_hook;
	eas_ext_orig_cal_rat = grp_cal_rat;
	eas_ext_orig_cal_tra = grp_cal_tra;
	WRITE_ONCE(grp_awr_update_group_util_hook, eas_ext_update_group_util);
	WRITE_ONCE(grp_awr_update_cpu_tar_util_hook, eas_ext_update_cpu_tar_util);
	WRITE_ONCE(grp_cal_rat, eas_ext_cal_rat);
	WRITE_ONCE(grp_cal_tra, eas_ext_cal_tra);
}
#endif

static void __exit eas_ext_exit(void) {}

static int __init eas_ext_init(void)
{
	pr_info("%s %d: eas_ext_init", __func__, __LINE__);
#if IS_ENABLED(CONFIG_MTK_SCHED_GROUP_AWARE)
	register_grp_awr_hooks();
	eas_ext_override_hooks();
#endif
	return 0;
}

module_init(eas_ext_init);
module_exit(eas_ext_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("MediaTek eas_ext");
MODULE_AUTHOR("MediaTek Inc.");