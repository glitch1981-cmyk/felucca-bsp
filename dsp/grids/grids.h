// Copyright 2011 Emilie Gillet.
// Mutable Instruments Grids pattern generator port for Felucca.
// GPL-3.0-or-later; retain upstream attribution and license terms.
#ifndef FELUCCA_GRIDS_H
#define FELUCCA_GRIDS_H
#include <stdint.h>

typedef enum { GRIDS_MODE_EUCLIDEAN = 0, GRIDS_MODE_DRUMS = 1 } grids_mode_t;
typedef struct { uint8_t x, y, randomness; } grids_drums_settings_t;
typedef union {
    grids_drums_settings_t drums;
    uint8_t euclidean_length[3];
} grids_options_t;
typedef struct {
    grids_options_t options; /* original Grids union: X/Y/Randomness become the three lengths in Euclidean mode */
    uint8_t density[3]; /* BD, SD, HH; 0..255, original Grids polarity */
    grids_mode_t mode;
} grids_settings_t;
typedef struct {
    uint8_t pulse;
    uint8_t step;
    uint8_t euclidean_step[3];
    uint8_t state;
    uint8_t part_perturbation[3];
    uint16_t random_state;
    uint8_t first_beat;
    uint8_t beat;
    grids_settings_t settings;
} grids_state_t;

void grids_init(grids_state_t *g);
void grids_reset(grids_state_t *g);
void grids_set_settings(grids_state_t *g, const grids_settings_t *settings);
/* One call per source clock pulse. num_pulses follows original TickClock semantics. */
uint8_t grids_tick(grids_state_t *g, uint8_t num_pulses);
uint8_t grids_step(const grids_state_t *g);

#endif
