/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "cmsis_os.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void PrintBytes( uint8_t* buffer, uint16_t len, char printOffset, uint32_t offset);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DIAG_TX_Pin GPIO_PIN_6
#define DIAG_TX_GPIO_Port GPIOB
#define LED_GREEN1_Pin GPIO_PIN_3
#define LED_GREEN1_GPIO_Port GPIOD
#define DIAG_RX_Pin GPIO_PIN_7
#define DIAG_RX_GPIO_Port GPIOB
#define LED_RED_Pin GPIO_PIN_13
#define LED_RED_GPIO_Port GPIOI
#define FRAME_RATE_Pin GPIO_PIN_3
#define FRAME_RATE_GPIO_Port GPIOG
#define TP_IRQ_Pin GPIO_PIN_2
#define TP_IRQ_GPIO_Port GPIOG
#define TP_IRQ_EXTI_IRQn EXTI2_IRQn
#define MCU_ACTIVE_Pin GPIO_PIN_6
#define MCU_ACTIVE_GPIO_Port GPIOA
#define LED_GREEN2_Pin GPIO_PIN_2
#define LED_GREEN2_GPIO_Port GPIOJ

/* USER CODE BEGIN Private defines */

// Let LOG debug macros work outside main.c/.h
extern UART_HandleTypeDef huart1;
extern char gucDiagnosticOutput[2048];
extern osMutexId DiagnosticMutexHandle;
extern osMutexId DiagnosticRxQueueHandle;
extern osMutexId ZWaveRxQueueHandle;

#define LOG(...) {\
  osMutexWait(DiagnosticMutexHandle, 5000);\
  sprintf(gucDiagnosticOutput, __VA_ARGS__);\
  HAL_UART_Transmit(&huart1, (uint8_t *)gucDiagnosticOutput, strlen(gucDiagnosticOutput), strlen(gucDiagnosticOutput));\
  osMutexRelease(DiagnosticMutexHandle);\
}

#define LOG_NOW(...) {\
  sprintf(gucDiagnosticOutput, __VA_ARGS__);\
  HAL_UART_Transmit(&huart1, (uint8_t *)gucDiagnosticOutput, strlen(gucDiagnosticOutput), strlen(gucDiagnosticOutput));\
}

#define LOGV1 LOG
#define LOGV2

//
// Intertask message IDs
//
typedef enum Intertask_messages
{
  msgid_NOP = 0,

  // for Z-Wave Sentinel
  msgid_EXTI_MAIN_MAINS_POWER_TRIGGERED,  // no payload
  msgid_MAIN_DISPLAY_RTC,             // no payload
  msgid_MAIN_PRINT_ELAPSED_TIME,      // no payload
  msgid_MAIN_INPUT_START_CALIBRATION, // no payload
  msgid_MAIN_INPUT_ENABLE_ALARM_CHECKS,// no payload
  msgid_MAIN_OUTPUT_POWER_LED_ON,     // no payload
  msgid_MAIN_OUTPUT_POWER_LED_OFF,    // no payload
  msgid_MAIN_OUTPUT_ONLINE_LED_ON,    // no payload
  msgid_MAIN_OUTPUT_ONLINE_LED_OFF,   // no payload
  msgid_MAIN_OUTPUT_ALARM_LED_ON,     // no payload
  msgid_MAIN_OUTPUT_ALARM_LED_OFF,    // no payload
  msgid_MAIN_OUTPUT_LAMP_TEST_ON,     // no payload
  msgid_MAIN_OUTPUT_LAMP_TEST_OFF,    // no payload
  msgid_MAIN_OUTPUT_RTC_STOPPED,      // no payload
  msgid_MAIN_OUTPUT_ALARM_EXISTS,         // no payload
  msgid_MAIN_OUTPUT_NO_ALARM,             // no payload
  msgid_MAIN_OUTPUT_UNACKED_ALARM_EXISTS, // no payload
  msgid_MAIN_OUTPUT_NO_UNACKED_ALARM,     // no payload
  msgid_MAIN_OUTPUT_RESET_IN_PROGRESS, // no payload
  msgid_MAIN_TOUCHGFX_SET_CURRENT_ZONE,   // 1 payload: new current zone (within zone limits)
  msgid_MAIN_TOUCHGFX_STANDBY_UPDATE,   // no payload
  msgid_INPUT_CHECK_MAINS_CONNECTED,  // no payload
  msgid_INPUT_MAIN_RESET_BUTTON_PRESSED, // no payload
  msgid_MAIN_NETWORK_UPDATE_RTC,      // no payload
  msgid_MAIN_NETWORK_PING,            // no payload
  msgid_MAIN_NETWORK_UPDATE_POST,     // no payload
  msgid_MAIN_FLASH_DIAGNOSTIC_ON,     // no payload
  msgid_MAIN_FLASH_DIAGNOSTIC_OFF,    // no payload
  msgid_MAIN_FLASH_COPY_APP,          // no payload
  msgid_MAIN_FLASH_WRITE_APP,         // no payload
  msgid_MAIN_FLASH_APP_CRC,           // no payload
  msgid_MAIN_FLASH_ERASE,             // no payload
  msgid_MAIN_REBOOT,                  // no payload
  msgid_MAIN_ZWAVE_EXCLUSION,         // no payload
  msgid_NETWORK_MAIN_ONLINE_STATE,      // 1 payload: online state
  msgid_NETWORK_OUTPUT_ONLINE_STATE,    // 1 payload: online state
  msgid_NETWORK_OUTPUT_CONNECTION_ERROR,// 1 payload: network connection error code
  msgid_NETWORK_OUTPUT_INITIALIZE_ERROR,// no payload
  msgid_TOUCHGFX_MAIN_SET_CURRENT_ZONE,   // 1 payload: new current zone (within zone limits)
} Intertask_message_ID;

