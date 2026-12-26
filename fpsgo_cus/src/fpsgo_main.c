/* Copyright Statement:
 *
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws. The information contained herein
 * is confidential and proprietary to MediaTek Inc. and/or its licensors.
 * Without the prior written permission of MediaTek inc. and/or its licensors,
 * any reproduction, modification, use or disclosure of MediaTek Software,
 * and information contained herein, in whole or in part, shall be strictly prohibited.
 */
/* MediaTek Inc. (C) 2017. All rights reserved.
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
#include "fpsgo_ko.h"

/*
 * xgf_v3_ko_quark.o_shipped was built without
 * -fsanitize-cfi-icall-experimental-normalize-integers. Its init routines
 * publish stale indirect-call targets into the exported fpsgo_v3 callback
 * pointers. Install freshly built wrappers in every callback pointer that
 * the shipped code overwrites, so callers built with
 * CONFIG_CFI_ICALL_NORMALIZE_INTEGERS see normalized kCFI hashes.
 *
 * All shipped targets except fpsgo_rl_create_render_in_list are global
 * symbols and can be called directly. The local target is captured from
 * the callback pointer after init and forwarded through a __nocfi wrapper.
 */
#if IS_ENABLED(CONFIG_MTK_FPSGO_V3)

extern void fpsgo_stale_mfrc_install(void);

extern int (*fstb_get_target_fps_fp)(int pid, unsigned long long bufID,
	int tgid, int dfps_ceiling, int max_dep_path_num,
	int max_dep_task_num, int *target_fps_margin, int *ctrl_fps_tid,
	int *ctrl_fps_flag, unsigned long long cur_queue_end_ts,
	int eara_is_active, int detect_mode);
extern void (*fstb_check_render_info_status_fp)(int clear, int *r_pid_arr,
	unsigned long long *r_bufid_arr, int r_num);
extern int (*test_fstb_hrtimer_info_update_fp)(int *tmp_tid,
	unsigned long long *tmp_ts, int tmp_num, int *i_tid,
	unsigned long long *i_latest_ts, unsigned long long *i_diff,
	int *i_idx, int *i_idle, int i_num, int *o_tid,
	unsigned long long *o_latest_ts, unsigned long long *o_diff,
	int *o_idx, int *o_idle, int o_num, int o_ret);
extern int (*xgf_est_runtime_fp)(int pid, unsigned long long bufID,
	int tgid, int spid, int max_dep_path_num, int max_dep_task_num,
	int ema2_enable, int latest_dep_frames, int ema1_dividend,
	int do_ex_sub, int *raw_dep_list, int *raw_dep_list_num,
	int max_raw_dep_list_num, int *dep_list, int *dep_list_num,
	int max_dep_list_num, int *magt_dep_list, int magt_dep_list_size,
	unsigned long long *raw_t_cpu, unsigned long long *ema_t_cpu,
	unsigned long long *deq_t_cpu, unsigned long long *enq_t_cpu,
	unsigned long long t_dequeue_start, unsigned long long t_dequeue_end,
	unsigned long long t_enqueue_start, unsigned long long t_enqueue_end,
	unsigned long long prev_queue_end_ts,
	unsigned long long cur_queue_end_ts);
extern void (*xgf_delete_render_info_fp)(int pid,
	unsigned long long bufID);
extern int (*fbt_cal_target_time_fp)(int pid, unsigned long long bufID,
	int target_fpks, unsigned int target_fps_ori,
	unsigned long long t_queue_end, unsigned long long t_Q2Q,
	int quota_v2_clamp_max, int quota_v2_diff_clamp_min,
	int quota_v2_diff_clamp_max, int learning_rate_p,
	int learning_rate_n, unsigned long long next_vsync, int rl_l2q_enable,
	unsigned long long l2q_ns, unsigned int is_logic_head_alive,
	unsigned long long expected_l2q_ns, unsigned long long *target_t_ns);
extern void (*fpsgo_rl_delete_render_info_fp)(int pid,
	unsigned long long bufID);
