/*
 * Multi-Impulse Inferencing Library
 * Merged from 2 Edge Impulse projects:
 * - Wake Word Detection (Project 890261): "hey_boo", "noise", "unknown"
 * - Face Recognition (Project 966942): "hung", "unknown"
 */

#ifndef MULTI_IMPULSE_INFERENCING_H
#define MULTI_IMPULSE_INFERENCING_H

#include "edge-impulse-sdk/classifier/ei_run_classifier.h"
#include "model-parameters/model_variables.h"

// Wake Word impulse handle (Project 890261)
extern ei_impulse_handle_t& impulse_handle_890261_1;

// Face Recognition impulse handle (Project 966942)
extern ei_impulse_handle_t& impulse_handle_966942_1;

#endif