//
// Diagnostic state machine commands
//
typedef enum Diagnostic_state_machine_commands
{
  DIAGNOSTIC_SM_CMD_INITIALIZE,
  DIAGNOSTIC_SM_CMD_RUN,
  DIAGNOSTIC_SM_CMD_STOP,
  DIAGNOSTIC_SM_CMD_STATE,
} DiagnosticStateMachineCommand;

//
// Diagnostic state machine states
//
typedef enum Diagnostic_state_machine_states
{
  DIAGNOSTIC_STATE_STARTUP,
  DIAGNOSTIC_STATE_ENABLED,
  DIAGNOSTIC_STATE_DISABLED,
} DiagnosticState;

//
// Z-Wave SerialAPI state machine commands
//
typedef enum ZWave_state_machine_commands
{
  ZWAVE_SM_CMD_INITIALIZE,
  ZWAVE_SM_CMD_RUN,
  ZWAVE_SM_CMD_STATE,
} ZWaveStateMachineCommand;

//
// Z-Wave SerialAPI states
//
typedef enum ZWave_state
{
  ZWAVE_IDLE,
  ZWAVE_FRAME_PARSE,
  ZWAVE_TX_SERIAL,
  ZWAVE_CALLBACK_TX_SERIAL,
  ZWAVE_COMMAND_TX_SERIAL,
} ZWaveState;

typedef enum ZWave_Rx_State
{
  ZWAVE_RX_SOF,
  ZWAVE_RX_LEN,
  ZWAVE_RX_TYPE,
  ZWAVE_RX_CMD,
  ZWAVE_RX_DATA,
  ZWAVE_RX_CHECKSUM,
} ZWaveRxState;

#define RECEIVE_BUFFER_SIZE     180
#define FRAME_LENGTH_MIN        3
#define FRAME_LENGTH_MAX        RECEIVE_BUFFER_SIZE

typedef enum ZWave_Rx_Parse_Result
{
  ZWAVE_RX_PARSE_IDLE,             // returned if nothing special has happened
  ZWAVE_RX_PARSE_FRAME_RECEIVED,   // returned when a valid frame has been received
  ZWAVE_RX_PARSE_FRAME_SENT,       // returned if frame was ACKed by the other end
  ZWAVE_RX_PARSE_FRAME_ERROR,      // returned if frame has error in Checksum
  ZWAVE_RX_PARSE_RX_TIMEOUT,       // returned if Rx timeout has happened
  ZWAVE_RX_PARSE_TX_TIMEOUT        // returned if Tx timeout (waiting for ACK) ahs happened
} ZWaveRxParseResult_t;

typedef struct {
  uint8_t ack_timeout;
  uint32_t ack_timeout_ms;
  uint8_t byte_timeout;
  uint32_t byte_timeout_ms;
  ZWaveRxState state;
  uint8_t expect_bytes;
  uint8_t ack_needed;
  uint8_t buffer_len;
  uint8_t buffer[RECEIVE_BUFFER_SIZE];
  uint8_t rx_active;
  uint8_t rx_wait_count;
} ZWaveRxInterface_t;