extern void (*fpsgo_set_last_target_t_fp)(int pid, unsigned long long bufId,
	unsigned long long last_target_t);
extern void (*fpsgo_set_last_quota_fp)(int pid, unsigned long long bufId,
	int last_origin_quota);
extern void (*fpsgo_set_last_quota_fps_ori_fp)(int pid,
	unsigned long long bufId, unsigned int target_fps_ori);
extern int (*fpsgo_rl_create_render_in_list_fp)(int pid,
	unsigned long long bufID);
extern int (*fstb_get_logic_head_trace_event_fp)(int pid,
	unsigned long long bufID, int tgid,
	unsigned long long cur_queue_end_ts,
	unsigned long long prev_queue_end_ts,
	unsigned long long pprev_queue_end_ts,
	unsigned long long dequeue_start_ts,
	unsigned long long *logical_head, int *has_logic_head);
extern int (*fbt_power_rl_fp)(int pid, unsigned long long bufID,
	unsigned long long ts, unsigned int target_fps_ori,
	int power_current, unsigned long long inst_frame, int min_cap,
	int fps_margin, int cap_limit_range, int *uclamp, int *ruclamp,
	int *uclamp_m, int *ruclamp_m);
extern void (*fpsgo_power_rl_delete_fp)(int pid,
	unsigned long long bufID);

/* Shipped globals in the same module, called directly by the wrappers. */
extern int fstb_get_target_fps(int pid, unsigned long long bufID, int tgid,
	int dfps_ceiling, int max_dep_path_num, int max_dep_task_num,
	int *target_fps_margin, int *ctrl_fps_tid, int *ctrl_fps_flag,
	unsigned long long cur_queue_end_ts, int eara_is_active,
	int detect_mode);
extern void fstb_check_render_info_status(int clear, int *r_pid_arr,
	unsigned long long *r_bufid_arr, int r_num);
extern int __do_test_fstb_hrtimer_info_update(int *tmp_tid,
	unsigned long long *tmp_ts, int tmp_num, int *i_tid,
	unsigned long long *i_latest_ts, unsigned long long *i_diff,
	int *i_idx, int *i_idle, int i_num, int *o_tid,
	unsigned long long *o_latest_ts, unsigned long long *o_diff,
	int *o_idx, int *o_idle, int o_num, int o_ret);
extern int xgf_est_runtime(int pid, unsigned long long bufID, int tgid,
	int spid, int max_dep_path_num, int max_dep_task_num,
	int ema2_enable, int latest_dep_frames, int ema1_dividend,
	int do_ex_sub, int *raw_dep_list, int *raw_dep_list_num,
	int max_raw_dep_list_num, int *dep_list, int *dep_list_num,
	int max_dep_list_num, int *magt_dep_list, int magt_dep_list_size,
	unsigned long long *raw_t_cpu, unsigned long long *ema_t_cpu,
	unsigned long long *deq_t_cpu, unsigned long long *enq_t_cpu,
	unsigned long long t_dequeue_start, unsigned long long t_dequeue_end,
	unsigned long long t_enqueue_start, unsigned long long t_enqueue_end,
	unsigned long long prev_queue_end_ts,
	unsigned long long cur_queue_end_ts);
extern void xgf_delete_render_info(int pid, unsigned long long bufID);
extern int fbt_cal_target_time(int pid, unsigned long long bufID,
	int target_fpks, unsigned int target_fps_ori,
	unsigned long long t_queue_end, unsigned long long t_Q2Q,
	int quota_v2_clamp_max, int quota_v2_diff_clamp_min,
	int quota_v2_diff_clamp_max, int learning_rate_p,
	int learning_rate_n, unsigned long long next_vsync, int rl_l2q_enable,
	unsigned long long l2q_ns, unsigned int is_logic_head_alive,
	unsigned long long expected_l2q_ns, unsigned long long *target_t_ns);
extern void fpsgo_rl_delete_render_info(int pid,
	unsigned long long bufID);
extern void fpsgo_set_last_target_t_ns(int pid, unsigned long long bufId,
	unsigned long long last_target_t);
