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
#include "mtk_em_ko.h"

#line __LINE__ "vendor/mediatek/kernel_modules/sched_int/src/mtk_em/mtk_em_main.c"

/*
 * The shipped mtk_em bitcode was built without
 * -fsanitize-cfi-icall-experimental-normalize-integers. init_mtk_em_hook()
 * publishes stale indirect-call targets into the exported scheduler hooks.
 * Install freshly built wrappers in every exported hook so callers built
 * with CONFIG_CFI_ICALL_NORMALIZE_INTEGERS see normalized kCFI hashes.
 *
 * All shipped targets are global symbols, so the wrappers can direct-call
 * them without an internal kCFI check. The shipped bitcode itself contains
 * no indirect calls, only direct branches and inline asm.
 */
struct curr_collab_state_struct;
struct dsu_state;

extern void (*init_collab_driver_hook)(int *nr_collab_type);
extern void (*init_wl_collab_mask_driver_hook)(int **wl_collab_type_mapping_mask);
extern void (*change_dpt_support_driver_hook)(int turn_on);
extern void (*set_curr_collab_state_driver_hook)(
	struct curr_collab_state_struct *__curr_collab_state);
extern void (*set_val_m_driver_hook)(int *val_m);
extern int (*is_dpt_support_driver_hook)(void);
extern void (*set_v_driver_hook)(int v);

extern int (*mtk_opp2cap_hook)(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_2, int *val_r, int *val_s, int val_m, int r_o);
extern int (*mtk_opp2freq_hook)(int cpu, int opp, int quant, int wl);
extern int (*mtk_opp2pwr_eff_hook)(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_2, int *val_3, int *val_r1, int *val_r2,
	int *val_s, int val_m, int r_o);
extern int (*mtk_opp2dyn_pwr_hook)(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_r, int *val_s, int val_m, int r_o);
extern int (*mtk_opp2volt_hook)(int cpu, int opp, int quant, int wl);
extern int (*mtk_cpu_opp2dsu_freq_hook)(int cpu, int opp, int quant, int wl);
extern int (*mtk_util2opp_hook)(int cpu, int util, int quant, int wl,
	int *val_1, int *val_2, int *val_3, int *val_4, int *val_r, int *val_s,
	int val_m, int r_o);
extern int (*mtk_freq2opp_hook)(int cpu, int freq, int quant, int wl);
extern int (*mtk_cpu_volt2opp_hook)(int cpu, int volt, int quant, int wl);
extern int (*mtk_leakage_hook)(int cpu, int opp, int temperature);
extern int (*mtk_dsu_weighting_hook)(int wl, int cpu);
extern int (*mtk_emi_weighting_hook)(int wl, int cpu);
extern int (*mtk_dsu_freq2opp_hook)(int freq);
extern int (*mtk_dsu_volt2opp_hook)(int volt);
extern struct dsu_state *(*mtk_dsu_opp_ps_hook)(int wl, int opp);
extern int (*mtk_dsu_freq_hook)(void);
extern int (*mtk_data_hook)(int *data);
extern void (*mtk_sched_test_hook)(int *data);
extern int (*mtk_dsu_freq_agg_hook)(int cpu, int max_freq_in_gear, int quant,
	int wl, int *dsu_target_freq);
extern unsigned long (*get_freq_volt_hook)(int cpu, unsigned long freq,
	int quant, int wl);
extern unsigned long (*get_cpu_power_hook)(unsigned int mtk_em,
	unsigned int get_lkg, int quant, int wl, int *dpt_pwr_eff_val,
	int *val_s, int val_m, int r_o, int this_cpu, int *cpu_temp, int opp,
	unsigned int cpumask_val, unsigned long *data, unsigned long *output);
extern unsigned long (*get_cpu_pwr_eff_hook)(int cpu, unsigned long pd_freq,
	int quant, int wl, int *dpt_opp_val, int *dpt_pwr_eff_val, int *val_s,
	int val_m, int r_o, int temperature, unsigned long extern_volt,
	unsigned long *output);
