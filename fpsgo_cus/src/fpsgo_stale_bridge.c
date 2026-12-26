/*
 * xgf_v3_ko_quark.o_shipped calls fpsgo_com_set_mfrc_active through
 * fpsgo_com_set_mfrc_active_fp with a stale, non-normalized kCFI guard.
 * mtk_fpsgo installs a freshly built normalized target in that pointer, so
 * invoking it from the shipped object trips the guard.
 *
 * This translation unit is built without
 * -fsanitize-cfi-icall-experimental-normalize-integers (see Kbuild) so the
 * bridge carries the stale type hash expected by the shipped object. The
 * bridge is __nocfi so its call to the captured fresh target does not emit a
 * stale guard for the normalized target.
 */

#include <linux/compiler.h>
#include <linux/module.h>

extern int (*fpsgo_com_set_mfrc_active_fp)(int tgid, int enable);

typedef int (*fpsgo_com_set_mfrc_active_fn_t)(int tgid, int enable);

static fpsgo_com_set_mfrc_active_fn_t fpsgo_com_set_mfrc_active_orig;

static int __nocfi fpsgo_stale_mfrc_bridge(int tgid, int enable)
{
	fpsgo_com_set_mfrc_active_fn_t orig =
		READ_ONCE(fpsgo_com_set_mfrc_active_orig);

	if (!orig)
		return 0;
	return orig(tgid, enable);
}

void fpsgo_stale_mfrc_install(void)
{
	fpsgo_com_set_mfrc_active_fn_t orig;

	orig = READ_ONCE(fpsgo_com_set_mfrc_active_fp);
	if (!orig || orig == fpsgo_stale_mfrc_bridge)
		return;
	WRITE_ONCE(fpsgo_com_set_mfrc_active_orig, orig);
	WRITE_ONCE(fpsgo_com_set_mfrc_active_fp, fpsgo_stale_mfrc_bridge);
}
