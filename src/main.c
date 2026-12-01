/*
 * hameln-recomp — desktop host shim.
 *
 * Identity and hooks, nothing else. The host itself is the framework's
 * (snesrecomp/runner/src/desktop/host_main.h): the pre-boot launcher, ROM
 * resolution and digest checks, config.ini and keybinds.ini, the window and
 * the SDL / OpenGL presenters, audio, gamepads, the in-game save-state
 * browser and rewind filmstrip, the OSD, the pacing clock, crash handlers and
 * the post-mortem report, mod packages, Generate & rebuild, and the netplay
 * barrier when the project is built with it.
 *
 * Nothing here ever ships a ROM. The player supplies one; the host makes
 * that easy (launcher, then positional argument, then a copy beside the
 * executable, then the rom.cfg cache, then a file picker) and checks what it
 * is handed against the digests in rom_identity.txt.
 */

#include "host_main.h"
#include "game_rtl.h"
#include "lang_chooser.h"
#include "snesrecomp_rom_identity.h"  /* generated from rom_identity.txt */

#include <stdlib.h>
#include <string.h>

#ifndef __ANDROID__
#define SDL_MAIN_HANDLED 1
#endif
#include "desktop/sdl_compat.h"
#ifdef __ANDROID__
/* SDLActivity loads libmain.so and dlsyms its SDL_main. */
#define main SDL_main
#endif

#ifndef SNES_GAME_VERSION
#define SNES_GAME_VERSION "dev"
#endif

/* The three dumps this port accepts: the clean Japanese original and the
 * two Chinese translations (Simplified and Traditional). The translations
 * are produced at run time by the picker, which applies the bundled IPS
 * patches to the original; the digests below are those resulting images, so
 * the framework can name and verify whichever one is handed to it. */
static const SnesRomRevision kRomRevisions[] = {
  { "Hameln no Violin - Japanese (original)", "078b9c48524ec20a0ce4bde69c581e446dcacb28033574e344801b4fd2872ad7", NULL, NULL, NULL },
  { "Hameln no Violin - Simplified Chinese", "1555286d34c6a732e4a2efb7e1fa96cb21d634ad7cfc4a5bc6323396e49fa075", NULL, NULL, NULL },
  { "Hameln no Violin - Traditional Chinese", "26989cc4d23fceaaa6f7984ab08dfc4fb6729ab76d1670b30fa5e8248dcac4bb", NULL, NULL, NULL },
};

static const SnesDesktopHostGame kGameHost = {
    .display_name        = "Hameln no Violin (魔法提琴手)",
    .window_title        = "Hameln no Violin (魔法提琴手)",
    .region              = SNESRECOMP_ROM_REGION,
    .rom_file            = SNESRECOMP_ROM_FILE,
    .expected_sha256_hex = SNESRECOMP_ROM_EXPECTED_SHA256,
    .expected_crc32_hex  = SNESRECOMP_ROM_EXPECTED_CRC32,
    .game_id             = SNESRECOMP_ROM_GAME_ID,
    .build_version       = SNES_GAME_VERSION,
    .game_info           = &kGameInfo,
    .num_players         = 1,
    /* Ctrl+L opens the in-game launcher (the framework binds it only when
     * this is set). */
    .in_game_launcher    = 1,
    /* Every dump this build accepts (see kRomRevisions). */
    .rom_revisions      = kRomRevisions,
    .num_rom_revisions  = (int)(sizeof(kRomRevisions) / sizeof(kRomRevisions[0])),
    /* Battery-backed SRAM shows the launcher's SAVES panel. Leave NULL for a
     * title without one. The path is exe-relative. */
    .sram_path           = "saves/save.srm",
};

#ifndef __ANDROID__
#undef main   /* desktop: keep plain main() even if SDL_main.h remapped it */
#endif
int main(int argc, char **argv)
{
    /* Three dumps ship with this port; the player picks one before the game
     * starts. A ROM named on the command line wins. */
    char *rom = hameln_choose_language_rom(argc, argv);
    if (!rom) return snesrecomp_desktop_main(&kGameHost, argc, argv);

    /* Hand the chosen ROM to the framework as the positional argument. Our
     * own --lang argument is ours, not the framework's: drop it (and the
     * language code that follows it) so the framework's parser never sees
     * an option it does not know. */
    int n = argc + 1;
    char **nargv = (char **)malloc(sizeof(char *) * (size_t)(n + 1));
    if (!nargv) { free(rom); return snesrecomp_desktop_main(&kGameHost, argc, argv); }
    nargv[0] = argv[0];
    nargv[1] = rom;
    int w = 2;
    for (int i = 1; i < argc; ++i) {
        if (argv[i] && !strcmp(argv[i], "--lang")) {
            /* also swallow a following language code word */
            if (i + 1 < argc && argv[i + 1] && argv[i + 1][0] != '-') {
                const char *c = argv[i + 1];
                if (!strcmp(c, "jp") || !strcmp(c, "ja") || !strcmp(c, "jpn") ||
                    !strcmp(c, "cn") || !strcmp(c, "sc") || !strcmp(c, "zh-cn") ||
                    !strcmp(c, "tw") || !strcmp(c, "tc") || !strcmp(c, "zh-tw"))
                    i++;
            }
            continue;
        }
        if (argv[i] && !strncmp(argv[i], "--lang=", 7)) continue;
        nargv[w++] = argv[i];
    }
    nargv[w] = NULL;
    int rc = snesrecomp_desktop_main(&kGameHost, w, nargv);
    free(nargv);
    free(rom);
    return rc;
}