extern void fpsgo_set_last_quota(int pid, unsigned long long bufId,
	int last_origin_quota);
extern void fpsgo_set_last_quota_fps_ori(int pid,
	unsigned long long bufId, unsigned int target_fps_ori);
extern int fstb_get_logic_head_trace_event(int pid,
	unsigned long long bufID, int tgid,
	unsigned long long cur_queue_end_ts,
	unsigned long long prev_queue_end_ts,
	unsigned long long pprev_queue_end_ts,
	unsigned long long dequeue_start_ts,
	unsigned long long *logical_head, int *has_logic_head);
extern int fbt_power_rl(int pid, unsigned long long bufID,
	unsigned long long ts, unsigned int target_fps_ori,
	int power_current, unsigned long long inst_frame, int min_cap,
	int fps_margin, int cap_limit_range, int *uclamp, int *ruclamp,
	int *uclamp_m, int *ruclamp_m);
extern void fpsgo_power_rl_delete(int pid, unsigned long long bufID);

typedef int (*fpsgo_rl_create_render_fn_t)(int pid,
	unsigned long long bufID);
static fpsgo_rl_create_render_fn_t fpsgo_rl_create_render_in_list_orig;

static int fpsgo_wrap_fstb_get_target_fps(int pid,
	unsigned long long bufID, int tgid, int dfps_ceiling,
	int max_dep_path_num, int max_dep_task_num, int *target_fps_margin,
	int *ctrl_fps_tid, int *ctrl_fps_flag,
	unsigned long long cur_queue_end_ts, int eara_is_active,
	int detect_mode)
{
	return fstb_get_target_fps(pid, bufID, tgid, dfps_ceiling,
		max_dep_path_num, max_dep_task_num, target_fps_margin,
		ctrl_fps_tid, ctrl_fps_flag, cur_queue_end_ts,
		eara_is_active, detect_mode);
}

static void fpsgo_wrap_fstb_check_render_info_status(int clear,
	int *r_pid_arr, unsigned long long *r_bufid_arr, int r_num)
{
	fstb_check_render_info_status(clear, r_pid_arr, r_bufid_arr, r_num);
}

static int fpsgo_wrap_test_fstb_hrtimer_info_update(int *tmp_tid,
	unsigned long long *tmp_ts, int tmp_num, int *i_tid,
	unsigned long long *i_latest_ts, unsigned long long *i_diff,
	int *i_idx, int *i_idle, int i_num, int *o_tid,
	unsigned long long *o_latest_ts, unsigned long long *o_diff,
	int *o_idx, int *o_idle, int o_num, int o_ret)
{
	return __do_test_fstb_hrtimer_info_update(tmp_tid, tmp_ts, tmp_num,
		i_tid, i_latest_ts, i_diff, i_idx, i_idle, i_num, o_tid,
		o_latest_ts, o_diff, o_idx, o_idle, o_num, o_ret);
}

static int fpsgo_wrap_xgf_est_runtime(int pid, unsigned long long bufID,
	int tgid, int spid, int max_dep_path_num, int max_dep_task_num,
	int ema2_enable, int latest_dep_frames, int ema1_dividend,
	int do_ex_sub, int *raw_dep_list, int *raw_dep_list_num,
	int max_raw_dep_list_num, int *dep_list, int *dep_list_num,
	int max_dep_list_num, int *magt_dep_list, int magt_dep_list_size,
	unsigned long long *raw_t_cpu, unsigned long long *ema_t_cpu,
	unsigned long long *deq_t_cpu, unsigned long long *enq_t_cpu,
	unsigned long long t_dequeue_start, unsigned long long t_dequeue_end,
	unsigned long long t_enqueue_start, unsigned long long t_enqueue_end,
	unsigned long long prev_queue_end_ts,
	unsigned long long cur_queue_end_ts)
{
	return xgf_est_runtime(pid, bufID, tgid, spid, max_dep_path_num,
		max_dep_task_num, ema2_enable, latest_dep_frames, ema1_dividend,
		do_ex_sub, raw_dep_list, raw_dep_list_num,
		max_raw_dep_list_num, dep_list, dep_list_num, max_dep_list_num,
		magt_dep_list, magt_dep_list_size, raw_t_cpu, ema_t_cpu,
		deq_t_cpu, enq_t_cpu, t_dequeue_start, t_dequeue_end,
		t_enqueue_start, t_enqueue_end, prev_queue_end_ts,
		cur_queue_end_ts);
}

