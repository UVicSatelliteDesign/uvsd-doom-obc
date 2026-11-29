/**
 * @file		: command.c
 * @brief		: Implementation of command handling functions
 */

#include "main.h"
#include "command.h"
#include <string.h>

extern UART_HandleTypeDef huart1;

void handle_command(void *vpParameters) {
	/* TODO: Implement command handling */
	for(;;) {}
}

CommandStatus_t send_command_to_payload(const doom_command_t *command) {
	(void)command;
	/* TODO: Transmit game-input bytes to the payload board. */
	return CMD_OK;
}

CommandStatus_t send_command_response_to_ttc(const command_response_t *response) {
	(void)response;
	/* TODO: Transmit response bytes to TTC for downlink. */

    // check that we got a response
    if (response == NULL) {
        return CMD_ERR_NULL;
    } // if

    // check that length is 0 if data is NULL
    if (response->data == NULL && response->length != 0u) {
        return CMD_ERR_NULL;
    } // if

    // check the length is within limits
    if (response->length > CMD_MAX_BODY_LEN || response->length < 0u) {
    	return CMD_ERR_INVALID_LEN;
    } // if

    // set up the response to send as array - uses little-endian for length
    uint8_t details[4 + CMD_MAX_BODY_LEN];
    details[0] = response->command_id;
    details[1] = (uint8_t)((int8_t)response->status);
    details[2] = (uint8_t)(response->length & 0xFFu);         // least significant
    details[3] = (uint8_t)((response->length >> 8) & 0xFFu);  // most significant

    // add the response data to the array
    if (response->length > 0u) {
        memcpy(&details[4], response->data, response->length);
    } // if

    // transmit the response details via UART
    if (HAL_UART_Transmit(&huart1, details, (uint16_t)(4 + response->length), 0xFFu) != HAL_OK) {
    	return CMD_ERR_TX;
    } // if

    return CMD_OK;

} // send_command_response_to_ttc
