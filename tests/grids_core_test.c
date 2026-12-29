/* SPDX-License-Identifier: GPL-3.0-or-later
 * Deterministic smoke/regression checks for the imported Mutable Instruments GRIDS core. */
#include <stdint.h>
#include <stdio.h>
#include "grids.h"

static int check(const char *name, int ok)
{
    printf("grids: %-66s %s\n", name, ok ? "ok" : "FAIL");
    return ok ? 0 : 1;
}

static void settings_all_on(grids_settings_t *s)
{
    uint32_t i;
    for (i = 0; i < sizeof(*s); ++i) ((uint8_t *)s)[i] = 0u;
    s->density[0] = s->density[1] = s->density[2] = 255u;
    s->mode = GRIDS_MODE_DRUMS;
}

int main(void)
{
    grids_state_t g;
    grids_settings_t s;
    uint8_t out;
    int bad = 0;

    grids_init(&g);
    settings_all_on(&s);
    s.options.drums.x = 0u;
    s.options.drums.y = 0u;
    s.options.drums.randomness = 0u;
    grids_set_settings(&g, &s);
    out = grids_tick(&g, 1u);
    bad += check("DRUMS node-map corner matches the reference step-zero mask", out == 0x25u);
    bad += check("LFSR seed and three perturbation draws preserve reference state",
                 g.random_state == 0x1682u && g.part_perturbation[0] == 0u &&
                 g.part_perturbation[1] == 0u && g.part_perturbation[2] == 0u);
    (void)grids_tick(&g, 1u);
    bad += check("second 24-PPQN pulse does not repeat the step", g.state == 0u && grids_step(&g) == 0u);
    (void)grids_tick(&g, 1u);
    bad += check("third pulse advances one Grids step", grids_step(&g) == 1u);

    grids_init(&g);
    settings_all_on(&s);
    s.mode = GRIDS_MODE_EUCLIDEAN;
    s.options.euclidean_length[0] = s.options.euclidean_length[1] = s.options.euclidean_length[2] = 56u;
    s.density[0] = s.density[1] = s.density[2] = 32u;
    grids_set_settings(&g, &s);
    out = grids_tick(&g, 1u);
    bad += check("Euclidean length 8 / density 4 produces the reference trigger/reset mask",
                 out == 0x3fu);

    grids_init(&g);
    settings_all_on(&s);
    s.mode = GRIDS_MODE_EUCLIDEAN;
    s.options.euclidean_length[0] = s.options.euclidean_length[1] = s.options.euclidean_length[2] = 255u;
    s.density[0] = s.density[1] = s.density[2] = 255u;
    grids_set_settings(&g, &s);
    (void)grids_tick(&g, 1u);
    bad += check("maximum Euclidean parameters safely address LUT entry 1023", grids_step(&g) == 0u);

    printf("grids core: %s\n", bad ? "FAILED" : "all checks passed");
    return bad ? 1 : 0;
}
