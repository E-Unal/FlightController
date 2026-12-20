/*
 * ring_buffer.h
 *
 *  Created on: 23 Kas 2026
 *      Author: erhnu
 */

#ifndef RING_BUFFER_H_
#define RING_BUFFER_H_

#include <stdint.h>
#include <stdbool.h>

#define BUFFER_SIZE 16

typedef struct{
	uint8_t storage[BUFFER_SIZE];
	volatile uint16_t head;
	volatile uint16_t tail;

} RingBuffer_t;

void RB_Start(RingBuffer_t *rb);
bool RB_WriteData(RingBuffer_t *rb, uint8_t data);
bool RB_ReadData(RingBuffer_t *rb, uint8_t *readed_data);
bool RB_AskEmpty(const RingBuffer_t *rb);

#endif /* RING_BUFFER_H_ */