typedef struct {
  uint8_t sof;
  uint8_t len;
  uint8_t type;
  uint8_t cmd;
  uint8_t payload[UINT8_MAX];
} ZWaveTxFrame_t;

// Z-Wave buffer sizes
#define BUF_SIZE_RX 168
#define BUF_SIZE_TX 168

typedef struct {
  uint8_t sof;
  uint8_t len;
  uint8_t type;
  uint8_t cmd;
  uint8_t payload[RECEIVE_BUFFER_SIZE]; //size defined to fix SonarQube errors
} *ZWaveInterfaceFrame_ptr;

extern ZWaveInterfaceFrame_ptr const ZWaveSerialFrame;

/////////////////////////////
//// TEST MAB 2025.10.03
//// Temporary "saved" IP address bytes
extern uint8_t gucAddress1Saved;
extern uint8_t gucAddress2Saved;
extern uint8_t gucAddress3Saved;
extern uint8_t gucAddress4Saved;
extern uint8_t gucDNS1Saved;
extern uint8_t gucDNS2Saved;
extern uint8_t gucDNS3Saved;
extern uint8_t gucDNS4Saved;
extern uint8_t gucGateway1Saved;
extern uint8_t gucGateway2Saved;
extern uint8_t gucGateway3Saved;
extern uint8_t gucGateway4Saved;
extern uint8_t gucNetmask1Saved;
extern uint8_t gucNetmask2Saved;
extern uint8_t gucNetmask3Saved;
extern uint8_t gucNetmask4Saved;

//// Temporarily saved DHCP
extern uint8_t gucIsDHCPEnabled;

//// Temporary Standby mode and countdown
// JJR-STANDBY
#define DEFAULT_STANDBY_MINS    60
typedef enum  {eSTANDBY_OFF=0,  eSTANDBY_CONFIG,  eSTANDBY_NO_COUNTDOWN} eStandbyMode;
#define DEFAULT_STANDBY_MODE    eSTANDBY_OFF
#define STANDBY_NO_COUNTDOWN    (0xFFFFFFFF)                            /* Do not count down, stay in standby mode */
//  Standby Mode
extern uint8_t gucStandbyMode;
extern uint32_t gulStandbyCounter;  /* In Standby mode when When <> 0 */
/////////////////////////////

// ZWave TX/RX buffers
#define SERIAL_BUFFER_SIZE (4096)
//extern uint8_t gucZWaveTxBuffer[SERIAL_BUFFER_SIZE];
extern uint8_t gucZWaveRxBuffer[SERIAL_BUFFER_SIZE];

/* Max number of times a frame will be transmitted to PC */
#define MAX_SERIAL_RETRY 3

/* Number of bytes in a homeID */
#define HOMEID_LENGTH 4

// from comm_interface.h
#define BUFFER_CHECK_TIME_MS    250
#define DEFAULT_ACK_TIMEOUT_MS  1500
#define DEFAULT_BYTE_TIMEOUT_MS 150
#define HEADER_LEN              4
#define ACK_LEN                 1
#define CRC_LEN                 1

// from sl_dcdc.h
typedef enum sl_dcdc_config_t{
  EDCDCMODE_AUTO,
  EDCDCMODE_BYPASS,
  EDCDCMODE_DCDC_LOW_NOISE
} sl_dcdc_config_t;

// Define a "don't care" constant
#define IGNORE (0)

/* FUNC_ID_SERIAL_API_STARTED Capabilities bit field definitions */
typedef enum {
  SERIAL_API_STARTED_CAPABILITIES_L0NG_RANGE = 1 << 0 // Controller is Z-Wave Long Range capable
                                               /* Can be extended with future capability bits here */
} eSerialAPIStartedCapabilities;

//typedef enum ZWave_Node_State
//{
//  ZWAVE_NODE_EMPTY,         // DSK not written
//  ZWAVE_NODE_READY,         // DSK written to node provisioning list; end node not connected
//  ZWAVE_NODE_DETECTED,      // End node with correlated DSK detected
//  ZWAVE_NODE_INCLUSION,     // End node joining home network
//  ZWAVE_NODE_BOOTSTRAP,     // End node sharing key information
//  ZWAVE_NODE_ACTIVE,        // End node fully connected, including security
//  ZWAVE_NODE_REMOVED,       // End node being removed from home network; DSK being erased from node provisioning list
//} ZWaveNodeState;

