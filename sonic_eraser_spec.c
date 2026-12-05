/*
 * sonic_eraser_spec.c
 *
 * GameSpec para SegaNet Game (Sonic Eraser).
 *
 * ROM: 256 KB
 * SSP: $00FFFF70
 * Reset: $000214
 *
 * IRQ6: $00FFFBF0 (RAM)
 * IRQ4: $00FFFBF6 (RAM)
 *
 * Los vectores de interrupcion apuntan a RAM.
 * recomp_call_addr permite resolver los trampolines
 * instalados durante la inicializacion del juego.
 */

#include "game_spec.h"
#include "genesis_runtime.h"

#include <stddef.h>
#include <stdint.h>

/* --------------------------------------------------
   ENTRY POINT
   -------------------------------------------------- */

static void sonic_eraser_call_entry_point(void)
{
    recomp_call_addr(0x000214u);
}

/* --------------------------------------------------
   VBLANK - IRQ6
   -------------------------------------------------- */

static void sonic_eraser_call_vblank(void)
{
    recomp_call_addr(0x00FFFBF0u);
}

/* --------------------------------------------------
   HBLANK - IRQ4
   -------------------------------------------------- */

static void sonic_eraser_call_hblank(void)
{
    recomp_call_addr(0x00FFFBF6u);
}

/* --------------------------------------------------
   GAME SPEC
   -------------------------------------------------- */

const GameSpec g_game_spec = {

    .display_name = "Sonic Eraser",
    .short_name = "SegaNet",

    /* Identidad de la ROM */
    .expected_rom_crc32 = 0x62D8A0E7u,
    .expected_rom_size  = 0x00040000u,

    /*
     * La recompilacion parte de descubrimiento heuristico.
     * Activar el fallback Tier-3 para cubrir funciones
     * que no hayan quedado recompiladas estaticamente.
     */
    .tier3_floor_default = 1,

    /* Entry points */
    .call_entry_point = sonic_eraser_call_entry_point,
    .call_vblank      = sonic_eraser_call_vblank,
    .call_hblank      = sonic_eraser_call_hblank,

    /* Main loop todavia no identificado */
    .resume_main_loop_pc = 0u,
    .save_resume_pc      = NULL,
    .dispatch_main_loop_pc = 0u,
    .call_periodic       = NULL,

    /* Lifecycle */
    .on_post_reset = NULL,
    .on_frame_pre  = NULL,
    .on_frame_post = NULL,
    .on_hblank     = NULL,

    /* Custom dispatch */
    .handle_arg       = NULL,
    .arg_usage        = NULL,
    .dispatch_override = NULL,

    /* Frame recording */
    .fill_frame_record    = NULL,
    .frame_record_version = 0u,

    /* Debug commands */
    .commands      = NULL,
    .command_count = 0

};