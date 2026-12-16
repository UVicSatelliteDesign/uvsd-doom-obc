/**
 * @file		: command.c
 * @brief		: Implementation of command handling functions
 */

#include "main.h"
#include "command.h"
#include <string.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "queue.h"

#define PACKETS_IN_BUFFER 6u
#define MESSAGES_IN_QUEUE 3u			// Shouldn't be larger than PACKETS_IN_BUFFER.
#define BUFFER_SIZE (MAXIMUM_COMMAND_LENGTH * PACKETS_IN_BUFFER)

UART_HandleTypeDef* huart_TTC;			// Gets assigned within handle_command.
QueueHandle_t message_queue = NULL;
uint8_t buffer_Rx[BUFFER_SIZE];
static volatile uint16_t previous_Size = 0;	// Used for calculating packet length in RxEventCallback.

typedef struct{
	uint16_t start_index;
	uint8_t packet_length;
} packet_message_t;

static bool verify_packet_integrity(const uint8_t* command){
	// ToDo: Implement packet integrity checking.
	return (true);
}

static bool command_for_payload(const uint8_t* command){
	// ToDo: Implement checking packet contents to determine if its for the payload.
	return (true);
}

static bool command_requires_response(const uint8_t* command){
	// ToDo: Implement checking whether packet requires a response.
	return (true);
}

void handle_command(void* vpParameters) {
	huart_TTC = (UART_HandleTypeDef*) vpParameters;
	message_queue = xQueueCreate(MESSAGES_IN_QUEUE, sizeof(packet_message_t));

	HAL_UARTEx_ReceiveToIdle_DMA(huart_TTC, buffer_Rx, BUFFER_SIZE);
	__HAL_DMA_DISABLE_IT(huart_TTC -> hdmarx, DMA_IT_HT);
	__HAL_DMA_DISABLE_IT(huart_TTC -> hdmarx, DMA_IT_TC);

	packet_message_t incoming_message;
	uint8_t packet_from_message[MAXIMUM_COMMAND_LENGTH];
	for(;;){
		xQueueReceive(message_queue, &incoming_message, portMAX_DELAY);
		if (incoming_message.start_index + incoming_message.packet_length <= BUFFER_SIZE){
			// Linear appending.
			memcpy(packet_from_message, &buffer_Rx[incoming_message.start_index], incoming_message.packet_length);
		}
		else{
			// Wrap around (modulo) appending.
			uint8_t first_section = BUFFER_SIZE - 1 * incoming_message.start_index;
			uint8_t second_section = incoming_message.packet_length - 1 * first_section;

			memcpy(packet_from_message, &buffer_Rx[incoming_message.start_index], first_section);
			memcpy(&packet_from_message[first_section], buffer_Rx, second_section);
		}

		if (verify_packet_integrity(packet_from_message)){
			if (command_for_payload(packet_from_message)){
#warning "ToDo: Complete the struct initialization for proper implementation."
				doom_command_t payload_command = {
						.source = 0,		// ToDo: Determine source from packet.
						.command = 0,		// ToDo: Determine command type from packet.
						.length = incoming_message.packet_length,
						.data = packet_from_message
				};
				if (send_command_to_payload(&payload_command) != CMD_OK){
					// ToDo: Implement error checking.
				}
			}
			if (command_requires_response(packet_from_message)){
#warning "ToDo: Complete the struct initialization for proper implementation."
				command_response_t response = {
						.command_id = 0,	// ToDo: Determine the ID of command.
						.status = 0,		// ToDo: Determine the status.
						.length = 0,		// ToDo: Determine the length of response.
						.data = NULL		// ToDo: Determine the response to send.
				};
				if (send_command_response_to_TTC(&response) != CMD_OK){
					// ToDo: Implement error checking.
				}
			}
		}
		else{
			// ToDo: We should probably keep track how many packets did not pass the integrity check.
		}
	}
}

/*
 * @brief: User implementation of HAL UART receive event call back interrupt.
 * @note: Refer to the declaration of the function within HAL drivers.
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size){
	if (huart -> Instance == huart_TTC -> Instance){
		if (HAL_UARTEx_GetRxEventType(huart) == HAL_UART_RXEVENT_IDLE){
			uint8_t calculated_packet_length = 0;

			if (Size > previous_Size){
				// This is linear appending.
				calculated_packet_length = Size - 1 * previous_Size;
			}
			else if (Size < previous_Size){
				// This is wrap around (modulo) appending.
				calculated_packet_length = BUFFER_SIZE - 1 * previous_Size + Size;
			}
			else{
				return;
			}

			packet_message_t new_packet_message = {
					.start_index = previous_Size,
					.packet_length = calculated_packet_length
			};
			BaseType_t xHigherPriorityTaskWoken = pdFALSE;
			previous_Size = Size % BUFFER_SIZE;
			xQueueSendFromISR(message_queue, &new_packet_message, &xHigherPriorityTaskWoken);
			portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
		}
	}
}

CommandStatus_t send_command_to_payload(const doom_command_t *command) {
	(void)command;
	/* TODO: Transmit game-input bytes to the payload board. */
	return CMD_OK;
}

CommandStatus_t send_command_response_to_TTC(const command_response_t *response) {
	(void)response;
	/* TODO: Transmit response bytes to TTC for downlink. */
	return CMD_OK;
}

/*
 * @brief: User implementation of HAL UART error callback interrupt.
 * @note: Refer to the declaration of the function within HAL drivers.
 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
	// ToDo: Implement the UART error handling.
	if (huart -> Instance == huart_TTC -> Instance){
		uint32_t error = HAL_UART_GetError(huart);

		// 1) Clear any potential error flags:
		__HAL_UART_CLEAR_FLAG(huart, UART_CLEAR_PEF | UART_CLEAR_FEF | UART_CLEAR_NEF | UART_CLEAR_OREF);

		// 2) Clears the contents of the RDR register:
		//__HAL_UART_FLUSH_DRREGISTER(huart);	Unsure how this works!

		// 3) Reset the Rx buffer tracking:
		previous_Size = 0;

		// 4) Restart the DMA reception:
		HAL_UARTEx_ReceiveToIdle_DMA(huart_TTC, buffer_Rx, BUFFER_SIZE);
		__HAL_DMA_DISABLE_IT(huart_TTC -> hdmarx, DMA_IT_HT);
		__HAL_DMA_DISABLE_IT(huart_TTC -> hdmarx, DMA_IT_TC);

		// 5) ToDo: Log the error code.
	}
}