//
// SmartStart state machine commands
//
typedef enum SmartStart_state_machine_commands
{
  SMARTSTART_SM_CMD_INITIALIZE,
  SMARTSTART_SM_CMD_SET_STATE,
  SMARTSTART_SM_CMD_RUN,
  SMARTSTART_SM_CMD_STATE,
} SmartStartStateMachineCommand;

//
// SmartStart secure connection states
//
typedef enum
{
  SMARTSTART_EMPTY,         // DSK not written
  SMARTSTART_READY,         // DSK written to node provisioning list; end node not connected
  SMARTSTART_DETECTED,      // End node with correlated DSK detected
  SMARTSTART_INCLUSION,     // End node joining home network
  SMARTSTART_BOOTSTRAP,     // End node sharing key information
  SMARTSTART_CONNECTED,     // End node fully connected, including security
  SMARTSTART_EXCLUSION,     // End node being removed from home network
  SMARTSTART_REMOVED,       // End node removed from home network; DSK being erased from node provisioning list
} SmartStartState;

// Struct for Inner SPANs
typedef struct {
    uint8_t  IsActive;
    uint8_t  Key[16];
    uint8_t  V[16];
    uint8_t  Nonce[16];
} inner_span_t;

//  Node provisioning list (i.e. DSK and state variables for end nodes
#define DSK_LENGTH_BYTES   16
#define ZWAVE_NODE_PROVISIONING_LIST_MESH_ONLY (0)
#define ZWAVE_NODE_PROVISIONING_LIST_LR_CAPABLE (1)
#define ZWAVE_NODE_PROVISIONING_LIST_SMARTSTART (0)
#define ZWAVE_NODE_PROVISIONING_LIST_S2_MANUAL (1)
typedef struct {
    uint8_t  dsk[DSK_LENGTH_BYTES];
    uint8_t  lr_capable;       // 0 = mesh only, 1 = LR capable
    uint8_t  requested_keys;   // bitmask for S2 keys
    uint8_t  granted_keys;     // bitmask for S2 keys granted by the controller
    uint8_t  boot_mode;        // e.g., SmartStart vs S2 manual
    SmartStartState  status;   // pending, included, ignored, failed
    uint16_t NodeID;           // 2-byte NodeID
    uint8_t  ECDHPublicKey[32];// ECDH public key; 32 bytes for Curve25519 KEX scheme
    uint8_t  REI[16];          // Receiver's Entropy Input
    uint8_t  SEI[16];          // Sender's Entropy Input
    // optional more fields
    uint8_t  basic_device_type;
    uint8_t  generic_device_type;
    uint8_t  specific_device_type;
    uint8_t  CC_list_length;          // Command Class list size/count
    uint8_t  CC_list_buffer[32];      // Command Class list (of supported CCs)
} pl_entry_t;
#define NODE_PROVISIONING_LIST_COUNT (5)
// WARNING - DSK_UNAVAILABLE and DSK_UNKNOWN must be values greater than NODE_PROVISIONING_LIST_COUNT
#define DSK_UNAVAILABLE (0xFF)
#define DSK_UNKNOWN     (0xFE)

#define NODE_ID_UNAVAILABLE (0xFFFF)
#define NODE_ID_TEMPORARY_KEY (NODE_ID_UNAVAILABLE)

#define S2_MAX_PLAINTEXT_LENGTH  (50)    // 80-byte tx buffer - 22 (header + SPAN ext) - 8 (tag)
#define S2_RESEND_WINDOW_MS      (3000)  // a Nonce Report later than this isn't tied to our send

#define NODE_TXQ_DEPTH          (20)
#define NODE_TXQ_REPORT_TMO_MS  (S2_RESEND_WINDOW_MS + 4000)   // must exceed S2_RESEND_WINDOW_MS (SOS + resend round trip)
#define NODE_TXQ_RETRIES        (2)
#define NODE_TXQ_SOS_GRACE_MS   (500)

#define NODE_BATTERY_POLL_INTERVAL_SECONDS (60*60)
//// TEST MAB 2026.12.07 #define NODE_WAKEUP_INTERVAL_SECONDS (60)
//// TEST MAB 2026.11.09 #define NODE_WAKEUP_INTERVAL_SECONDS (20)
#define NODE_WAKEUP_INTERVAL_SECONDS (10*60)

typedef enum { TXQ_IDLE, TXQ_WAIT_TX_DONE, TXQ_WAIT_REPORT, TXQ_WAIT_SOS } txq_state_t;

