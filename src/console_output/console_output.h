/*
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/
//@@ ==============================
//@@ this is a merger of stuff from FACE and GAZE projects.
//@@ ==============================
/**********************************************************************************************************************
* File Name    : console_output.h
* Description  : Console output utilities
*********************************************************************************************************************/

#ifndef CONSOLE_OUTPUT_H_
#define CONSOLE_OUTPUT_H_

/***********************************************************************************************************************
* Includes
**********************************************************************************************************************/
#include "hal_data.h"
#include "common_util.h"
#include "stdio.h"

/**********************************************************************************************************************
* Macro definitions
**********************************************************************************************************************/
#define BUFFER_LINE_LENGTH (1024)

/**********************************************************************************************************************
* Exported function prototypes
**********************************************************************************************************************/
extern char sprintf_buffer[];

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize console (UART/RTT) */
fsp_err_t console_output_init (void);

/* Print string to console */
vision_ai_app_err_t print_to_console (char * p_data);

/* Read single character from console input */
int8_t input_from_console (void);

#ifdef __cplusplus
}
#endif

#endif /* CONSOLE_OUTPUT_H_ */
