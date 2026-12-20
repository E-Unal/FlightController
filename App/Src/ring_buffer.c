/*
 * ring_buffer.c
 *
 *  Created on: 23 Kas 2026
 *      Author: erhnu
 */

#include "ring_buffer.h"

void RB_Start(RingBuffer_t *rb){
	rb->head = 0;
	rb->tail = 0;
}

bool RB_AskEmpty(const RingBuffer_t *rb){
	return (rb->head == rb->tail);
}

bool RB_WriteData(RingBuffer_t *rb, uint8_t data){
	// Bir sonraki yazma indeksini hesapla (Sona gelince % ile basa sar!)
	uint16_t next_head = (rb->head + 1) % BUFFER_SIZE;

	if (next_head == rb->tail){
		return false;

	}

	rb->storage[rb->head] = data; // veriyi yaz.
	rb->head = next_head; // İmleci ilerlet.

	return true;
}

bool RB_ReadData(RingBuffer_t *rb, uint8_t *readed_data){
	if (RB_AskEmpty(rb)){
		return false; // Okunacak yeni veri yok
	}

	*readed_data = rb->storage[rb->tail]; // Veriyi Pointer üzerinden dışarı aktar.
	rb->tail = (rb->tail + 1) % BUFFER_SIZE; // Okuma imlecini ilerlet.

	return true;
}