typedef struct {
  uint8_t  Plaintext[S2_MAX_PLAINTEXT_LENGTH];
  uint8_t  Length;
  uint8_t  ExpectCC;        // 0 = no report expected (e.g. Set, WakeUp No More Info)
  uint8_t  ExpectCmd;
  uint8_t  RetriesLeft;
} txq_item_t;


// Node connection list
typedef struct {
  uint16_t NodeID;                      // 2-byte NodeID
  uint8_t  KeyCCM[16];                  // KeyCCM for the given network key
  uint8_t  PersonalizationString[32];   // PersonalizationString for the given network key
  uint8_t  KeyMPAN[16];                 // KeyMPAN for the given network key
  inner_span_t SPAN;                    // SPAN for the given network key
  uint8_t  isSEIPending;                // TRUE = need new SEI
  uint8_t  GenericDeviceType;
  uint8_t  SpecificDeviceType;
  uint8_t  SensorTypes[10];             // Supported sensor types
  uint32_t BatteryPollCountdown;        // Seconds before polling end node battery
  // --- per-node transaction queue; TxQ[TxQHead] is the in-flight item ---
  txq_item_t  TxQ[NODE_TXQ_DEPTH];
  uint8_t     TxQHead, TxQCount;
  txq_state_t TxQState;
  uint32_t    TxQTick;             // HAL_GetTick() at last state change
  uint8_t  isResendAllowed;        // one S2 SOS resend per transmission of the head item
  uint8_t  isResendRequested;      // set by the Nonce Report handler, consumed by ZWaveTask
  uint8_t     isAwake;             // sleeping node: TRUE between WakeUp Notification and No More Info
  uint8_t  isSleepCapable;         // sleeping node: TRUE if supports Wakeup CC; FALSE otherwise
} cl_entry_t;


//
// Bootstrap state machine commands
//
typedef enum Bootstrap_state_machine_commands
{
  BOOTSTRAP_SM_CMD_INITIALIZE,
  BOOTSTRAP_SM_CMD_RUN,
  BOOTSTRAP_SM_CMD_STATE,
} BootstrapStateMachineCommand;

//
// Bootstrap states
//
typedef enum
{
  BOOTSTRAP_IDLE,                   // Bootstrap state is idle; no key exchange yet
  BOOTSTRAP_KEX,                    // KEX key exchange
  BOOTSTRAP_PUBLIC_KEY,             // ECDH public keys exchange
  BOOTSTRAP_TEMP_NONCE_GET,         // waiting for temporary nonce, i.e. temporary SPAN
  BOOTSTRAP_TEMP_NONCE_SET,         // temporary SPAN being configured
  BOOTSTRAP_NETWORK_KEY_GET,        // waiting for KEY Get
  BOOTSTRAP_NETWORK_NONCE_GET,      // waiting for nonce, i.e. SPAN
  BOOTSTRAP_NETWORK_KEY_VERIFY,     // waiting for KEY Verify
  BOOTSTRAP_NETWORK_VERIFY_SPAN,    // waiting for Nonce Report
  BOOTSTRAP_NETWORK_KEY_DONE,       // waiting for Transfer End
  BOOTSTRAP_COMPLETE,               // S2 Bootstrap completed successfully
  BOOTSTRAP_ERROR,                  // S2 Bootstrap failed or timed out
} BootstrapState;


// NVR offsets
#define NVR_UNUSED_OFFSET 0xFF
#define NVR_PUK_OFFSET  0x23
#define NVR_PRK_OFFSET  0x43
#define NVR_HW_VER_OFFSET 0x70
#define NVR_HW_VER_SIZE   1


// Additional Authenticated Data (AAD) for S2 AES-CCM
// MAB 2026.10.28 Claude: the former aad_t struct (fixed 16-bit NodeIDs) only
// matched the Long Range AAD format. The AAD is now built as a byte buffer by
// ZWave_S2_Build_AAD():
//   Classic Z-Wave (both NodeIDs <= 0xFF):
//     SenderNodeID(1) | ReceiverNodeID(1) | HomeID(4) | MsgLength(2) | Seq(1) | ExtFlags(1) | [unencrypted extensions]
//   Long Range (either NodeID > 0xFF):
//     SenderNodeID(2) | ReceiverNodeID(2) | HomeID(4) | MsgLength(2) | Seq(1) | ExtFlags(1) | [unencrypted extensions]
//   All multi-byte fields are big-endian (MSB first).
#define S2_AAD_MAX_LENGTH (48)


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