static void fpsgo_wrap_xgf_delete_render_info(int pid,
	unsigned long long bufID)
{
	xgf_delete_render_info(pid, bufID);
}

static int fpsgo_wrap_fbt_cal_target_time(int pid,
	unsigned long long bufID, int target_fpks, unsigned int target_fps_ori,
	unsigned long long t_queue_end, unsigned long long t_Q2Q,
	int quota_v2_clamp_max, int quota_v2_diff_clamp_min,
	int quota_v2_diff_clamp_max, int learning_rate_p,
	int learning_rate_n, unsigned long long next_vsync, int rl_l2q_enable,
	unsigned long long l2q_ns, unsigned int is_logic_head_alive,
	unsigned long long expected_l2q_ns, unsigned long long *target_t_ns)
{
	return fbt_cal_target_time(pid, bufID, target_fpks, target_fps_ori,
		t_queue_end, t_Q2Q, quota_v2_clamp_max,
		quota_v2_diff_clamp_min, quota_v2_diff_clamp_max,
		learning_rate_p, learning_rate_n, next_vsync, rl_l2q_enable,
		l2q_ns, is_logic_head_alive, expected_l2q_ns, target_t_ns);
}

static void fpsgo_wrap_rl_delete_render_info(int pid,
	unsigned long long bufID)
{
	fpsgo_rl_delete_render_info(pid, bufID);
}

static void fpsgo_wrap_set_last_target_t(int pid, unsigned long long bufId,
	unsigned long long last_target_t)
{
	fpsgo_set_last_target_t_ns(pid, bufId, last_target_t);
}

static void fpsgo_wrap_set_last_quota(int pid, unsigned long long bufId,
	int last_origin_quota)
{
	fpsgo_set_last_quota(pid, bufId, last_origin_quota);
}

static void fpsgo_wrap_set_last_quota_fps_ori(int pid,
	unsigned long long bufId, unsigned int target_fps_ori)
{
	fpsgo_set_last_quota_fps_ori(pid, bufId, target_fps_ori);
}

static int __nocfi fpsgo_wrap_rl_create_render_in_list(int pid,
	unsigned long long bufID)
{
	if (!READ_ONCE(fpsgo_rl_create_render_in_list_orig))
		return 0;
	return fpsgo_rl_create_render_in_list_orig(pid, bufID);
}

static int fpsgo_wrap_get_logic_head_trace_event(int pid,
	unsigned long long bufID, int tgid,
	unsigned long long cur_queue_end_ts,
	unsigned long long prev_queue_end_ts,
	unsigned long long pprev_queue_end_ts,
	unsigned long long dequeue_start_ts,
	unsigned long long *logical_head, int *has_logic_head)
{
	return fstb_get_logic_head_trace_event(pid, bufID, tgid,
		cur_queue_end_ts, prev_queue_end_ts, pprev_queue_end_ts,
		dequeue_start_ts, logical_head, has_logic_head);
}

static int fpsgo_wrap_power_rl(int pid, unsigned long long bufID,
	unsigned long long ts, unsigned int target_fps_ori,
	int power_current, unsigned long long inst_frame, int min_cap,
	int fps_margin, int cap_limit_range, int *uclamp, int *ruclamp,
	int *uclamp_m, int *ruclamp_m)
{
	return fbt_power_rl(pid, bufID, ts, target_fps_ori, power_current,
		inst_frame, min_cap, fps_margin, cap_limit_range, uclamp,
		ruclamp, uclamp_m, ruclamp_m);
}

static void fpsgo_wrap_power_rl_delete(int pid, unsigned long long bufID)
{
	fpsgo_power_rl_delete(pid, bufID);
}