extern int (*dsu_freq_changed_hook)(void *private);
extern unsigned long (*update_dsu_status_hook)(void *private, int quant,
	unsigned int wl, unsigned int gear_idx, unsigned long freq,
	int this_cpu, int dst_cpu, unsigned int *output);
extern void (*eenv_dsu_init_hook)(void *private, int quant, unsigned int wl,
	int PERCORE_L3_BW, unsigned int cpumask_val, void *base,
	void *dsu_ctrl_base, unsigned long *pd_base_freq,
	unsigned int dsu_ceiling_freq, int dsu_temp, unsigned int *val,
	unsigned int *output);
extern unsigned long (*mtk_get_dsu_pwr_hook)(int wl, int dst_cpu,
	unsigned long task_util, unsigned long total_util, void *private,
	unsigned int extern_volt, int dsu_pwr_enable, int PERCORE_L3_BW,
	void *base, int *data);
extern int (*mtk_eas_hook)(void);
extern unsigned long (*calc_eff_hook)(unsigned int first_cpu, int opp,
	unsigned int temp, unsigned long dyn_power, unsigned int cap);

/* Shipped globals in the same module, called directly by the wrappers. */
extern void init_collab_vendor(int *nr_collab_type);
extern void init_wl_collab_mask_vendor(int **wl_collab_type_mapping_mask);
extern void change_dpt_support(int turn_on);
extern void set_curr_collab_state_vendor(
	struct curr_collab_state_struct *__curr_collab_state);
extern void set_val_m_vendor(int *val_m);
extern int is_dpt_support(void);
extern void set_val_m_decrypt(int v);

extern int mtk_opp2cap(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_2, int *val_r, int *val_s, int val_m, int r_o);
extern int mtk_opp2freq(int cpu, int opp, int quant, int wl);
extern int mtk_opp2pwr_eff(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_2, int *val_3, int *val_r1, int *val_r2,
	int *val_s, int val_m, int r_o);
extern int mtk_opp2dyn_pwr(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_r, int *val_s, int val_m, int r_o);
extern int mtk_opp2volt(int cpu, int opp, int quant, int wl);
extern int mtk_cpu_opp2dsu_freq(int cpu, int opp, int quant, int wl);
extern int mtk_util2opp_o1(int cpu, int util, int quant, int wl,
	int *val_1, int *val_2, int *val_3, int *val_4, int *val_r, int *val_s,
	int val_m, int r_o);
extern int mtk_cpu_freq2opp_o1(int cpu, int freq, int quant, int wl);
extern int mtk_cpu_volt2opp_o1(int cpu, int volt, int quant, int wl);
extern int mtk_leakage(int cpu, int opp, int temperature);
extern int mtk_dsu_weighting(int wl, int cpu);
extern int mtk_emi_weighting(int wl, int cpu);
extern int mtk_dsu_freq2opp_o1(int freq);
extern int mtk_dsu_volt2opp_o1(int volt);
extern struct dsu_state *mtk_dsu_opp_ps(int wl, int opp);
extern int mtk_dsu_freq(void);
extern int mtk_em_data(int *data);
extern void mtk_sched_test(int *data);
extern int mtk_dsu_freq_agg(int cpu, int max_freq_in_gear, int quant,
	int wl, int *dsu_target_freq);
extern unsigned long mtk_get_freq_volt(int cpu, unsigned long freq,
	int quant, int wl);
extern unsigned long mtk_get_cpu_power(unsigned int mtk_em,
	unsigned int get_lkg, int quant, int wl, int *dpt_pwr_eff_val,
	int *val_s, int val_m, int r_o, int this_cpu, int *cpu_temp, int opp,
	unsigned int cpumask_val, unsigned long *data, unsigned long *output);
extern unsigned long mtk_get_cpu_pwr_eff(int cpu, unsigned long pd_freq,
	int quant, int wl, int *dpt_opp_val, int *dpt_pwr_eff_val, int *val_s,
	int val_m, int r_o, int temperature, unsigned long extern_volt,
	unsigned long *output);
extern int mtk_dsu_freq_changed(void *private);
extern unsigned long mtk_update_dsu_status(void *private, int quant,
	unsigned int wl, unsigned int gear_idx, unsigned long freq,
	int this_cpu, int dst_cpu, unsigned int *output);
