// Copyright 2011 Emilie Gillet.
// Original algorithm by Emilie Gillet, Mutable Instruments Grids.
// Ported to C for Felucca; GPL-3.0-or-later.
#include "grids.h"

/* The FM-1 pi32v2 toolchain has no C library string.h. Keep this small
 * state reset self-contained rather than pulling a host-only libc header. */
static void grids_clear(void *memory, uint16_t size)
{
    uint8_t *p = (uint8_t *)memory;
    while (size--) *p++ = 0u;
}

const uint8_t *const *grids_get_drum_map_row(uint8_t row);
const uint32_t *grids_get_euclidean_lut(void);

static uint16_t grids_random_update(uint16_t s) {
    /* Original avrlib Galois LFSR: x^16 + x^14 + x^13 + x^11. */
    return (uint16_t)((s >> 1) ^ (uint16_t)(-(int16_t)(s & 1u) & 0xb400u));
}
static uint8_t grids_random_byte(grids_state_t *g) {
    g->random_state = grids_random_update(g->random_state);
    return (uint8_t)(g->random_state >> 8);
}
static uint8_t grids_mul8(uint8_t a, uint8_t b) {
    return (uint8_t)(((uint16_t)a * (uint16_t)b) >> 8);
}
static uint8_t grids_mix(uint8_t a, uint8_t b, uint8_t balance) {
    uint16_t sum = (uint16_t)a * (uint16_t)(255u - balance) + (uint16_t)b * balance;
    return (uint8_t)(sum >> 8);
}
static uint8_t grids_read_drum_map(uint8_t step, uint8_t instrument, uint8_t x, uint8_t y) {
    uint8_t i = x >> 6;
    uint8_t j = y >> 6;
    const uint8_t *const *row0 = grids_get_drum_map_row(i);
    const uint8_t *const *row1 = grids_get_drum_map_row((uint8_t)(i + 1u));
    const uint8_t *a_map = row0[j];
    const uint8_t *b_map = row1[j];
    const uint8_t *c_map = row0[j + 1u];
    const uint8_t *d_map = row1[j + 1u];
    uint8_t offset = (uint8_t)(instrument * 32u + step);
    uint8_t a = a_map[offset], b = b_map[offset], c = c_map[offset], d = d_map[offset];
    return grids_mix(grids_mix(a, b, (uint8_t)(x << 2)),
                     grids_mix(c, d, (uint8_t)(x << 2)), (uint8_t)(y << 2));
}
static void grids_evaluate_drums(grids_state_t *g) {
    uint8_t i, mask = 1u;
    uint8_t accent_bits = 0u;
    if (g->step == 0u) {
        for (i = 0; i < 3u; ++i) {
            uint8_t randomness = (uint8_t)(g->settings.options.drums.randomness >> 2);
            g->part_perturbation[i] = grids_mul8(grids_random_byte(g), randomness);
        }
    }
    for (i = 0; i < 3u; ++i) {
        uint8_t level = grids_read_drum_map(g->step, i, g->settings.options.drums.x, g->settings.options.drums.y);
        uint8_t perturbation = g->part_perturbation[i];
        if (level < (uint8_t)(255u - perturbation)) level = (uint8_t)(level + perturbation);
        else level = 255u; /* Preserve original Anushri clipping behavior. */
        if (level > (uint8_t)~g->settings.density[i]) {
            if (level > 192u) accent_bits |= mask;
            g->state |= mask;
        }
        mask <<= 1;
    }
    /* Felucca consumes the low three trigger bits and separate accent bits. */
    g->state |= (uint8_t)(accent_bits << 3);
}
static void grids_evaluate_euclidean(grids_state_t *g) {
    uint8_t i, mask = 1u, reset_bits = 0u;
    const uint32_t *lut = grids_get_euclidean_lut();
    if (g->step & 1u) return;
    for (i = 0; i < 3u; ++i) {
        uint8_t length = (uint8_t)((g->settings.options.euclidean_length[i] >> 3) + 1u);
        uint8_t density = (uint8_t)(g->settings.density[i] >> 3);
        uint16_t address = (uint16_t)(length - 1u) * 32u + density;
        while (g->euclidean_step[i] >= length) g->euclidean_step[i] -= length;
        if (lut[address] & ((uint32_t)1u << g->euclidean_step[i])) g->state |= mask;
        if (g->euclidean_step[i] == 0u) reset_bits |= mask;
        mask <<= 1;
    }
    g->state |= (uint8_t)(reset_bits << 3);
}
static void grids_evaluate(grids_state_t *g) {
    g->state = 0u;
    g->random_state = grids_random_update(g->random_state);
    if (g->pulse != 0u) return;
    if (g->settings.mode == GRIDS_MODE_EUCLIDEAN) grids_evaluate_euclidean(g);
    else grids_evaluate_drums(g);
}
void grids_init(grids_state_t *g) {
    grids_clear(g, (uint16_t)sizeof(*g));
    g->random_state = 0x21u;
    g->settings.mode = GRIDS_MODE_DRUMS;
}
void grids_reset(grids_state_t *g) {
    g->step = 0u;
    g->pulse = 0u;
    grids_clear(g->euclidean_step, (uint16_t)sizeof(g->euclidean_step));
}
void grids_set_settings(grids_state_t *g, const grids_settings_t *settings) {
    g->settings = *settings;
    g->settings.mode = settings->mode == GRIDS_MODE_EUCLIDEAN ? GRIDS_MODE_EUCLIDEAN : GRIDS_MODE_DRUMS;
}
uint8_t grids_tick(grids_state_t *g, uint8_t num_pulses) {
    uint8_t i;
    grids_evaluate(g);
    g->beat = (uint8_t)((g->step & 7u) == 0u);
    g->first_beat = (uint8_t)(g->step == 0u);
    g->pulse = (uint8_t)(g->pulse + num_pulses);
    while (g->pulse >= 3u) {
        g->pulse = (uint8_t)(g->pulse - 3u);
        if (!(g->step & 1u)) for (i = 0; i < 3u; ++i) ++g->euclidean_step[i];
        ++g->step;
    }
    if (g->step >= 32u) g->step = (uint8_t)(g->step - 32u);
    return g->state;
}
uint8_t grids_step(const grids_state_t *g) { return g->step; }
