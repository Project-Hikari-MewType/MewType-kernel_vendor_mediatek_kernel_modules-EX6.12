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

#include "cpuqos_ext_ko.h"

#if IS_ENABLED(CONFIG_MTK_CPUQOS_EXT)
/*
 * cpuqos_build_utility.o_shipped was built without
 * -fsanitize-cfi-icall-experimental-normalize-integers. Install freshly built
 * wrappers in the exported hooks so indirect calls from cpuqos_v3_proto.c see
 * normalized kCFI hashes. The shipped local map_css_pd cannot be referenced
 * by name, so capture its pointer after the shipped init publishes it and
 * call it from a __nocfi wrapper.
 */
extern void write_cpuqos_v3_pd(int pd);
extern void (*mtk_cpuqos_set)(int pd);
extern int (*mtk_cpuqos_css_map)(int id);

static int (*cpuqos_ext_orig_css_map)(int id);

static void cpuqos_ext_set_pd(int pd)
{
	write_cpuqos_v3_pd(pd);
}

static int __nocfi cpuqos_ext_map_css_pd(int id)
{
	return cpuqos_ext_orig_css_map(id);
}

static void cpuqos_ext_override_hooks(void)
{
	cpuqos_ext_orig_css_map = mtk_cpuqos_css_map;
	WRITE_ONCE(mtk_cpuqos_set, cpuqos_ext_set_pd);
	WRITE_ONCE(mtk_cpuqos_css_map, cpuqos_ext_map_css_pd);
}
#endif

static void __exit mtk_cpuqos_ext_exit(void) {}

static int __init mtk_cpuqos_ext_init(void)
{
#if IS_ENABLED(CONFIG_MTK_CPUQOS_EXT)
	pr_info("%s %d: mtk_cpuqos_ext_init", __func__, __LINE__);
	mtk_cpuqos_v3_init();
	cpuqos_ext_override_hooks();
#endif
	return 0;
}

module_init(mtk_cpuqos_ext_init);
module_exit(mtk_cpuqos_ext_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("MediaTek scheduler ext");
MODULE_AUTHOR("MediaTek Inc.");