extern void mtk_eenv_dsu_init(void *private, int quant, unsigned int wl,
	int PERCORE_L3_BW, unsigned int cpumask_val, void *base,
	void *dsu_ctrl_base, unsigned long *pd_base_freq,
	unsigned int dsu_ceiling_freq, int dsu_temp, unsigned int *val,
	unsigned int *output);
extern unsigned long mtk_get_dsu_pwr(int wl, int dst_cpu,
	unsigned long task_util, unsigned long total_util, void *private,
	unsigned int extern_volt, int dsu_pwr_enable, int PERCORE_L3_BW,
	void *base, int *data);
extern int mtk_em_done(void);
extern unsigned long calc_eff(unsigned int first_cpu, int opp,
	unsigned int temp, unsigned long dyn_power, unsigned int cap);

static void mtk_em_wrap_init_collab(int *nr_collab_type)
{
	init_collab_vendor(nr_collab_type);
}

static void mtk_em_wrap_init_wl_collab_mask(
	int **wl_collab_type_mapping_mask)
{
	init_wl_collab_mask_vendor(wl_collab_type_mapping_mask);
}

static void mtk_em_wrap_change_dpt_support(int turn_on)
{
	change_dpt_support(turn_on);
}

static void mtk_em_wrap_set_curr_collab_state(
	struct curr_collab_state_struct *__curr_collab_state)
{
	set_curr_collab_state_vendor(__curr_collab_state);
}

static void mtk_em_wrap_set_val_m(int *val_m)
{
	set_val_m_vendor(val_m);
}

static int mtk_em_wrap_is_dpt_support(void)
{
	return is_dpt_support();
}

static void mtk_em_wrap_set_v(int v)
{
	set_val_m_decrypt(v);
}

static int mtk_em_wrap_opp2cap(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_2, int *val_r, int *val_s, int val_m, int r_o)
{
	return mtk_opp2cap(cpu, opp, quant, wl, val_1, val_2, val_r, val_s,
		val_m, r_o);
}

static int mtk_em_wrap_opp2freq(int cpu, int opp, int quant, int wl)
{
	return mtk_opp2freq(cpu, opp, quant, wl);
}

static int mtk_em_wrap_opp2pwr_eff(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_2, int *val_3, int *val_r1, int *val_r2,
	int *val_s, int val_m, int r_o)
{
	return mtk_opp2pwr_eff(cpu, opp, quant, wl, val_1, val_2, val_3,
		val_r1, val_r2, val_s, val_m, r_o);
}

static int mtk_em_wrap_opp2dyn_pwr(int cpu, int opp, int quant, int wl,
	int *val_1, int *val_r, int *val_s, int val_m, int r_o)
{
	return mtk_opp2dyn_pwr(cpu, opp, quant, wl, val_1, val_r, val_s,
		val_m, r_o);
}

static int mtk_em_wrap_opp2volt(int cpu, int opp, int quant, int wl)
{
	return mtk_opp2volt(cpu, opp, quant, wl);
}

static int mtk_em_wrap_cpu_opp2dsu_freq(int cpu, int opp, int quant, int wl)
{
	return mtk_cpu_opp2dsu_freq(cpu, opp, quant, wl);
}

static int mtk_em_wrap_util2opp(int cpu, int util, int quant, int wl,
	int *val_1, int *val_2, int *val_3, int *val_4, int *val_r, int *val_s,
	int val_m, int r_o)
{
	return mtk_util2opp_o1(cpu, util, quant, wl, val_1, val_2, val_3,
		val_4, val_r, val_s, val_m, r_o);
}

static int mtk_em_wrap_freq2opp(int cpu, int freq, int quant, int wl)
{
	return mtk_cpu_freq2opp_o1(cpu, freq, quant, wl);
}

static int mtk_em_wrap_cpu_volt2opp(int cpu, int volt, int quant, int wl)
{
	return mtk_cpu_volt2opp_o1(cpu, volt, quant, wl);
}