static void fpsgo_override_hooks(void)
{
	if (fstb_get_target_fps_fp)
		WRITE_ONCE(fstb_get_target_fps_fp,
			fpsgo_wrap_fstb_get_target_fps);
	if (fstb_check_render_info_status_fp)
		WRITE_ONCE(fstb_check_render_info_status_fp,
			fpsgo_wrap_fstb_check_render_info_status);
	if (test_fstb_hrtimer_info_update_fp)
		WRITE_ONCE(test_fstb_hrtimer_info_update_fp,
			fpsgo_wrap_test_fstb_hrtimer_info_update);
	if (xgf_est_runtime_fp)
		WRITE_ONCE(xgf_est_runtime_fp, fpsgo_wrap_xgf_est_runtime);
	if (xgf_delete_render_info_fp)
		WRITE_ONCE(xgf_delete_render_info_fp,
			fpsgo_wrap_xgf_delete_render_info);
	if (fbt_cal_target_time_fp)
		WRITE_ONCE(fbt_cal_target_time_fp,
			fpsgo_wrap_fbt_cal_target_time);
	if (fpsgo_rl_delete_render_info_fp)
		WRITE_ONCE(fpsgo_rl_delete_render_info_fp,
			fpsgo_wrap_rl_delete_render_info);
	if (fpsgo_set_last_target_t_fp)
		WRITE_ONCE(fpsgo_set_last_target_t_fp,
			fpsgo_wrap_set_last_target_t);
	if (fpsgo_set_last_quota_fp)
		WRITE_ONCE(fpsgo_set_last_quota_fp,
			fpsgo_wrap_set_last_quota);
	if (fpsgo_set_last_quota_fps_ori_fp)
		WRITE_ONCE(fpsgo_set_last_quota_fps_ori_fp,
			fpsgo_wrap_set_last_quota_fps_ori);
	if (fpsgo_rl_create_render_in_list_fp &&
	    !fpsgo_rl_create_render_in_list_orig) {
		fpsgo_rl_create_render_in_list_orig =
			READ_ONCE(fpsgo_rl_create_render_in_list_fp);
		WRITE_ONCE(fpsgo_rl_create_render_in_list_fp,
			fpsgo_wrap_rl_create_render_in_list);
	}
	if (fstb_get_logic_head_trace_event_fp)
		WRITE_ONCE(fstb_get_logic_head_trace_event_fp,
			fpsgo_wrap_get_logic_head_trace_event);
	if (fbt_power_rl_fp)
		WRITE_ONCE(fbt_power_rl_fp, fpsgo_wrap_power_rl);
	if (fpsgo_power_rl_delete_fp)
		WRITE_ONCE(fpsgo_power_rl_delete_fp,
			fpsgo_wrap_power_rl_delete);
}

#endif /* IS_ENABLED(CONFIG_MTK_FPSGO_V3) */

static void __exit fpsgo_exit(void) {}

static int __init fpsgo_init(void)
{
#if IS_ENABLED(CONFIG_MTK_FPSGO_V3)
	int ret;

	/*
	 * mtk_fpsgo already installed its fresh target in
	 * fpsgo_com_set_mfrc_active_fp before this module's init runs. Replace
	 * it first so the shipped object cannot hit its stale guard later.
	 */
	fpsgo_stale_mfrc_install();

	ret = xgf_ko_init();
	pr_debug("%s %d: xgf_ko_init %d", __func__, __LINE__, ret);
	if (!ret)
		return -1;
	fpsgo_override_hooks();

	rl_closed_loop_ko_init();
	pr_debug("%s %d: rl_closed_loop_ko_init", __func__, __LINE__);
	fpsgo_override_hooks();

	fpsgo_touch_latency_ko_init();
	fpsgo_override_hooks();

	powerRL_ko_init();
	pr_debug("%s %d: powerRL_ko_init", __func__, __LINE__);
	fpsgo_override_hooks();
#endif

	return 0;
}

module_init(fpsgo_init);
module_exit(fpsgo_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("MediaTek FPSGO");
MODULE_AUTHOR("MediaTek Inc.");
