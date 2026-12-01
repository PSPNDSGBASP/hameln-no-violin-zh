/*
 * rom_patch.h — turn a clean Japanese dump into a localized one.
 *
 * The Chinese and Traditional Chinese translations ship as standard IPS
 * patches. This module applies one at run time so the player only has to
 * drop the original cartridge image into roms\; the executable writes the
 * patched image next to it and boots that.
 *
 * The patches use absolute addresses (the record offsets are the target
 * file offsets, not deltas from the previous record) and they write past
 * the end of the 1.5 MB original image, so the image is grown to the size
 * the patch needs before the first record is applied.
 */
#ifndef HAMELN_ROM_PATCH_H
#define HAMELN_ROM_PATCH_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Language indexes used by the picker and by this module. */
#define HAMELN_LANG_JP 0
#define HAMELN_LANG_CN 1
#define HAMELN_LANG_TW 2

/*
 * Make the localized image for `lang` available and write its path into
 * `out_path`. `exe_dir` is the directory holding the executable.
 *
 * Returns 0 on success. On failure it returns non-zero and writes a short
 * message into `err` (never more than `err_max` bytes).
 */
int hameln_prepare_rom(const char *exe_dir, int lang,
                       char *out_path, size_t out_max,
                       char *err, size_t err_max);

/* Apply an IPS image to a ROM image. Both are plain byte buffers; the
 * offsets in an IPS record are absolute offsets into the target file.
 * On success *out receives a malloc'd buffer the caller must free. */
int hameln_apply_ips(const unsigned char *base, size_t base_len,
                      const unsigned char *ips, size_t ips_len,
                      unsigned char **out, size_t *out_len,
                      char *err, size_t err_max);

#ifdef __cplusplus
}
#endif

#endif /* HAMELN_ROM_PATCH_H */