static int mtk_em_wrap_leakage(int cpu, int opp, int temperature)
{
	return mtk_leakage(cpu, opp, temperature);
}

static int mtk_em_wrap_dsu_weighting(int wl, int cpu)
{
	return mtk_dsu_weighting(wl, cpu);
}

static int mtk_em_wrap_emi_weighting(int wl, int cpu)
{
	return mtk_emi_weighting(wl, cpu);
}

static int mtk_em_wrap_dsu_freq2opp(int freq)
{
	return mtk_dsu_freq2opp_o1(freq);
}

static int mtk_em_wrap_dsu_volt2opp(int volt)
{
	return mtk_dsu_volt2opp_o1(volt);
}

static struct dsu_state *mtk_em_wrap_dsu_opp_ps(int wl, int opp)
{
	return mtk_dsu_opp_ps(wl, opp);
}

static int mtk_em_wrap_dsu_freq(void)
{
	return mtk_dsu_freq();
}

static int mtk_em_wrap_em_data(int *data)
{
	return mtk_em_data(data);
}

static void mtk_em_wrap_sched_test(int *data)
{
	mtk_sched_test(data);
}

static int mtk_em_wrap_dsu_freq_agg(int cpu, int max_freq_in_gear,
	int quant, int wl, int *dsu_target_freq)
{
	return mtk_dsu_freq_agg(cpu, max_freq_in_gear, quant, wl,
		dsu_target_freq);
}

static unsigned long mtk_em_wrap_get_freq_volt(int cpu,
	unsigned long freq, int quant, int wl)
{
	return mtk_get_freq_volt(cpu, freq, quant, wl);
}

static unsigned long mtk_em_wrap_get_cpu_power(unsigned int mtk_em,
	unsigned int get_lkg, int quant, int wl, int *dpt_pwr_eff_val,
	int *val_s, int val_m, int r_o, int this_cpu, int *cpu_temp, int opp,
	unsigned int cpumask_val, unsigned long *data, unsigned long *output)
{
	return mtk_get_cpu_power(mtk_em, get_lkg, quant, wl,
		dpt_pwr_eff_val, val_s, val_m, r_o, this_cpu, cpu_temp, opp,
		cpumask_val, data, output);
}

static unsigned long mtk_em_wrap_get_cpu_pwr_eff(int cpu,
	unsigned long pd_freq, int quant, int wl, int *dpt_opp_val,
	int *dpt_pwr_eff_val, int *val_s, int val_m, int r_o,
	int temperature, unsigned long extern_volt, unsigned long *output)
{
	return mtk_get_cpu_pwr_eff(cpu, pd_freq, quant, wl, dpt_opp_val,
		dpt_pwr_eff_val, val_s, val_m, r_o, temperature,
		extern_volt, output);
}

static int mtk_em_wrap_dsu_freq_changed(void *private)
{
	return mtk_dsu_freq_changed(private);
}

static unsigned long mtk_em_wrap_update_dsu_status(void *private, int quant,
	unsigned int wl, unsigned int gear_idx, unsigned long freq,
	int this_cpu, int dst_cpu, unsigned int *output)
{
	return mtk_update_dsu_status(private, quant, wl, gear_idx, freq,
		this_cpu, dst_cpu, output);
}

static void mtk_em_wrap_eenv_dsu_init(void *private, int quant,
	unsigned int wl, int PERCORE_L3_BW, unsigned int cpumask_val,
	void *base, void *dsu_ctrl_base, unsigned long *pd_base_freq,
	unsigned int dsu_ceiling_freq, int dsu_temp, unsigned int *val,
	unsigned int *output)
{
	mtk_eenv_dsu_init(private, quant, wl, PERCORE_L3_BW, cpumask_val,
		base, dsu_ctrl_base, pd_base_freq, dsu_ceiling_freq,
		dsu_temp, val, output);
}

static unsigned long mtk_em_wrap_get_dsu_pwr(int wl, int dst_cpu,
	unsigned long task_util, unsigned long total_util, void *private,
	unsigned int extern_volt, int dsu_pwr_enable, int PERCORE_L3_BW,
	void *base, int *data)
{
	return mtk_get_dsu_pwr(wl, dst_cpu, task_util, total_util, private,
		extern_volt, dsu_pwr_enable, PERCORE_L3_BW, base, data);
}

