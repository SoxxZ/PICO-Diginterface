#ifndef ADC_INPUT_H_
#define ADC_INPUT_H_

#include <stdint.h>

#define ADC_PIN         26
#define ADC_INPUT       0

#define ADC_SAMPLE_RATE 48000
#define ADC_OVERSAMPLE 8
#define ADC_BUF_SAMPLES (ADC_SAMPLE_RATE / 1000 * ADC_OVERSAMPLE) /* 384 */

/* Measured mid-scale bias for this unit (calibration battery, 2026-10-22).
 * Two runs gave 1976.8 and 1987.7 -> mean 1982, drift ~6 counts (±1 mFS).
 * Firmware previously assumed 2048, which put ~-30 mFS DC on every capture. */
#define ADC_BIAS 1982

void adc_input_init(void);
const int16_t *adc_input_read(void);

#endif