static int mtk_em_wrap_em_done(void)
{
	return mtk_em_done();
}

static unsigned long mtk_em_wrap_calc_eff(unsigned int first_cpu, int opp,
	unsigned int temp, unsigned long dyn_power, unsigned int cap)
{
	return calc_eff(first_cpu, opp, temp, dyn_power, cap);
}

static void mtk_em_override_hooks(void)
{
	if (init_collab_driver_hook)
		WRITE_ONCE(init_collab_driver_hook, mtk_em_wrap_init_collab);
	if (init_wl_collab_mask_driver_hook)
		WRITE_ONCE(init_wl_collab_mask_driver_hook,
			mtk_em_wrap_init_wl_collab_mask);
	if (change_dpt_support_driver_hook)
		WRITE_ONCE(change_dpt_support_driver_hook,
			mtk_em_wrap_change_dpt_support);
	if (set_curr_collab_state_driver_hook)
		WRITE_ONCE(set_curr_collab_state_driver_hook,
			mtk_em_wrap_set_curr_collab_state);
	if (set_val_m_driver_hook)
		WRITE_ONCE(set_val_m_driver_hook, mtk_em_wrap_set_val_m);
	if (is_dpt_support_driver_hook)
		WRITE_ONCE(is_dpt_support_driver_hook,
			mtk_em_wrap_is_dpt_support);
	if (set_v_driver_hook)
		WRITE_ONCE(set_v_driver_hook, mtk_em_wrap_set_v);

	if (mtk_opp2cap_hook)
		WRITE_ONCE(mtk_opp2cap_hook, mtk_em_wrap_opp2cap);
	if (mtk_opp2freq_hook)
		WRITE_ONCE(mtk_opp2freq_hook, mtk_em_wrap_opp2freq);
	if (mtk_opp2pwr_eff_hook)
		WRITE_ONCE(mtk_opp2pwr_eff_hook, mtk_em_wrap_opp2pwr_eff);
	if (mtk_opp2dyn_pwr_hook)
		WRITE_ONCE(mtk_opp2dyn_pwr_hook, mtk_em_wrap_opp2dyn_pwr);
	if (mtk_opp2volt_hook)
		WRITE_ONCE(mtk_opp2volt_hook, mtk_em_wrap_opp2volt);
	if (mtk_cpu_opp2dsu_freq_hook)
		WRITE_ONCE(mtk_cpu_opp2dsu_freq_hook,
			mtk_em_wrap_cpu_opp2dsu_freq);
	if (mtk_util2opp_hook)
		WRITE_ONCE(mtk_util2opp_hook, mtk_em_wrap_util2opp);
	if (mtk_freq2opp_hook)
		WRITE_ONCE(mtk_freq2opp_hook, mtk_em_wrap_freq2opp);
	if (mtk_cpu_volt2opp_hook)
		WRITE_ONCE(mtk_cpu_volt2opp_hook, mtk_em_wrap_cpu_volt2opp);
	if (mtk_leakage_hook)
		WRITE_ONCE(mtk_leakage_hook, mtk_em_wrap_leakage);
	if (mtk_dsu_weighting_hook)
		WRITE_ONCE(mtk_dsu_weighting_hook, mtk_em_wrap_dsu_weighting);
	if (mtk_emi_weighting_hook)
		WRITE_ONCE(mtk_emi_weighting_hook, mtk_em_wrap_emi_weighting);
	if (mtk_dsu_freq2opp_hook)
		WRITE_ONCE(mtk_dsu_freq2opp_hook, mtk_em_wrap_dsu_freq2opp);
	if (mtk_dsu_volt2opp_hook)
		WRITE_ONCE(mtk_dsu_volt2opp_hook, mtk_em_wrap_dsu_volt2opp);
	if (mtk_dsu_opp_ps_hook)
		WRITE_ONCE(mtk_dsu_opp_ps_hook, mtk_em_wrap_dsu_opp_ps);
	if (mtk_dsu_freq_hook)
		WRITE_ONCE(mtk_dsu_freq_hook, mtk_em_wrap_dsu_freq);
	if (mtk_data_hook)
		WRITE_ONCE(mtk_data_hook, mtk_em_wrap_em_data);
	if (mtk_sched_test_hook)
		WRITE_ONCE(mtk_sched_test_hook, mtk_em_wrap_sched_test);
	if (mtk_dsu_freq_agg_hook)
		WRITE_ONCE(mtk_dsu_freq_agg_hook, mtk_em_wrap_dsu_freq_agg);
	if (get_freq_volt_hook)
		WRITE_ONCE(get_freq_volt_hook, mtk_em_wrap_get_freq_volt);
	if (get_cpu_power_hook)
		WRITE_ONCE(get_cpu_power_hook, mtk_em_wrap_get_cpu_power);
	if (get_cpu_pwr_eff_hook)
		WRITE_ONCE(get_cpu_pwr_eff_hook, mtk_em_wrap_get_cpu_pwr_eff);
	if (dsu_freq_changed_hook)
		WRITE_ONCE(dsu_freq_changed_hook, mtk_em_wrap_dsu_freq_changed);
	if (update_dsu_status_hook)
		WRITE_ONCE(update_dsu_status_hook, mtk_em_wrap_update_dsu_status);
	if (eenv_dsu_init_hook)
		WRITE_ONCE(eenv_dsu_init_hook, mtk_em_wrap_eenv_dsu_init);
	if (mtk_get_dsu_pwr_hook)
		WRITE_ONCE(mtk_get_dsu_pwr_hook, mtk_em_wrap_get_dsu_pwr);
	if (mtk_eas_hook)
		WRITE_ONCE(mtk_eas_hook, mtk_em_wrap_em_done);
	if (calc_eff_hook)
		WRITE_ONCE(calc_eff_hook, mtk_em_wrap_calc_eff);
}

static void __exit mtk_em_exit(void) {}

static int __init mtk_em_init(void)
{
	int dpt_init_done = 0;
	long *data_malloc;
	struct em_base_info *mtk_em_base_info = NULL;
	mtk_em_base_info = mtk_get_em_base_info();

	if (!mtk_em_base_info)
		pr_info("%s mtk_get_em_base_info not init!\n", __func__);
	else {
		pr_info("%s usram_base: %p, csram_base: %p, wl_base: %p, eemsn_log: %p\n", __func__,
				mtk_em_base_info->usram_base, mtk_em_base_info->csram_base,
				mtk_em_base_info->wl_base, mtk_em_base_info->eemsn_log);
		pr_info("%s curve_adj_support: %d, wl_support: %d\n", __func__,
				mtk_em_base_info->curve_adj_support, mtk_em_base_info->wl_support);
		mtk_static_power_int_init(mtk_em_base_info);
	}

	if (mtk_em_base_info) {
		pr_info("%s %d: init_em_api_1st_stage", __func__, __LINE__);
		init_em_api_1st_stage(get_mtk_em_api_data());
		pr_info("%s %d: data_malloc_request", __func__, __LINE__);
		data_malloc = data_malloc_request();
		pr_info("%s %d: mtk_em_malloc", __func__, __LINE__);
		mtk_em_malloc(data_malloc);
		pr_info("%s %d: data_malloc_assign", __func__, __LINE__);
		data_malloc_assign();
		pr_info("%s %d: init_em_api_2nd_stage", __func__, __LINE__);
		init_em_api_2nd_stage();
		pr_info("%s %d: init_mtk_em_hook", __func__, __LINE__);
		init_dpt(get_dpt_sram_base(), &dpt_init_done);
		pr_info("%s %d: dpt done", __func__, __LINE__);
		init_mtk_em_hook(dpt_init_done);
		mtk_em_override_hooks();
		pr_info("%s %d: em hook done", __func__, __LINE__);
	}

	return 0;
}

module_init(mtk_em_init);
module_exit(mtk_em_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("MediaTek mtk_em");
MODULE_AUTHOR("MediaTek Inc.");