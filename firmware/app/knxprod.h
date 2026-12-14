#pragma once


#define paramDelay(time) (uint32_t)( \
            (time & 0xC000) == 0xC000 ? (time & 0x3FFF) * 100 : \
            (time & 0xC000) == 0x0000 ? (time & 0x3FFF) * 1000 : \
            (time & 0xC000) == 0x4000 ? (time & 0x3FFF) * 60000 : \
            (time & 0xC000) == 0x8000 ? ((time & 0x3FFF) > 1000 ? 3600000 : \
                                         (time & 0x3FFF) * 3600000 ) : 0 )
                                             
#define ETS_ModuleId_NONE 0
#define ETS_ModuleId_BASE 1
#define ETS_ModuleId_UCT 2
#define ETS_ModuleId_SWA 3
#define ETS_ModuleId_LOG 4
#define ETS_ModuleId_FCB 5
#define ETS_ModuleId_SAX 6
#define MAIN_FirmwareName "Schaltaktor REG 12CH (OpenKNX)"
#define MAIN_OpenKnxId 0xAF
#define MAIN_ApplicationNumber 83
#define MAIN_ApplicationVersion 10
#define MAIN_ApplicationEncoding iso-8859-15
#define MAIN_ParameterSize 14419
#define MAIN_MaxKoNumber 1117
#define MAIN_OrderNumber "OpenKnxSchaltaktor12"
#define BASE_ModuleVersion 24
#define UCT_ModuleVersion 5
#define SWA_ModuleVersion 3
#define LOG_ModuleVersion 67
#define FCB_ModuleVersion 10
// Parameter with single occurrence


#define BASE_StartupDelayBase                     0      // 2 Bits, Bit 7-6
#define     BASE_StartupDelayBaseMask 0xC0
#define     BASE_StartupDelayBaseShift 6
#define BASE_StartupDelayTime                     0      // 14 Bits, Bit 13-0
#define     BASE_StartupDelayTimeMask 0x3FFF
#define     BASE_StartupDelayTimeShift 0
#define BASE_HeartbeatDelayBase                   2      // 2 Bits, Bit 7-6
#define     BASE_HeartbeatDelayBaseMask 0xC0
#define     BASE_HeartbeatDelayBaseShift 6
#define BASE_HeartbeatDelayTime                   2      // 14 Bits, Bit 13-0
#define     BASE_HeartbeatDelayTimeMask 0x3FFF
#define     BASE_HeartbeatDelayTimeShift 0
#define BASE_Timezone                             4      // 5 Bits, Bit 7-3
#define     BASE_TimezoneMask 0xF8
#define     BASE_TimezoneShift 3
#define BASE_CombinedTimeDate                     4      // 1 Bit, Bit 2
#define     BASE_CombinedTimeDateMask 0x04
#define     BASE_CombinedTimeDateShift 2
#define BASE_SummertimeAll                        4      // 2 Bits, Bit 1-0
#define     BASE_SummertimeAllMask 0x03
#define     BASE_SummertimeAllShift 0
#define BASE_SummertimeDE                         4      // 2 Bits, Bit 1-0
#define     BASE_SummertimeDEMask 0x03
#define     BASE_SummertimeDEShift 0
#define BASE_SummertimeWorld                      4      // 2 Bits, Bit 1-0
#define     BASE_SummertimeWorldMask 0x03
#define     BASE_SummertimeWorldShift 0
#define BASE_SummertimeKO                         4      // 2 Bits, Bit 1-0
#define     BASE_SummertimeKOMask 0x03
#define     BASE_SummertimeKOShift 0
#define BASE_TimezoneCustom                       5      // char*, 63 Byte
#define     BASE_TimezoneCustomLength 63
#define BASE_Latitude                            69      // float (4 Byte)
#define BASE_Longitude                           73      // float (4 Byte)
#define BASE_Diagnose                            78      // 1 Bit, Bit 7
#define     BASE_DiagnoseMask 0x80
#define     BASE_DiagnoseShift 7
#define BASE_Watchdog                            78      // 1 Bit, Bit 6
#define     BASE_WatchdogMask 0x40
#define     BASE_WatchdogShift 6
#define BASE_ReadTimeDate                        78      // 1 Bit, Bit 5
#define     BASE_ReadTimeDateMask 0x20
#define     BASE_ReadTimeDateShift 5
#define BASE_HeartbeatExtended                   78      // 1 Bit, Bit 4
#define     BASE_HeartbeatExtendedMask 0x10
#define     BASE_HeartbeatExtendedShift 4
#define BASE_InternalTime                        78      // 1 Bit, Bit 3
#define     BASE_InternalTimeMask 0x08
#define     BASE_InternalTimeShift 3
#define BASE_ManualSave                          78      // 3 Bits, Bit 2-0
#define     BASE_ManualSaveMask 0x07
#define     BASE_ManualSaveShift 0
#define BASE_PeriodicSave                        79      // 8 Bits, Bit 7-0
#define BASE_Info1LedFunc                        80      // 16 Bits, Bit 15-0
#define BASE_Info2LedFunc                        82      // 16 Bits, Bit 15-0
#define BASE_Info3LedFunc                        84      // 16 Bits, Bit 15-0
#define BASE_DefaultLedFunc                      86      // 1 Bit, Bit 7
#define     BASE_DefaultLedFuncMask 0x80
#define     BASE_DefaultLedFuncShift 7
#define BASE_Dummy                               109      // uint8_t
#define BASE_ModuleEnabled_UCT                   110      // 1 Bit, Bit 6
#define     BASE_ModuleEnabled_UCTMask 0x40
#define     BASE_ModuleEnabled_UCTShift 6
#define BASE_ModuleEnabled_SWA                   110      // 1 Bit, Bit 5
#define     BASE_ModuleEnabled_SWAMask 0x20
#define     BASE_ModuleEnabled_SWAShift 5
#define BASE_ModuleEnabled_LOG                   110      // 1 Bit, Bit 4
#define     BASE_ModuleEnabled_LOGMask 0x10
#define     BASE_ModuleEnabled_LOGShift 4
#define BASE_ModuleEnabled_FCB                   110      // 1 Bit, Bit 3
#define     BASE_ModuleEnabled_FCBMask 0x08
#define     BASE_ModuleEnabled_FCBShift 3
#define BASE_ModuleEnabled_SAX                   110      // 1 Bit, Bit 2
#define     BASE_ModuleEnabled_SAXMask 0x04
#define     BASE_ModuleEnabled_SAXShift 2

// Zeitbasis
#define ParamBASE_StartupDelayBase                    ((knx.paramByte(BASE_StartupDelayBase) & BASE_StartupDelayBaseMask) >> BASE_StartupDelayBaseShift)
// Zeit
#define ParamBASE_StartupDelayTime                    (knx.paramWord(BASE_StartupDelayTime) & BASE_StartupDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamBASE_StartupDelayTimeMS                  (paramDelay(knx.paramWord(BASE_StartupDelayTime)))
// Zeitbasis
#define ParamBASE_HeartbeatDelayBase                  ((knx.paramByte(BASE_HeartbeatDelayBase) & BASE_HeartbeatDelayBaseMask) >> BASE_HeartbeatDelayBaseShift)
// Zeit
#define ParamBASE_HeartbeatDelayTime                  (knx.paramWord(BASE_HeartbeatDelayTime) & BASE_HeartbeatDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamBASE_HeartbeatDelayTimeMS                (paramDelay(knx.paramWord(BASE_HeartbeatDelayTime)))
// Zeitzone
#define ParamBASE_Timezone                            ((knx.paramByte(BASE_Timezone) & BASE_TimezoneMask) >> BASE_TimezoneShift)
// Empfangen über
#define ParamBASE_CombinedTimeDate                    ((bool)(knx.paramByte(BASE_CombinedTimeDate) & BASE_CombinedTimeDateMask))
// Sommerzeit ermitteln durch
#define ParamBASE_SummertimeAll                       (knx.paramByte(BASE_SummertimeAll) & BASE_SummertimeAllMask)
// Sommerzeit ermitteln durch
#define ParamBASE_SummertimeDE                        (knx.paramByte(BASE_SummertimeDE) & BASE_SummertimeDEMask)
// Sommerzeit ermitteln durch
#define ParamBASE_SummertimeWorld                     (knx.paramByte(BASE_SummertimeWorld) & BASE_SummertimeWorldMask)
// Sommerzeit ermitteln durch
#define ParamBASE_SummertimeKO                        (knx.paramByte(BASE_SummertimeKO) & BASE_SummertimeKOMask)
// POSIX TZ-String
#define ParamBASE_TimezoneCustom                      (knx.paramData(BASE_TimezoneCustom))
#define ParamBASE_TimezoneCustomStr                   (knx.paramString(BASE_TimezoneCustom, BASE_TimezoneCustomLength))
// Breitengrad
#define ParamBASE_Latitude                            (knx.paramFloat(BASE_Latitude, Float_Enc_IEEE754Single))
// Längengrad
#define ParamBASE_Longitude                           (knx.paramFloat(BASE_Longitude, Float_Enc_IEEE754Single))
// Diagnoseobjekt anzeigen
#define ParamBASE_Diagnose                            ((bool)(knx.paramByte(BASE_Diagnose) & BASE_DiagnoseMask))
// Watchdog aktivieren
#define ParamBASE_Watchdog                            ((bool)(knx.paramByte(BASE_Watchdog) & BASE_WatchdogMask))
// Bei Neustart vom Bus lesen
#define ParamBASE_ReadTimeDate                        ((bool)(knx.paramByte(BASE_ReadTimeDate) & BASE_ReadTimeDateMask))
// Erweitertes "In Betrieb"
#define ParamBASE_HeartbeatExtended                   ((bool)(knx.paramByte(BASE_HeartbeatExtended) & BASE_HeartbeatExtendedMask))
// InternalTime
#define ParamBASE_InternalTime                        ((bool)(knx.paramByte(BASE_InternalTime) & BASE_InternalTimeMask))
// Manuelles speichern
#define ParamBASE_ManualSave                          (knx.paramByte(BASE_ManualSave) & BASE_ManualSaveMask)
// Zyklisches speichern
#define ParamBASE_PeriodicSave                        (knx.paramByte(BASE_PeriodicSave))
// Info1
#define ParamBASE_Info1LedFunc                        (knx.paramWord(BASE_Info1LedFunc))
// Info2
#define ParamBASE_Info2LedFunc                        (knx.paramWord(BASE_Info2LedFunc))
// Info3
#define ParamBASE_Info3LedFunc                        (knx.paramWord(BASE_Info3LedFunc))
// 
#define ParamBASE_DefaultLedFunc                      ((bool)(knx.paramByte(BASE_DefaultLedFunc) & BASE_DefaultLedFuncMask))
// 
#define ParamBASE_Dummy                               (knx.paramByte(BASE_Dummy))
// UCT
#define ParamBASE_ModuleEnabled_UCT                   ((bool)(knx.paramByte(BASE_ModuleEnabled_UCT) & BASE_ModuleEnabled_UCTMask))
// SWA
#define ParamBASE_ModuleEnabled_SWA                   ((bool)(knx.paramByte(BASE_ModuleEnabled_SWA) & BASE_ModuleEnabled_SWAMask))
// LOG
#define ParamBASE_ModuleEnabled_LOG                   ((bool)(knx.paramByte(BASE_ModuleEnabled_LOG) & BASE_ModuleEnabled_LOGMask))
// FCB
#define ParamBASE_ModuleEnabled_FCB                   ((bool)(knx.paramByte(BASE_ModuleEnabled_FCB) & BASE_ModuleEnabled_FCBMask))
// SAX
#define ParamBASE_ModuleEnabled_SAX                   ((bool)(knx.paramByte(BASE_ModuleEnabled_SAX) & BASE_ModuleEnabled_SAXMask))

#define BASE_KoHeartbeat 1
#define BASE_KoTime 2
#define BASE_KoDate 3
#define BASE_KoDateTime 4
#define BASE_KoIsSummertime 5
#define BASE_KoManualSave 6
#define BASE_KoDiagnose 7

// In Betrieb
#define KoBASE_Heartbeat                           (knx.getGroupObject(BASE_KoHeartbeat))
// Uhrzeit
#define KoBASE_Time                                (knx.getGroupObject(BASE_KoTime))
// Datum
#define KoBASE_Date                                (knx.getGroupObject(BASE_KoDate))
// Uhrzeit/Datum
#define KoBASE_DateTime                            (knx.getGroupObject(BASE_KoDateTime))
// Sommerzeit aktiv
#define KoBASE_IsSummertime                        (knx.getGroupObject(BASE_KoIsSummertime))
// Speichern
#define KoBASE_ManualSave                          (knx.getGroupObject(BASE_KoManualSave))
// Diagnose
#define KoBASE_Diagnose                            (knx.getGroupObject(BASE_KoDiagnose))



#define SWA_VisibleChannels                     114      // uint8_t
#define SWA_HardwareVariant                     115      // 4 Bits, Bit 7-4
#define     SWA_HardwareVariantMask 0xF0
#define     SWA_HardwareVariantShift 4
#define SWA_TotalPowerSend                      116      // 1 Bit, Bit 7
#define     SWA_TotalPowerSendMask 0x80
#define     SWA_TotalPowerSendShift 7
#define SWA_TotalCurrentSend                    116      // 1 Bit, Bit 6
#define     SWA_TotalCurrentSendMask 0x40
#define     SWA_TotalCurrentSendShift 6
#define SWA_TotalPowerSendMinChangePercent      117      // uint8_t
#define SWA_TotalPowerSendMinChangeAbsolute     118      // uint16_t
#define SWA_TotalPowerSendCyclicBase            120      // 2 Bits, Bit 7-6
#define     SWA_TotalPowerSendCyclicBaseMask 0xC0
#define     SWA_TotalPowerSendCyclicBaseShift 6
#define SWA_TotalPowerSendCyclicTime            120      // 14 Bits, Bit 13-0
#define     SWA_TotalPowerSendCyclicTimeMask 0x3FFF
#define     SWA_TotalPowerSendCyclicTimeShift 0
#define SWA_TotalCurrentSendMinChangePercent    122      // uint8_t
#define SWA_TotalCurrentSendMinChangeAbsolute   123      // uint16_t
#define SWA_TotalCurrentSendCyclicBase          125      // 2 Bits, Bit 7-6
#define     SWA_TotalCurrentSendCyclicBaseMask 0xC0
#define     SWA_TotalCurrentSendCyclicBaseShift 6
#define SWA_TotalCurrentSendCyclicTime          125      // 14 Bits, Bit 13-0
#define     SWA_TotalCurrentSendCyclicTimeMask 0x3FFF
#define     SWA_TotalCurrentSendCyclicTimeShift 0
#define SWA_FrontControlInput                   131      // 1 Bit, Bit 7
#define     SWA_FrontControlInputMask 0x80
#define     SWA_FrontControlInputShift 7
#define SWA_FrontControlOutput                  131      // 1 Bit, Bit 6
#define     SWA_FrontControlOutputMask 0x40
#define     SWA_FrontControlOutputShift 6

// Verfügbare Kanäle
#define ParamSWA_VisibleChannels                     (knx.paramByte(SWA_VisibleChannels))
// Hardware-Variante
#define ParamSWA_HardwareVariant                     ((knx.paramByte(SWA_HardwareVariant) & SWA_HardwareVariantMask) >> SWA_HardwareVariantShift)
// Gesamtleistung senden
#define ParamSWA_TotalPowerSend                      ((bool)(knx.paramByte(SWA_TotalPowerSend) & SWA_TotalPowerSendMask))
// Gesamtstrom senden
#define ParamSWA_TotalCurrentSend                    ((bool)(knx.paramByte(SWA_TotalCurrentSend) & SWA_TotalCurrentSendMask))
// Mindeständerung relativ
#define ParamSWA_TotalPowerSendMinChangePercent      (knx.paramByte(SWA_TotalPowerSendMinChangePercent))
// Mindeständerung absolut
#define ParamSWA_TotalPowerSendMinChangeAbsolute     (knx.paramWord(SWA_TotalPowerSendMinChangeAbsolute))
// Zeitbasis
#define ParamSWA_TotalPowerSendCyclicBase            ((knx.paramByte(SWA_TotalPowerSendCyclicBase) & SWA_TotalPowerSendCyclicBaseMask) >> SWA_TotalPowerSendCyclicBaseShift)
// Zeit
#define ParamSWA_TotalPowerSendCyclicTime            (knx.paramWord(SWA_TotalPowerSendCyclicTime) & SWA_TotalPowerSendCyclicTimeMask)
// Zeit (in Millisekunden)
#define ParamSWA_TotalPowerSendCyclicTimeMS          (paramDelay(knx.paramWord(SWA_TotalPowerSendCyclicTime)))
// Mindeständerung relativ
#define ParamSWA_TotalCurrentSendMinChangePercent    (knx.paramByte(SWA_TotalCurrentSendMinChangePercent))
// Mindeständerung absolut
#define ParamSWA_TotalCurrentSendMinChangeAbsolute   (knx.paramWord(SWA_TotalCurrentSendMinChangeAbsolute))
// Zeitbasis
#define ParamSWA_TotalCurrentSendCyclicBase          ((knx.paramByte(SWA_TotalCurrentSendCyclicBase) & SWA_TotalCurrentSendCyclicBaseMask) >> SWA_TotalCurrentSendCyclicBaseShift)
// Zeit
#define ParamSWA_TotalCurrentSendCyclicTime          (knx.paramWord(SWA_TotalCurrentSendCyclicTime) & SWA_TotalCurrentSendCyclicTimeMask)
// Zeit (in Millisekunden)
#define ParamSWA_TotalCurrentSendCyclicTimeMS        (paramDelay(knx.paramWord(SWA_TotalCurrentSendCyclicTime)))
// Frontbedienung aktivieren
#define ParamSWA_FrontControlInput                   ((bool)(knx.paramByte(SWA_FrontControlInput) & SWA_FrontControlInputMask))
// LED-Ausgabe aktivieren
#define ParamSWA_FrontControlOutput                  ((bool)(knx.paramByte(SWA_FrontControlOutput) & SWA_FrontControlOutputMask))

#define SWA_KoCentralFunction 20
#define SWA_KoTotalPower 21
#define SWA_KoTotalCurrent 22

// Zentralfunktion
#define KoSWA_CentralFunction                     (knx.getGroupObject(SWA_KoCentralFunction))
// Gesamtleistung
#define KoSWA_TotalPower                          (knx.getGroupObject(SWA_KoTotalPower))
// Gesamtstrom
#define KoSWA_TotalCurrent                        (knx.getGroupObject(SWA_KoTotalCurrent))

#define SWA_ChannelCount 12

// Parameter per channel
#define SWA_ParamBlockOffset 133
#define SWA_ParamBlockSize 74
#define SWA_ParamCalcIndex(index) (index + SWA_ParamBlockOffset + _channelIndex * SWA_ParamBlockSize)

#define SWA_ChActive                             0      // 2 Bits, Bit 7-6
#define     SWA_ChActiveMask 0xC0
#define     SWA_ChActiveShift 6
#define SWA_ChSyncSwitch                         0      // 1 Bit, Bit 5
#define     SWA_ChSyncSwitchMask 0x20
#define     SWA_ChSyncSwitchShift 5
#define SWA_ChOperationMode                      0      // 1 Bit, Bit 4
#define     SWA_ChOperationModeMask 0x10
#define     SWA_ChOperationModeShift 4
#define SWA_ChCentralFunction                    0      // 1 Bit, Bit 3
#define     SWA_ChCentralFunctionMask 0x08
#define     SWA_ChCentralFunctionShift 3
#define SWA_ChStatusSend                         0      // 2 Bits, Bit 2-1
#define     SWA_ChStatusSendMask 0x06
#define     SWA_ChStatusSendShift 1
#define SWA_ChStatusInverted                     0      // 1 Bit, Bit 0
#define     SWA_ChStatusInvertedMask 0x01
#define     SWA_ChStatusInvertedShift 0
#define SWA_ChTurnOnDelayBase                    1      // 2 Bits, Bit 7-6
#define     SWA_ChTurnOnDelayBaseMask 0xC0
#define     SWA_ChTurnOnDelayBaseShift 6
#define SWA_ChTurnOnDelayTime                    1      // 14 Bits, Bit 13-0
#define     SWA_ChTurnOnDelayTimeMask 0x3FFF
#define     SWA_ChTurnOnDelayTimeShift 0
#define SWA_ChTurnOffDelayBase                   3      // 2 Bits, Bit 7-6
#define     SWA_ChTurnOffDelayBaseMask 0xC0
#define     SWA_ChTurnOffDelayBaseShift 6
#define SWA_ChTurnOffDelayTime                   3      // 14 Bits, Bit 13-0
#define     SWA_ChTurnOffDelayTimeMask 0x3FFF
#define     SWA_ChTurnOffDelayTimeShift 0
#define SWA_ChStatusCyclicBase                   5      // 2 Bits, Bit 7-6
#define     SWA_ChStatusCyclicBaseMask 0xC0
#define     SWA_ChStatusCyclicBaseShift 6
#define SWA_ChStatusCyclicTime                   5      // 14 Bits, Bit 13-0
#define     SWA_ChStatusCyclicTimeMask 0x3FFF
#define     SWA_ChStatusCyclicTimeShift 0
#define SWA_ChBehaviorLock                       7      // 2 Bits, Bit 7-6
#define     SWA_ChBehaviorLockMask 0xC0
#define     SWA_ChBehaviorLockShift 6
#define SWA_ChBehaviorUnlock                     7      // 3 Bits, Bit 5-3
#define     SWA_ChBehaviorUnlockMask 0x38
#define     SWA_ChBehaviorUnlockShift 3
#define SWA_ChBehaviorPowerLoss                  8      // 2 Bits, Bit 7-6
#define     SWA_ChBehaviorPowerLossMask 0xC0
#define     SWA_ChBehaviorPowerLossShift 6
#define SWA_ChBehaviorPowerRegain                8      // 2 Bits, Bit 5-4
#define     SWA_ChBehaviorPowerRegainMask 0x30
#define     SWA_ChBehaviorPowerRegainShift 4
#define SWA_ChStairLightActive                   9      // 1 Bit, Bit 7
#define     SWA_ChStairLightActiveMask 0x80
#define     SWA_ChStairLightActiveShift 7
#define SWA_ChScenesActive                       9      // 1 Bit, Bit 6
#define     SWA_ChScenesActiveMask 0x40
#define     SWA_ChScenesActiveShift 6
#define SWA_ChMeasureActive                      9      // 1 Bit, Bit 5
#define     SWA_ChMeasureActiveMask 0x20
#define     SWA_ChMeasureActiveShift 5
#define SWA_ChFuseMonitor                        9      // 1 Bit, Bit 4
#define     SWA_ChFuseMonitorMask 0x10
#define     SWA_ChFuseMonitorShift 4
#define SWA_ChSceneLearn                         9      // 1 Bit, Bit 0
#define     SWA_ChSceneLearnMask 0x01
#define     SWA_ChSceneLearnShift 0
#define SWA_ChStairTimeBase                     10      // 2 Bits, Bit 7-6
#define     SWA_ChStairTimeBaseMask 0xC0
#define     SWA_ChStairTimeBaseShift 6
#define SWA_ChStairTimeTime                     10      // 14 Bits, Bit 13-0
#define     SWA_ChStairTimeTimeMask 0x3FFF
#define     SWA_ChStairTimeTimeShift 0
#define SWA_ChStairRetrigger                    12      // 1 Bit, Bit 7
#define     SWA_ChStairRetriggerMask 0x80
#define     SWA_ChStairRetriggerShift 7
#define SWA_ChStairOff                          12      // 1 Bit, Bit 6
#define     SWA_ChStairOffMask 0x40
#define     SWA_ChStairOffShift 6
#define SWA_ChStairBlinkBase                    13      // 2 Bits, Bit 7-6
#define     SWA_ChStairBlinkBaseMask 0xC0
#define     SWA_ChStairBlinkBaseShift 6
#define SWA_ChStairBlinkTime                    13      // 14 Bits, Bit 13-0
#define     SWA_ChStairBlinkTimeMask 0x3FFF
#define     SWA_ChStairBlinkTimeShift 0
#define SWA_ChPowerSend                         15      // 1 Bit, Bit 7
#define     SWA_ChPowerSendMask 0x80
#define     SWA_ChPowerSendShift 7
#define SWA_ChCurrentSend                       15      // 1 Bit, Bit 6
#define     SWA_ChCurrentSendMask 0x40
#define     SWA_ChCurrentSendShift 6
#define SWA_ChVoltageSend                       15      // 1 Bit, Bit 5
#define     SWA_ChVoltageSendMask 0x20
#define     SWA_ChVoltageSendShift 5
#define SWA_ChPowerSendMinChangePercent         16      // uint8_t
#define SWA_ChPowerSendMinChangeAbsolute        17      // uint16_t
#define SWA_ChPowerSendCyclicBase               19      // 2 Bits, Bit 7-6
#define     SWA_ChPowerSendCyclicBaseMask 0xC0
#define     SWA_ChPowerSendCyclicBaseShift 6
#define SWA_ChPowerSendCyclicTime               19      // 14 Bits, Bit 13-0
#define     SWA_ChPowerSendCyclicTimeMask 0x3FFF
#define     SWA_ChPowerSendCyclicTimeShift 0
#define SWA_ChCurrentSendMinChangePercent       21      // uint8_t
#define SWA_ChCurrentSendMinChangeAbsolute      22      // uint16_t
#define SWA_ChCurrentSendCyclicBase             24      // 2 Bits, Bit 7-6
#define     SWA_ChCurrentSendCyclicBaseMask 0xC0
#define     SWA_ChCurrentSendCyclicBaseShift 6
#define SWA_ChCurrentSendCyclicTime             24      // 14 Bits, Bit 13-0
#define     SWA_ChCurrentSendCyclicTimeMask 0x3FFF
#define     SWA_ChCurrentSendCyclicTimeShift 0
#define SWA_ChVoltageSendMinChangePercent       26      // uint8_t
#define SWA_ChVoltageSendMinChangeAbsolute      27      // uint8_t
#define SWA_ChVoltageSendCyclicBase             28      // 2 Bits, Bit 7-6
#define     SWA_ChVoltageSendCyclicBaseMask 0xC0
#define     SWA_ChVoltageSendCyclicBaseShift 6
#define SWA_ChVoltageSendCyclicTime             28      // 14 Bits, Bit 13-0
#define     SWA_ChVoltageSendCyclicTimeMask 0x3FFF
#define     SWA_ChVoltageSendCyclicTimeShift 0
#define SWA_ChSceneAActive                      58      // 1 Bit, Bit 7
#define     SWA_ChSceneAActiveMask 0x80
#define     SWA_ChSceneAActiveShift 7
#define SWA_ChSceneABehavior                    58      // 2 Bits, Bit 6-5
#define     SWA_ChSceneABehaviorMask 0x60
#define     SWA_ChSceneABehaviorShift 5
#define SWA_ChSceneANumber                      59      // 8 Bits, Bit 7-0
#define SWA_ChSceneBActive                      60      // 1 Bit, Bit 7
#define     SWA_ChSceneBActiveMask 0x80
#define     SWA_ChSceneBActiveShift 7
#define SWA_ChSceneBBehavior                    60      // 2 Bits, Bit 6-5
#define     SWA_ChSceneBBehaviorMask 0x60
#define     SWA_ChSceneBBehaviorShift 5
#define SWA_ChSceneBNumber                      61      // 8 Bits, Bit 7-0
#define SWA_ChSceneCActive                      62      // 1 Bit, Bit 7
#define     SWA_ChSceneCActiveMask 0x80
#define     SWA_ChSceneCActiveShift 7
#define SWA_ChSceneCBehavior                    62      // 2 Bits, Bit 6-5
#define     SWA_ChSceneCBehaviorMask 0x60
#define     SWA_ChSceneCBehaviorShift 5
#define SWA_ChSceneCNumber                      63      // 8 Bits, Bit 7-0
#define SWA_ChSceneDActive                      64      // 1 Bit, Bit 7
#define     SWA_ChSceneDActiveMask 0x80
#define     SWA_ChSceneDActiveShift 7
#define SWA_ChSceneDBehavior                    64      // 2 Bits, Bit 6-5
#define     SWA_ChSceneDBehaviorMask 0x60
#define     SWA_ChSceneDBehaviorShift 5
#define SWA_ChSceneDNumber                      65      // 8 Bits, Bit 7-0
#define SWA_ChSceneEActive                      66      // 1 Bit, Bit 7
#define     SWA_ChSceneEActiveMask 0x80
#define     SWA_ChSceneEActiveShift 7
#define SWA_ChSceneEBehavior                    66      // 2 Bits, Bit 6-5
#define     SWA_ChSceneEBehaviorMask 0x60
#define     SWA_ChSceneEBehaviorShift 5
#define SWA_ChSceneENumber                      67      // 8 Bits, Bit 7-0
#define SWA_ChSceneFActive                      68      // 1 Bit, Bit 7
#define     SWA_ChSceneFActiveMask 0x80
#define     SWA_ChSceneFActiveShift 7
#define SWA_ChSceneFBehavior                    68      // 2 Bits, Bit 6-5
#define     SWA_ChSceneFBehaviorMask 0x60
#define     SWA_ChSceneFBehaviorShift 5
#define SWA_ChSceneFNumber                      69      // 8 Bits, Bit 7-0
#define SWA_ChSceneGActive                      70      // 1 Bit, Bit 7
#define     SWA_ChSceneGActiveMask 0x80
#define     SWA_ChSceneGActiveShift 7
#define SWA_ChSceneGBehavior                    70      // 2 Bits, Bit 6-5
#define     SWA_ChSceneGBehaviorMask 0x60
#define     SWA_ChSceneGBehaviorShift 5
#define SWA_ChSceneGNumber                      71      // 8 Bits, Bit 7-0
#define SWA_ChSceneHActive                      72      // 1 Bit, Bit 7
#define     SWA_ChSceneHActiveMask 0x80
#define     SWA_ChSceneHActiveShift 7
#define SWA_ChSceneHBehavior                    72      // 2 Bits, Bit 6-5
#define     SWA_ChSceneHBehaviorMask 0x60
#define     SWA_ChSceneHBehaviorShift 5
#define SWA_ChSceneHNumber                      73      // 8 Bits, Bit 7-0

// Kanalaktivität
#define ParamSWA_ChActive                            ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChActive)) & SWA_ChActiveMask) >> SWA_ChActiveShift)
// Synchron schalten
#define ParamSWA_ChSyncSwitch                        ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSyncSwitch)) & SWA_ChSyncSwitchMask))
// Betriebsmodus
#define ParamSWA_ChOperationMode                     ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChOperationMode)) & SWA_ChOperationModeMask))
// Zentralfunktion
#define ParamSWA_ChCentralFunction                   ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChCentralFunction)) & SWA_ChCentralFunctionMask))
// Status senden
#define ParamSWA_ChStatusSend                        ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChStatusSend)) & SWA_ChStatusSendMask) >> SWA_ChStatusSendShift)
// Zusätzlicher invertierter Status
#define ParamSWA_ChStatusInverted                    ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChStatusInverted)) & SWA_ChStatusInvertedMask))
// Zeitbasis
#define ParamSWA_ChTurnOnDelayBase                   ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChTurnOnDelayBase)) & SWA_ChTurnOnDelayBaseMask) >> SWA_ChTurnOnDelayBaseShift)
// Zeit
#define ParamSWA_ChTurnOnDelayTime                   (knx.paramWord(SWA_ParamCalcIndex(SWA_ChTurnOnDelayTime)) & SWA_ChTurnOnDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamSWA_ChTurnOnDelayTimeMS                 (paramDelay(knx.paramWord(SWA_ParamCalcIndex(SWA_ChTurnOnDelayTime))))
// Zeitbasis
#define ParamSWA_ChTurnOffDelayBase                  ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChTurnOffDelayBase)) & SWA_ChTurnOffDelayBaseMask) >> SWA_ChTurnOffDelayBaseShift)
// Zeit
#define ParamSWA_ChTurnOffDelayTime                  (knx.paramWord(SWA_ParamCalcIndex(SWA_ChTurnOffDelayTime)) & SWA_ChTurnOffDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamSWA_ChTurnOffDelayTimeMS                (paramDelay(knx.paramWord(SWA_ParamCalcIndex(SWA_ChTurnOffDelayTime))))
// Zeitbasis
#define ParamSWA_ChStatusCyclicBase                  ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChStatusCyclicBase)) & SWA_ChStatusCyclicBaseMask) >> SWA_ChStatusCyclicBaseShift)
// Zeit
#define ParamSWA_ChStatusCyclicTime                  (knx.paramWord(SWA_ParamCalcIndex(SWA_ChStatusCyclicTime)) & SWA_ChStatusCyclicTimeMask)
// Zeit (in Millisekunden)
#define ParamSWA_ChStatusCyclicTimeMS                (paramDelay(knx.paramWord(SWA_ParamCalcIndex(SWA_ChStatusCyclicTime))))
// bei Sperren
#define ParamSWA_ChBehaviorLock                      ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChBehaviorLock)) & SWA_ChBehaviorLockMask) >> SWA_ChBehaviorLockShift)
// bei Entsperren
#define ParamSWA_ChBehaviorUnlock                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChBehaviorUnlock)) & SWA_ChBehaviorUnlockMask) >> SWA_ChBehaviorUnlockShift)
// bei Busspannungsverlust
#define ParamSWA_ChBehaviorPowerLoss                 ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChBehaviorPowerLoss)) & SWA_ChBehaviorPowerLossMask) >> SWA_ChBehaviorPowerLossShift)
// bei Busspannungswiederkehr
#define ParamSWA_ChBehaviorPowerRegain               ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChBehaviorPowerRegain)) & SWA_ChBehaviorPowerRegainMask) >> SWA_ChBehaviorPowerRegainShift)
// Treppenlicht aktivieren
#define ParamSWA_ChStairLightActive                  ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChStairLightActive)) & SWA_ChStairLightActiveMask))
// Szenen aktivieren
#define ParamSWA_ChScenesActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChScenesActive)) & SWA_ChScenesActiveMask))
// Messungen aktivieren
#define ParamSWA_ChMeasureActive                     ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChMeasureActive)) & SWA_ChMeasureActiveMask))
// Vorsicherung überwachen
#define ParamSWA_ChFuseMonitor                       ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChFuseMonitor)) & SWA_ChFuseMonitorMask))
// Szene lernen
#define ParamSWA_ChSceneLearn                        ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneLearn)) & SWA_ChSceneLearnMask))
// Zeit für Treppenlicht
#define ParamSWA_ChStairTimeBase                     ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChStairTimeBase)) & SWA_ChStairTimeBaseMask) >> SWA_ChStairTimeBaseShift)
// Zeit für Treppenlicht
#define ParamSWA_ChStairTimeTime                     (knx.paramWord(SWA_ParamCalcIndex(SWA_ChStairTimeTime)) & SWA_ChStairTimeTimeMask)
// Zeit für Treppenlicht (in Millisekunden)
#define ParamSWA_ChStairTimeTimeMS                   (paramDelay(knx.paramWord(SWA_ParamCalcIndex(SWA_ChStairTimeTime))))
// Treppenlicht kann verlängert werden
#define ParamSWA_ChStairRetrigger                    ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChStairRetrigger)) & SWA_ChStairRetriggerMask))
// Treppenlicht kann ausgeschaltet werden
#define ParamSWA_ChStairOff                          ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChStairOff)) & SWA_ChStairOffMask))
// Treppenlicht blinkt im Rhythmus
#define ParamSWA_ChStairBlinkBase                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChStairBlinkBase)) & SWA_ChStairBlinkBaseMask) >> SWA_ChStairBlinkBaseShift)
// Treppenlicht blinkt im Rhythmus
#define ParamSWA_ChStairBlinkTime                    (knx.paramWord(SWA_ParamCalcIndex(SWA_ChStairBlinkTime)) & SWA_ChStairBlinkTimeMask)
// Treppenlicht blinkt im Rhythmus (in Millisekunden)
#define ParamSWA_ChStairBlinkTimeMS                  (paramDelay(knx.paramWord(SWA_ParamCalcIndex(SWA_ChStairBlinkTime))))
// Bei Änderung senden
#define ParamSWA_ChPowerSend                         ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChPowerSend)) & SWA_ChPowerSendMask))
// Bei Änderung senden
#define ParamSWA_ChCurrentSend                       ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChCurrentSend)) & SWA_ChCurrentSendMask))
// Bei Änderung senden
#define ParamSWA_ChVoltageSend                       ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChVoltageSend)) & SWA_ChVoltageSendMask))
// Mindeständerung relativ
#define ParamSWA_ChPowerSendMinChangePercent         (knx.paramByte(SWA_ParamCalcIndex(SWA_ChPowerSendMinChangePercent)))
// Mindeständerung absolut
#define ParamSWA_ChPowerSendMinChangeAbsolute        (knx.paramWord(SWA_ParamCalcIndex(SWA_ChPowerSendMinChangeAbsolute)))
// Zeitbasis
#define ParamSWA_ChPowerSendCyclicBase               ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChPowerSendCyclicBase)) & SWA_ChPowerSendCyclicBaseMask) >> SWA_ChPowerSendCyclicBaseShift)
// Zeit
#define ParamSWA_ChPowerSendCyclicTime               (knx.paramWord(SWA_ParamCalcIndex(SWA_ChPowerSendCyclicTime)) & SWA_ChPowerSendCyclicTimeMask)
// Zeit (in Millisekunden)
#define ParamSWA_ChPowerSendCyclicTimeMS             (paramDelay(knx.paramWord(SWA_ParamCalcIndex(SWA_ChPowerSendCyclicTime))))
// Mindeständerung relativ
#define ParamSWA_ChCurrentSendMinChangePercent       (knx.paramByte(SWA_ParamCalcIndex(SWA_ChCurrentSendMinChangePercent)))
// Mindeständerung absolut
#define ParamSWA_ChCurrentSendMinChangeAbsolute      (knx.paramWord(SWA_ParamCalcIndex(SWA_ChCurrentSendMinChangeAbsolute)))
// Zeitbasis
#define ParamSWA_ChCurrentSendCyclicBase             ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChCurrentSendCyclicBase)) & SWA_ChCurrentSendCyclicBaseMask) >> SWA_ChCurrentSendCyclicBaseShift)
// Zeit
#define ParamSWA_ChCurrentSendCyclicTime             (knx.paramWord(SWA_ParamCalcIndex(SWA_ChCurrentSendCyclicTime)) & SWA_ChCurrentSendCyclicTimeMask)
// Zeit (in Millisekunden)
#define ParamSWA_ChCurrentSendCyclicTimeMS           (paramDelay(knx.paramWord(SWA_ParamCalcIndex(SWA_ChCurrentSendCyclicTime))))
// Mindeständerung relativ
#define ParamSWA_ChVoltageSendMinChangePercent       (knx.paramByte(SWA_ParamCalcIndex(SWA_ChVoltageSendMinChangePercent)))
// Mindeständerung absolut
#define ParamSWA_ChVoltageSendMinChangeAbsolute      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChVoltageSendMinChangeAbsolute)))
// Zeitbasis
#define ParamSWA_ChVoltageSendCyclicBase             ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChVoltageSendCyclicBase)) & SWA_ChVoltageSendCyclicBaseMask) >> SWA_ChVoltageSendCyclicBaseShift)
// Zeit
#define ParamSWA_ChVoltageSendCyclicTime             (knx.paramWord(SWA_ParamCalcIndex(SWA_ChVoltageSendCyclicTime)) & SWA_ChVoltageSendCyclicTimeMask)
// Zeit (in Millisekunden)
#define ParamSWA_ChVoltageSendCyclicTimeMS           (paramDelay(knx.paramWord(SWA_ParamCalcIndex(SWA_ChVoltageSendCyclicTime))))
// Szene aktiv
#define ParamSWA_ChSceneAActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneAActive)) & SWA_ChSceneAActiveMask))
// Szene Verhalten
#define ParamSWA_ChSceneABehavior                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneABehavior)) & SWA_ChSceneABehaviorMask) >> SWA_ChSceneABehaviorShift)
// Szene Nummer
#define ParamSWA_ChSceneANumber                      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneANumber)))
// Szene aktiv
#define ParamSWA_ChSceneBActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneBActive)) & SWA_ChSceneBActiveMask))
// Szene Verhalten
#define ParamSWA_ChSceneBBehavior                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneBBehavior)) & SWA_ChSceneBBehaviorMask) >> SWA_ChSceneBBehaviorShift)
// Szene Nummer
#define ParamSWA_ChSceneBNumber                      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneBNumber)))
// Szene aktiv
#define ParamSWA_ChSceneCActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneCActive)) & SWA_ChSceneCActiveMask))
// Szene Verhalten
#define ParamSWA_ChSceneCBehavior                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneCBehavior)) & SWA_ChSceneCBehaviorMask) >> SWA_ChSceneCBehaviorShift)
// Szene Nummer
#define ParamSWA_ChSceneCNumber                      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneCNumber)))
// Szene aktiv
#define ParamSWA_ChSceneDActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneDActive)) & SWA_ChSceneDActiveMask))
// Szene Verhalten
#define ParamSWA_ChSceneDBehavior                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneDBehavior)) & SWA_ChSceneDBehaviorMask) >> SWA_ChSceneDBehaviorShift)
// Szene Nummer
#define ParamSWA_ChSceneDNumber                      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneDNumber)))
// Szene aktiv
#define ParamSWA_ChSceneEActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneEActive)) & SWA_ChSceneEActiveMask))
// Szene Verhalten
#define ParamSWA_ChSceneEBehavior                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneEBehavior)) & SWA_ChSceneEBehaviorMask) >> SWA_ChSceneEBehaviorShift)
// Szene Nummer
#define ParamSWA_ChSceneENumber                      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneENumber)))
// Szene aktiv
#define ParamSWA_ChSceneFActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneFActive)) & SWA_ChSceneFActiveMask))
// Szene Verhalten
#define ParamSWA_ChSceneFBehavior                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneFBehavior)) & SWA_ChSceneFBehaviorMask) >> SWA_ChSceneFBehaviorShift)
// Szene Nummer
#define ParamSWA_ChSceneFNumber                      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneFNumber)))
// Szene aktiv
#define ParamSWA_ChSceneGActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneGActive)) & SWA_ChSceneGActiveMask))
// Szene Verhalten
#define ParamSWA_ChSceneGBehavior                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneGBehavior)) & SWA_ChSceneGBehaviorMask) >> SWA_ChSceneGBehaviorShift)
// Szene Nummer
#define ParamSWA_ChSceneGNumber                      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneGNumber)))
// Szene aktiv
#define ParamSWA_ChSceneHActive                      ((bool)(knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneHActive)) & SWA_ChSceneHActiveMask))
// Szene Verhalten
#define ParamSWA_ChSceneHBehavior                    ((knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneHBehavior)) & SWA_ChSceneHBehaviorMask) >> SWA_ChSceneHBehaviorShift)
// Szene Nummer
#define ParamSWA_ChSceneHNumber                      (knx.paramByte(SWA_ParamCalcIndex(SWA_ChSceneHNumber)))

// deprecated
#define SWA_KoOffset 450

// Communication objects per channel (multiple occurrence)
#define SWA_KoBlockOffset 450
#define SWA_KoBlockSize 10

#define SWA_KoCalcNumber(index) (index + SWA_KoBlockOffset + _channelIndex * SWA_KoBlockSize)
#define SWA_KoCalcIndex(number) ((number >= SWA_KoCalcNumber(0) && number < SWA_KoCalcNumber(SWA_KoBlockSize)) ? (number - SWA_KoBlockOffset) % SWA_KoBlockSize : -1)
#define SWA_KoCalcChannel(number) ((number >= SWA_KoBlockOffset && number < SWA_KoBlockOffset + SWA_ChannelCount * SWA_KoBlockSize) ? (number - SWA_KoBlockOffset) / SWA_KoBlockSize : -1)

#define SWA_KoChSwitch 0
#define SWA_KoChStatus 1
#define SWA_KoChStatusInverted 2
#define SWA_KoChLock 3
#define SWA_KoChLockStatus 4
#define SWA_KoChScene 5
#define SWA_KoChPower 6
#define SWA_KoChCurrent 7
#define SWA_KoChVoltage 8
#define SWA_KoChFuseTripped 9

// Schalten
#define KoSWA_ChSwitch                            (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChSwitch)))
// Status
#define KoSWA_ChStatus                            (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChStatus)))
// Invertierter Status
#define KoSWA_ChStatusInverted                    (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChStatusInverted)))
// Sperren
#define KoSWA_ChLock                              (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChLock)))
// Sperren Status
#define KoSWA_ChLockStatus                        (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChLockStatus)))
// Szene
#define KoSWA_ChScene                             (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChScene)))
// Wirkleistung
#define KoSWA_ChPower                             (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChPower)))
// Strom
#define KoSWA_ChCurrent                           (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChCurrent)))
// Spannung
#define KoSWA_ChVoltage                           (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChVoltage)))
// Vorsicherung ausgelöst
#define KoSWA_ChFuseTripped                       (knx.getGroupObject(SWA_KoCalcNumber(SWA_KoChFuseTripped)))

#define LOG_VisibleChannels                     1021      // uint8_t
#define LOG_VacationKo                          1022      // 1 Bit, Bit 7
#define     LOG_VacationKoMask 0x80
#define     LOG_VacationKoShift 7
#define LOG_HolidayKo                           1022      // 1 Bit, Bit 6
#define     LOG_HolidayKoMask 0x40
#define     LOG_HolidayKoShift 6
#define LOG_VacationRead                        1022      // 1 Bit, Bit 5
#define     LOG_VacationReadMask 0x20
#define     LOG_VacationReadShift 5
#define LOG_HolidaySend                         1022      // 1 Bit, Bit 4
#define     LOG_HolidaySendMask 0x10
#define     LOG_HolidaySendShift 4
#define LOG_Neujahr                             1023      // 1 Bit, Bit 7
#define     LOG_NeujahrMask 0x80
#define     LOG_NeujahrShift 7
#define LOG_DreiKoenige                         1023      // 1 Bit, Bit 6
#define     LOG_DreiKoenigeMask 0x40
#define     LOG_DreiKoenigeShift 6
#define LOG_Weiberfastnacht                     1023      // 1 Bit, Bit 5
#define     LOG_WeiberfastnachtMask 0x20
#define     LOG_WeiberfastnachtShift 5
#define LOG_Rosenmontag                         1023      // 1 Bit, Bit 4
#define     LOG_RosenmontagMask 0x10
#define     LOG_RosenmontagShift 4
#define LOG_Fastnachtsdienstag                  1023      // 1 Bit, Bit 3
#define     LOG_FastnachtsdienstagMask 0x08
#define     LOG_FastnachtsdienstagShift 3
#define LOG_Aschermittwoch                      1023      // 1 Bit, Bit 2
#define     LOG_AschermittwochMask 0x04
#define     LOG_AschermittwochShift 2
#define LOG_Frauentag                           1023      // 1 Bit, Bit 1
#define     LOG_FrauentagMask 0x02
#define     LOG_FrauentagShift 1
#define LOG_Gruendonnerstag                     1023      // 1 Bit, Bit 0
#define     LOG_GruendonnerstagMask 0x01
#define     LOG_GruendonnerstagShift 0
#define LOG_Karfreitag                          1024      // 1 Bit, Bit 7
#define     LOG_KarfreitagMask 0x80
#define     LOG_KarfreitagShift 7
#define LOG_Ostersonntag                        1024      // 1 Bit, Bit 6
#define     LOG_OstersonntagMask 0x40
#define     LOG_OstersonntagShift 6
#define LOG_Ostermontag                         1024      // 1 Bit, Bit 5
#define     LOG_OstermontagMask 0x20
#define     LOG_OstermontagShift 5
#define LOG_TagDerArbeit                        1024      // 1 Bit, Bit 4
#define     LOG_TagDerArbeitMask 0x10
#define     LOG_TagDerArbeitShift 4
#define LOG_Himmelfahrt                         1024      // 1 Bit, Bit 3
#define     LOG_HimmelfahrtMask 0x08
#define     LOG_HimmelfahrtShift 3
#define LOG_Pfingstsonntag                      1024      // 1 Bit, Bit 2
#define     LOG_PfingstsonntagMask 0x04
#define     LOG_PfingstsonntagShift 2
#define LOG_Pfingstmontag                       1024      // 1 Bit, Bit 1
#define     LOG_PfingstmontagMask 0x02
#define     LOG_PfingstmontagShift 1
#define LOG_Fronleichnam                        1024      // 1 Bit, Bit 0
#define     LOG_FronleichnamMask 0x01
#define     LOG_FronleichnamShift 0
#define LOG_Friedensfest                        1025      // 1 Bit, Bit 7
#define     LOG_FriedensfestMask 0x80
#define     LOG_FriedensfestShift 7
#define LOG_MariaHimmelfahrt                    1025      // 1 Bit, Bit 6
#define     LOG_MariaHimmelfahrtMask 0x40
#define     LOG_MariaHimmelfahrtShift 6
#define LOG_DeutscheEinheit                     1025      // 1 Bit, Bit 5
#define     LOG_DeutscheEinheitMask 0x20
#define     LOG_DeutscheEinheitShift 5
#define LOG_Reformationstag                     1025      // 1 Bit, Bit 4
#define     LOG_ReformationstagMask 0x10
#define     LOG_ReformationstagShift 4
#define LOG_Allerheiligen                       1025      // 1 Bit, Bit 3
#define     LOG_AllerheiligenMask 0x08
#define     LOG_AllerheiligenShift 3
#define LOG_BussBettag                          1025      // 1 Bit, Bit 2
#define     LOG_BussBettagMask 0x04
#define     LOG_BussBettagShift 2
#define LOG_Advent1                             1025      // 1 Bit, Bit 1
#define     LOG_Advent1Mask 0x02
#define     LOG_Advent1Shift 1
#define LOG_Advent2                             1025      // 1 Bit, Bit 0
#define     LOG_Advent2Mask 0x01
#define     LOG_Advent2Shift 0
#define LOG_Advent3                             1026      // 1 Bit, Bit 7
#define     LOG_Advent3Mask 0x80
#define     LOG_Advent3Shift 7
#define LOG_Advent4                             1026      // 1 Bit, Bit 6
#define     LOG_Advent4Mask 0x40
#define     LOG_Advent4Shift 6
#define LOG_Heiligabend                         1026      // 1 Bit, Bit 5
#define     LOG_HeiligabendMask 0x20
#define     LOG_HeiligabendShift 5
#define LOG_Weihnachtstag1                      1026      // 1 Bit, Bit 4
#define     LOG_Weihnachtstag1Mask 0x10
#define     LOG_Weihnachtstag1Shift 4
#define LOG_Weihnachtstag2                      1026      // 1 Bit, Bit 3
#define     LOG_Weihnachtstag2Mask 0x08
#define     LOG_Weihnachtstag2Shift 3
#define LOG_Silvester                           1026      // 1 Bit, Bit 2
#define     LOG_SilvesterMask 0x04
#define     LOG_SilvesterShift 2
#define LOG_Nationalfeiertag                    1026      // 1 Bit, Bit 1
#define     LOG_NationalfeiertagMask 0x02
#define     LOG_NationalfeiertagShift 1
#define LOG_MariaEmpfaengnis                    1026      // 1 Bit, Bit 0
#define     LOG_MariaEmpfaengnisMask 0x01
#define     LOG_MariaEmpfaengnisShift 0
#define LOG_NationalfeiertagSchweiz             1027      // 1 Bit, Bit 7
#define     LOG_NationalfeiertagSchweizMask 0x80
#define     LOG_NationalfeiertagSchweizShift 7
#define LOG_Totensonntag                        1027      // 1 Bit, Bit 6
#define     LOG_TotensonntagMask 0x40
#define     LOG_TotensonntagShift 6
#define LOG_Weltkindertag                       1027      // 1 Bit, Bit 5
#define     LOG_WeltkindertagMask 0x20
#define     LOG_WeltkindertagShift 5
#define LOG_UserFormula1                        1028      // char*, 99 Byte
#define     LOG_UserFormula1Length 99
#define LOG_UserFormula1Active                  1127      // 1 Bit, Bit 7
#define     LOG_UserFormula1ActiveMask 0x80
#define     LOG_UserFormula1ActiveShift 7
#define LOG_UserFormula2                        1128      // char*, 99 Byte
#define     LOG_UserFormula2Length 99
#define LOG_UserFormula2Active                  1227      // 1 Bit, Bit 7
#define     LOG_UserFormula2ActiveMask 0x80
#define     LOG_UserFormula2ActiveShift 7
#define LOG_UserFormula3                        1228      // char*, 99 Byte
#define     LOG_UserFormula3Length 99
#define LOG_UserFormula3Active                  1327      // 1 Bit, Bit 7
#define     LOG_UserFormula3ActiveMask 0x80
#define     LOG_UserFormula3ActiveShift 7
#define LOG_UserFormula4                        1328      // char*, 99 Byte
#define     LOG_UserFormula4Length 99
#define LOG_UserFormula4Active                  1427      // 1 Bit, Bit 7
#define     LOG_UserFormula4ActiveMask 0x80
#define     LOG_UserFormula4ActiveShift 7
#define LOG_UserFormula5                        1428      // char*, 99 Byte
#define     LOG_UserFormula5Length 99
#define LOG_UserFormula5Active                  1527      // 1 Bit, Bit 7
#define     LOG_UserFormula5ActiveMask 0x80
#define     LOG_UserFormula5ActiveShift 7
#define LOG_UserFormula6                        1528      // char*, 99 Byte
#define     LOG_UserFormula6Length 99
#define LOG_UserFormula6Active                  1627      // 1 Bit, Bit 7
#define     LOG_UserFormula6ActiveMask 0x80
#define     LOG_UserFormula6ActiveShift 7
#define LOG_UserFormula7                        1628      // char*, 99 Byte
#define     LOG_UserFormula7Length 99
#define LOG_UserFormula7Active                  1727      // 1 Bit, Bit 7
#define     LOG_UserFormula7ActiveMask 0x80
#define     LOG_UserFormula7ActiveShift 7
#define LOG_UserFormula8                        1728      // char*, 99 Byte
#define     LOG_UserFormula8Length 99
#define LOG_UserFormula8Active                  1827      // 1 Bit, Bit 7
#define     LOG_UserFormula8ActiveMask 0x80
#define     LOG_UserFormula8ActiveShift 7
#define LOG_UserFormula9                        1828      // char*, 99 Byte
#define     LOG_UserFormula9Length 99
#define LOG_UserFormula9Active                  1927      // 1 Bit, Bit 7
#define     LOG_UserFormula9ActiveMask 0x80
#define     LOG_UserFormula9ActiveShift 7
#define LOG_UserFormula10                       1928      // char*, 99 Byte
#define     LOG_UserFormula10Length 99
#define LOG_UserFormula10Active                 2027      // 1 Bit, Bit 7
#define     LOG_UserFormula10ActiveMask 0x80
#define     LOG_UserFormula10ActiveShift 7
#define LOG_UserFormula11                       2028      // char*, 99 Byte
#define     LOG_UserFormula11Length 99
#define LOG_UserFormula11Active                 2127      // 1 Bit, Bit 7
#define     LOG_UserFormula11ActiveMask 0x80
#define     LOG_UserFormula11ActiveShift 7
#define LOG_UserFormula12                       2128      // char*, 99 Byte
#define     LOG_UserFormula12Length 99
#define LOG_UserFormula12Active                 2227      // 1 Bit, Bit 7
#define     LOG_UserFormula12ActiveMask 0x80
#define     LOG_UserFormula12ActiveShift 7
#define LOG_UserFormula13                       2228      // char*, 99 Byte
#define     LOG_UserFormula13Length 99
#define LOG_UserFormula13Active                 2327      // 1 Bit, Bit 7
#define     LOG_UserFormula13ActiveMask 0x80
#define     LOG_UserFormula13ActiveShift 7
#define LOG_UserFormula14                       2328      // char*, 99 Byte
#define     LOG_UserFormula14Length 99
#define LOG_UserFormula14Active                 2427      // 1 Bit, Bit 7
#define     LOG_UserFormula14ActiveMask 0x80
#define     LOG_UserFormula14ActiveShift 7
#define LOG_UserFormula15                       2428      // char*, 99 Byte
#define     LOG_UserFormula15Length 99
#define LOG_UserFormula15Active                 2527      // 1 Bit, Bit 7
#define     LOG_UserFormula15ActiveMask 0x80
#define     LOG_UserFormula15ActiveShift 7
#define LOG_UserFormula16                       2528      // char*, 99 Byte
#define     LOG_UserFormula16Length 99
#define LOG_UserFormula16Active                 2627      // 1 Bit, Bit 7
#define     LOG_UserFormula16ActiveMask 0x80
#define     LOG_UserFormula16ActiveShift 7
#define LOG_UserFormula17                       2628      // char*, 99 Byte
#define     LOG_UserFormula17Length 99
#define LOG_UserFormula17Active                 2727      // 1 Bit, Bit 7
#define     LOG_UserFormula17ActiveMask 0x80
#define     LOG_UserFormula17ActiveShift 7
#define LOG_UserFormula18                       2728      // char*, 99 Byte
#define     LOG_UserFormula18Length 99
#define LOG_UserFormula18Active                 2827      // 1 Bit, Bit 7
#define     LOG_UserFormula18ActiveMask 0x80
#define     LOG_UserFormula18ActiveShift 7
#define LOG_UserFormula19                       2828      // char*, 99 Byte
#define     LOG_UserFormula19Length 99
#define LOG_UserFormula19Active                 2927      // 1 Bit, Bit 7
#define     LOG_UserFormula19ActiveMask 0x80
#define     LOG_UserFormula19ActiveShift 7
#define LOG_UserFormula20                       2928      // char*, 99 Byte
#define     LOG_UserFormula20Length 99
#define LOG_UserFormula20Active                 3027      // 1 Bit, Bit 7
#define     LOG_UserFormula20ActiveMask 0x80
#define     LOG_UserFormula20ActiveShift 7
#define LOG_UserFormula21                       3028      // char*, 99 Byte
#define     LOG_UserFormula21Length 99
#define LOG_UserFormula21Active                 3127      // 1 Bit, Bit 7
#define     LOG_UserFormula21ActiveMask 0x80
#define     LOG_UserFormula21ActiveShift 7
#define LOG_UserFormula22                       3128      // char*, 99 Byte
#define     LOG_UserFormula22Length 99
#define LOG_UserFormula22Active                 3227      // 1 Bit, Bit 7
#define     LOG_UserFormula22ActiveMask 0x80
#define     LOG_UserFormula22ActiveShift 7
#define LOG_UserFormula23                       3228      // char*, 99 Byte
#define     LOG_UserFormula23Length 99
#define LOG_UserFormula23Active                 3327      // 1 Bit, Bit 7
#define     LOG_UserFormula23ActiveMask 0x80
#define     LOG_UserFormula23ActiveShift 7
#define LOG_UserFormula24                       3328      // char*, 99 Byte
#define     LOG_UserFormula24Length 99
#define LOG_UserFormula24Active                 3427      // 1 Bit, Bit 7
#define     LOG_UserFormula24ActiveMask 0x80
#define     LOG_UserFormula24ActiveShift 7
#define LOG_UserFormula25                       3428      // char*, 99 Byte
#define     LOG_UserFormula25Length 99
#define LOG_UserFormula25Active                 3527      // 1 Bit, Bit 7
#define     LOG_UserFormula25ActiveMask 0x80
#define     LOG_UserFormula25ActiveShift 7
#define LOG_UserFormula26                       3528      // char*, 99 Byte
#define     LOG_UserFormula26Length 99
#define LOG_UserFormula26Active                 3627      // 1 Bit, Bit 7
#define     LOG_UserFormula26ActiveMask 0x80
#define     LOG_UserFormula26ActiveShift 7
#define LOG_UserFormula27                       3628      // char*, 99 Byte
#define     LOG_UserFormula27Length 99
#define LOG_UserFormula27Active                 3727      // 1 Bit, Bit 7
#define     LOG_UserFormula27ActiveMask 0x80
#define     LOG_UserFormula27ActiveShift 7
#define LOG_UserFormula28                       3728      // char*, 99 Byte
#define     LOG_UserFormula28Length 99
#define LOG_UserFormula28Active                 3827      // 1 Bit, Bit 7
#define     LOG_UserFormula28ActiveMask 0x80
#define     LOG_UserFormula28ActiveShift 7
#define LOG_UserFormula29                       3828      // char*, 99 Byte
#define     LOG_UserFormula29Length 99
#define LOG_UserFormula29Active                 3927      // 1 Bit, Bit 7
#define     LOG_UserFormula29ActiveMask 0x80
#define     LOG_UserFormula29ActiveShift 7
#define LOG_UserFormula30                       3928      // char*, 99 Byte
#define     LOG_UserFormula30Length 99
#define LOG_UserFormula30Active                 4027      // 1 Bit, Bit 7
#define     LOG_UserFormula30ActiveMask 0x80
#define     LOG_UserFormula30ActiveShift 7

// Verfügbare Kanäle
#define ParamLOG_VisibleChannels                     (knx.paramByte(LOG_VisibleChannels))
// Urlaubsbehandlung aktivieren?
#define ParamLOG_VacationKo                          ((bool)(knx.paramByte(LOG_VacationKo) & LOG_VacationKoMask))
// Feiertage auf dem Bus verfügbar machen?
#define ParamLOG_HolidayKo                           ((bool)(knx.paramByte(LOG_HolidayKo) & LOG_HolidayKoMask))
// Nach Neustart Urlaubsinfo lesen?
#define ParamLOG_VacationRead                        ((bool)(knx.paramByte(LOG_VacationRead) & LOG_VacationReadMask))
// Nach Neuberechnung Feiertagsinfo senden?
#define ParamLOG_HolidaySend                         ((bool)(knx.paramByte(LOG_HolidaySend) & LOG_HolidaySendMask))
// 1. Neujahr
#define ParamLOG_Neujahr                             ((bool)(knx.paramByte(LOG_Neujahr) & LOG_NeujahrMask))
// 2. Heilige Drei Könige
#define ParamLOG_DreiKoenige                         ((bool)(knx.paramByte(LOG_DreiKoenige) & LOG_DreiKoenigeMask))
// 3. Weiberfastnacht
#define ParamLOG_Weiberfastnacht                     ((bool)(knx.paramByte(LOG_Weiberfastnacht) & LOG_WeiberfastnachtMask))
// 4. Rosenmontag
#define ParamLOG_Rosenmontag                         ((bool)(knx.paramByte(LOG_Rosenmontag) & LOG_RosenmontagMask))
// 5. Fastnachtsdienstag
#define ParamLOG_Fastnachtsdienstag                  ((bool)(knx.paramByte(LOG_Fastnachtsdienstag) & LOG_FastnachtsdienstagMask))
// 6. Aschermittwoch
#define ParamLOG_Aschermittwoch                      ((bool)(knx.paramByte(LOG_Aschermittwoch) & LOG_AschermittwochMask))
// 7. Frauentag
#define ParamLOG_Frauentag                           ((bool)(knx.paramByte(LOG_Frauentag) & LOG_FrauentagMask))
// 8. Gründonnerstag
#define ParamLOG_Gruendonnerstag                     ((bool)(knx.paramByte(LOG_Gruendonnerstag) & LOG_GruendonnerstagMask))
// 9. Karfreitag
#define ParamLOG_Karfreitag                          ((bool)(knx.paramByte(LOG_Karfreitag) & LOG_KarfreitagMask))
// 10. Ostersonntag
#define ParamLOG_Ostersonntag                        ((bool)(knx.paramByte(LOG_Ostersonntag) & LOG_OstersonntagMask))
// 11. Ostermontag
#define ParamLOG_Ostermontag                         ((bool)(knx.paramByte(LOG_Ostermontag) & LOG_OstermontagMask))
// 12. Tag der Arbeit
#define ParamLOG_TagDerArbeit                        ((bool)(knx.paramByte(LOG_TagDerArbeit) & LOG_TagDerArbeitMask))
// 13. Christi Himmelfahrt
#define ParamLOG_Himmelfahrt                         ((bool)(knx.paramByte(LOG_Himmelfahrt) & LOG_HimmelfahrtMask))
// 14. Pfingstsonntag
#define ParamLOG_Pfingstsonntag                      ((bool)(knx.paramByte(LOG_Pfingstsonntag) & LOG_PfingstsonntagMask))
// 15. Pfingstmontag
#define ParamLOG_Pfingstmontag                       ((bool)(knx.paramByte(LOG_Pfingstmontag) & LOG_PfingstmontagMask))
// 16. Fronleichnam
#define ParamLOG_Fronleichnam                        ((bool)(knx.paramByte(LOG_Fronleichnam) & LOG_FronleichnamMask))
// 17. Hohes Friedensfest
#define ParamLOG_Friedensfest                        ((bool)(knx.paramByte(LOG_Friedensfest) & LOG_FriedensfestMask))
// 18. Mariä Himmelfahrt
#define ParamLOG_MariaHimmelfahrt                    ((bool)(knx.paramByte(LOG_MariaHimmelfahrt) & LOG_MariaHimmelfahrtMask))
// 19. Tag der Deutschen Einheit
#define ParamLOG_DeutscheEinheit                     ((bool)(knx.paramByte(LOG_DeutscheEinheit) & LOG_DeutscheEinheitMask))
// 20. Reformationstag
#define ParamLOG_Reformationstag                     ((bool)(knx.paramByte(LOG_Reformationstag) & LOG_ReformationstagMask))
// 21. Allerheiligen
#define ParamLOG_Allerheiligen                       ((bool)(knx.paramByte(LOG_Allerheiligen) & LOG_AllerheiligenMask))
// 22. Buß- und Bettag
#define ParamLOG_BussBettag                          ((bool)(knx.paramByte(LOG_BussBettag) & LOG_BussBettagMask))
// 23. Erster Advent
#define ParamLOG_Advent1                             ((bool)(knx.paramByte(LOG_Advent1) & LOG_Advent1Mask))
// 24. Zweiter Advent
#define ParamLOG_Advent2                             ((bool)(knx.paramByte(LOG_Advent2) & LOG_Advent2Mask))
// 25. Dritter Advent
#define ParamLOG_Advent3                             ((bool)(knx.paramByte(LOG_Advent3) & LOG_Advent3Mask))
// 26. Vierter Advent
#define ParamLOG_Advent4                             ((bool)(knx.paramByte(LOG_Advent4) & LOG_Advent4Mask))
// 27. Heiligabend
#define ParamLOG_Heiligabend                         ((bool)(knx.paramByte(LOG_Heiligabend) & LOG_HeiligabendMask))
// 28. Erster Weihnachtstag
#define ParamLOG_Weihnachtstag1                      ((bool)(knx.paramByte(LOG_Weihnachtstag1) & LOG_Weihnachtstag1Mask))
// 29. Zweiter Weihnachtstag
#define ParamLOG_Weihnachtstag2                      ((bool)(knx.paramByte(LOG_Weihnachtstag2) & LOG_Weihnachtstag2Mask))
// 30. Silvester
#define ParamLOG_Silvester                           ((bool)(knx.paramByte(LOG_Silvester) & LOG_SilvesterMask))
// 31. Nationalfeiertag (AT)
#define ParamLOG_Nationalfeiertag                    ((bool)(knx.paramByte(LOG_Nationalfeiertag) & LOG_NationalfeiertagMask))
// 32. Maria Empfängnis (AT)
#define ParamLOG_MariaEmpfaengnis                    ((bool)(knx.paramByte(LOG_MariaEmpfaengnis) & LOG_MariaEmpfaengnisMask))
// 33. Nationalfeiertag (CH)
#define ParamLOG_NationalfeiertagSchweiz             ((bool)(knx.paramByte(LOG_NationalfeiertagSchweiz) & LOG_NationalfeiertagSchweizMask))
// 34. Totensonntag
#define ParamLOG_Totensonntag                        ((bool)(knx.paramByte(LOG_Totensonntag) & LOG_TotensonntagMask))
// 35. Weltkindertag
#define ParamLOG_Weltkindertag                       ((bool)(knx.paramByte(LOG_Weltkindertag) & LOG_WeltkindertagMask))
// Formeldefinition
#define ParamLOG_UserFormula1                        (knx.paramData(LOG_UserFormula1))
#define ParamLOG_UserFormula1Str                     (knx.paramString(LOG_UserFormula1, LOG_UserFormula1Length))
// Benutzerformel 1 aktiv
#define ParamLOG_UserFormula1Active                  ((bool)(knx.paramByte(LOG_UserFormula1Active) & LOG_UserFormula1ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula2                        (knx.paramData(LOG_UserFormula2))
#define ParamLOG_UserFormula2Str                     (knx.paramString(LOG_UserFormula2, LOG_UserFormula2Length))
// Benutzerformel 2 aktiv
#define ParamLOG_UserFormula2Active                  ((bool)(knx.paramByte(LOG_UserFormula2Active) & LOG_UserFormula2ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula3                        (knx.paramData(LOG_UserFormula3))
#define ParamLOG_UserFormula3Str                     (knx.paramString(LOG_UserFormula3, LOG_UserFormula3Length))
// Benutzerformel 3 aktiv
#define ParamLOG_UserFormula3Active                  ((bool)(knx.paramByte(LOG_UserFormula3Active) & LOG_UserFormula3ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula4                        (knx.paramData(LOG_UserFormula4))
#define ParamLOG_UserFormula4Str                     (knx.paramString(LOG_UserFormula4, LOG_UserFormula4Length))
// Benutzerformel 4 aktiv
#define ParamLOG_UserFormula4Active                  ((bool)(knx.paramByte(LOG_UserFormula4Active) & LOG_UserFormula4ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula5                        (knx.paramData(LOG_UserFormula5))
#define ParamLOG_UserFormula5Str                     (knx.paramString(LOG_UserFormula5, LOG_UserFormula5Length))
// Benutzerformel 5 aktiv
#define ParamLOG_UserFormula5Active                  ((bool)(knx.paramByte(LOG_UserFormula5Active) & LOG_UserFormula5ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula6                        (knx.paramData(LOG_UserFormula6))
#define ParamLOG_UserFormula6Str                     (knx.paramString(LOG_UserFormula6, LOG_UserFormula6Length))
// Benutzerformel 6 aktiv
#define ParamLOG_UserFormula6Active                  ((bool)(knx.paramByte(LOG_UserFormula6Active) & LOG_UserFormula6ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula7                        (knx.paramData(LOG_UserFormula7))
#define ParamLOG_UserFormula7Str                     (knx.paramString(LOG_UserFormula7, LOG_UserFormula7Length))
// Benutzerformel 7 aktiv
#define ParamLOG_UserFormula7Active                  ((bool)(knx.paramByte(LOG_UserFormula7Active) & LOG_UserFormula7ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula8                        (knx.paramData(LOG_UserFormula8))
#define ParamLOG_UserFormula8Str                     (knx.paramString(LOG_UserFormula8, LOG_UserFormula8Length))
// Benutzerformel 8 aktiv
#define ParamLOG_UserFormula8Active                  ((bool)(knx.paramByte(LOG_UserFormula8Active) & LOG_UserFormula8ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula9                        (knx.paramData(LOG_UserFormula9))
#define ParamLOG_UserFormula9Str                     (knx.paramString(LOG_UserFormula9, LOG_UserFormula9Length))
// Benutzerformel 9 aktiv
#define ParamLOG_UserFormula9Active                  ((bool)(knx.paramByte(LOG_UserFormula9Active) & LOG_UserFormula9ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula10                       (knx.paramData(LOG_UserFormula10))
#define ParamLOG_UserFormula10Str                    (knx.paramString(LOG_UserFormula10, LOG_UserFormula10Length))
// Benutzerformel 10 aktiv
#define ParamLOG_UserFormula10Active                 ((bool)(knx.paramByte(LOG_UserFormula10Active) & LOG_UserFormula10ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula11                       (knx.paramData(LOG_UserFormula11))
#define ParamLOG_UserFormula11Str                    (knx.paramString(LOG_UserFormula11, LOG_UserFormula11Length))
// Benutzerformel 11 aktiv
#define ParamLOG_UserFormula11Active                 ((bool)(knx.paramByte(LOG_UserFormula11Active) & LOG_UserFormula11ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula12                       (knx.paramData(LOG_UserFormula12))
#define ParamLOG_UserFormula12Str                    (knx.paramString(LOG_UserFormula12, LOG_UserFormula12Length))
// Benutzerformel 12 aktiv
#define ParamLOG_UserFormula12Active                 ((bool)(knx.paramByte(LOG_UserFormula12Active) & LOG_UserFormula12ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula13                       (knx.paramData(LOG_UserFormula13))
#define ParamLOG_UserFormula13Str                    (knx.paramString(LOG_UserFormula13, LOG_UserFormula13Length))
// Benutzerformel 13 aktiv
#define ParamLOG_UserFormula13Active                 ((bool)(knx.paramByte(LOG_UserFormula13Active) & LOG_UserFormula13ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula14                       (knx.paramData(LOG_UserFormula14))
#define ParamLOG_UserFormula14Str                    (knx.paramString(LOG_UserFormula14, LOG_UserFormula14Length))
// Benutzerformel 14 aktiv
#define ParamLOG_UserFormula14Active                 ((bool)(knx.paramByte(LOG_UserFormula14Active) & LOG_UserFormula14ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula15                       (knx.paramData(LOG_UserFormula15))
#define ParamLOG_UserFormula15Str                    (knx.paramString(LOG_UserFormula15, LOG_UserFormula15Length))
// Benutzerformel 15 aktiv
#define ParamLOG_UserFormula15Active                 ((bool)(knx.paramByte(LOG_UserFormula15Active) & LOG_UserFormula15ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula16                       (knx.paramData(LOG_UserFormula16))
#define ParamLOG_UserFormula16Str                    (knx.paramString(LOG_UserFormula16, LOG_UserFormula16Length))
// Benutzerformel 16 aktiv
#define ParamLOG_UserFormula16Active                 ((bool)(knx.paramByte(LOG_UserFormula16Active) & LOG_UserFormula16ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula17                       (knx.paramData(LOG_UserFormula17))
#define ParamLOG_UserFormula17Str                    (knx.paramString(LOG_UserFormula17, LOG_UserFormula17Length))
// Benutzerformel 17 aktiv
#define ParamLOG_UserFormula17Active                 ((bool)(knx.paramByte(LOG_UserFormula17Active) & LOG_UserFormula17ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula18                       (knx.paramData(LOG_UserFormula18))
#define ParamLOG_UserFormula18Str                    (knx.paramString(LOG_UserFormula18, LOG_UserFormula18Length))
// Benutzerformel 18 aktiv
#define ParamLOG_UserFormula18Active                 ((bool)(knx.paramByte(LOG_UserFormula18Active) & LOG_UserFormula18ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula19                       (knx.paramData(LOG_UserFormula19))
#define ParamLOG_UserFormula19Str                    (knx.paramString(LOG_UserFormula19, LOG_UserFormula19Length))
// Benutzerformel 19 aktiv
#define ParamLOG_UserFormula19Active                 ((bool)(knx.paramByte(LOG_UserFormula19Active) & LOG_UserFormula19ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula20                       (knx.paramData(LOG_UserFormula20))
#define ParamLOG_UserFormula20Str                    (knx.paramString(LOG_UserFormula20, LOG_UserFormula20Length))
// Benutzerformel 20 aktiv
#define ParamLOG_UserFormula20Active                 ((bool)(knx.paramByte(LOG_UserFormula20Active) & LOG_UserFormula20ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula21                       (knx.paramData(LOG_UserFormula21))
#define ParamLOG_UserFormula21Str                    (knx.paramString(LOG_UserFormula21, LOG_UserFormula21Length))
// Benutzerformel 21 aktiv
#define ParamLOG_UserFormula21Active                 ((bool)(knx.paramByte(LOG_UserFormula21Active) & LOG_UserFormula21ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula22                       (knx.paramData(LOG_UserFormula22))
#define ParamLOG_UserFormula22Str                    (knx.paramString(LOG_UserFormula22, LOG_UserFormula22Length))
// Benutzerformel 22 aktiv
#define ParamLOG_UserFormula22Active                 ((bool)(knx.paramByte(LOG_UserFormula22Active) & LOG_UserFormula22ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula23                       (knx.paramData(LOG_UserFormula23))
#define ParamLOG_UserFormula23Str                    (knx.paramString(LOG_UserFormula23, LOG_UserFormula23Length))
// Benutzerformel 23 aktiv
#define ParamLOG_UserFormula23Active                 ((bool)(knx.paramByte(LOG_UserFormula23Active) & LOG_UserFormula23ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula24                       (knx.paramData(LOG_UserFormula24))
#define ParamLOG_UserFormula24Str                    (knx.paramString(LOG_UserFormula24, LOG_UserFormula24Length))
// Benutzerformel 24 aktiv
#define ParamLOG_UserFormula24Active                 ((bool)(knx.paramByte(LOG_UserFormula24Active) & LOG_UserFormula24ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula25                       (knx.paramData(LOG_UserFormula25))
#define ParamLOG_UserFormula25Str                    (knx.paramString(LOG_UserFormula25, LOG_UserFormula25Length))
// Benutzerformel 25 aktiv
#define ParamLOG_UserFormula25Active                 ((bool)(knx.paramByte(LOG_UserFormula25Active) & LOG_UserFormula25ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula26                       (knx.paramData(LOG_UserFormula26))
#define ParamLOG_UserFormula26Str                    (knx.paramString(LOG_UserFormula26, LOG_UserFormula26Length))
// Benutzerformel 26 aktiv
#define ParamLOG_UserFormula26Active                 ((bool)(knx.paramByte(LOG_UserFormula26Active) & LOG_UserFormula26ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula27                       (knx.paramData(LOG_UserFormula27))
#define ParamLOG_UserFormula27Str                    (knx.paramString(LOG_UserFormula27, LOG_UserFormula27Length))
// Benutzerformel 27 aktiv
#define ParamLOG_UserFormula27Active                 ((bool)(knx.paramByte(LOG_UserFormula27Active) & LOG_UserFormula27ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula28                       (knx.paramData(LOG_UserFormula28))
#define ParamLOG_UserFormula28Str                    (knx.paramString(LOG_UserFormula28, LOG_UserFormula28Length))
// Benutzerformel 28 aktiv
#define ParamLOG_UserFormula28Active                 ((bool)(knx.paramByte(LOG_UserFormula28Active) & LOG_UserFormula28ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula29                       (knx.paramData(LOG_UserFormula29))
#define ParamLOG_UserFormula29Str                    (knx.paramString(LOG_UserFormula29, LOG_UserFormula29Length))
// Benutzerformel 29 aktiv
#define ParamLOG_UserFormula29Active                 ((bool)(knx.paramByte(LOG_UserFormula29Active) & LOG_UserFormula29ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula30                       (knx.paramData(LOG_UserFormula30))
#define ParamLOG_UserFormula30Str                    (knx.paramString(LOG_UserFormula30, LOG_UserFormula30Length))
// Benutzerformel 30 aktiv
#define ParamLOG_UserFormula30Active                 ((bool)(knx.paramByte(LOG_UserFormula30Active) & LOG_UserFormula30ActiveMask))

#define LOG_KoVacation 15
#define LOG_KoHoliday1 16
#define LOG_KoHoliday2 17

// Urlaub
#define KoLOG_Vacation                            (knx.getGroupObject(LOG_KoVacation))
// Welcher Feiertag ist heute?
#define KoLOG_Holiday1                            (knx.getGroupObject(LOG_KoHoliday1))
// Welcher Feiertag ist morgen?
#define KoLOG_Holiday2                            (knx.getGroupObject(LOG_KoHoliday2))

#define LOG_ChannelCount 99

// Parameter per channel
#define LOG_ParamBlockOffset 4028
#define LOG_ParamBlockSize 89
#define LOG_ParamCalcIndex(index) (index + LOG_ParamBlockOffset + _channelIndex * LOG_ParamBlockSize)

#define LOG_fChannelDelayBase                    0      // 2 Bits, Bit 7-6
#define     LOG_fChannelDelayBaseMask 0xC0
#define     LOG_fChannelDelayBaseShift 6
#define LOG_fChannelDelayTime                    0      // 14 Bits, Bit 13-0
#define     LOG_fChannelDelayTimeMask 0x3FFF
#define     LOG_fChannelDelayTimeShift 0
#define LOG_fLogic                               2      // 8 Bits, Bit 7-0
#define LOG_fCalculate                           3      // 2 Bits, Bit 1-0
#define     LOG_fCalculateMask 0x03
#define     LOG_fCalculateShift 0
#define LOG_fDisable                             3      // 1 Bit, Bit 2
#define     LOG_fDisableMask 0x04
#define     LOG_fDisableShift 2
#define LOG_fTGate                               3      // 1 Bit, Bit 4
#define     LOG_fTGateMask 0x10
#define     LOG_fTGateShift 4
#define LOG_fOInternalOn                         3      // 1 Bit, Bit 5
#define     LOG_fOInternalOnMask 0x20
#define     LOG_fOInternalOnShift 5
#define LOG_fOInternalOff                        3      // 1 Bit, Bit 6
#define     LOG_fOInternalOffMask 0x40
#define     LOG_fOInternalOffShift 6
#define LOG_fTrigger                             4      // 8 Bits, Bit 7-0
#define LOG_fTriggerE1                           4      // 1 Bit, Bit 0
#define     LOG_fTriggerE1Mask 0x01
#define     LOG_fTriggerE1Shift 0
#define LOG_fTriggerE2                           4      // 1 Bit, Bit 1
#define     LOG_fTriggerE2Mask 0x02
#define     LOG_fTriggerE2Shift 1
#define LOG_fTriggerI1                           4      // 1 Bit, Bit 2
#define     LOG_fTriggerI1Mask 0x04
#define     LOG_fTriggerI1Shift 2
#define LOG_fTriggerI2                           4      // 1 Bit, Bit 3
#define     LOG_fTriggerI2Mask 0x08
#define     LOG_fTriggerI2Shift 3
#define LOG_fTriggerTime                         4      // 8 Bits, Bit 7-0
#define LOG_fTriggerGateClose                    5      // 2 Bits, Bit 7-6
#define     LOG_fTriggerGateCloseMask 0xC0
#define     LOG_fTriggerGateCloseShift 6
#define LOG_fTriggerGateOpen                     5      // 2 Bits, Bit 5-4
#define     LOG_fTriggerGateOpenMask 0x30
#define     LOG_fTriggerGateOpenShift 4
#define LOG_fE1ConvertInt                        6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertIntMask 0xF0
#define     LOG_fE1ConvertIntShift 4
#define LOG_fE1Convert                           6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertMask 0xF0
#define     LOG_fE1ConvertShift 4
#define LOG_fE1ConvertFloat                      6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertFloatMask 0xF0
#define     LOG_fE1ConvertFloatShift 4
#define LOG_fE1ConvertSpecial                    6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertSpecialMask 0xF0
#define     LOG_fE1ConvertSpecialShift 4
#define LOG_fE1ConvertBool                       6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertBoolMask 0xF0
#define     LOG_fE1ConvertBoolShift 4
#define LOG_fE1                                  6      // 2 Bits, Bit 1-0
#define     LOG_fE1Mask 0x03
#define     LOG_fE1Shift 0
#define LOG_fE1Dpt                               7      // 8 Bits, Bit 7-0
#define LOG_fE1RepeatBase                        8      // 2 Bits, Bit 7-6
#define     LOG_fE1RepeatBaseMask 0xC0
#define     LOG_fE1RepeatBaseShift 6
#define LOG_fE1RepeatTime                        8      // 14 Bits, Bit 13-0
#define     LOG_fE1RepeatTimeMask 0x3FFF
#define     LOG_fE1RepeatTimeShift 0
#define LOG_fE1OtherKO                          10      // uint16_t
#define LOG_fE1OtherKORel                       10      // int16_t
#define LOG_fE1Default                          12      // 2 Bits, Bit 1-0
#define     LOG_fE1DefaultMask 0x03
#define     LOG_fE1DefaultShift 0
#define LOG_fE1DefaultExt                       12      // 2 Bits, Bit 1-0
#define     LOG_fE1DefaultExtMask 0x03
#define     LOG_fE1DefaultExtShift 0
#define LOG_fE1DefaultEEPROM                    12      // 1 Bit, Bit 2
#define     LOG_fE1DefaultEEPROMMask 0x04
#define     LOG_fE1DefaultEEPROMShift 2
#define LOG_fE1DefaultRepeat                    12      // 1 Bit, Bit 3
#define     LOG_fE1DefaultRepeatMask 0x08
#define     LOG_fE1DefaultRepeatShift 3
#define LOG_fE1UseOtherKO                       12      // 2 Bits, Bit 5-4
#define     LOG_fE1UseOtherKOMask 0x30
#define     LOG_fE1UseOtherKOShift 4
#define LOG_fE1LowDelta                         13      // int32_t
#define LOG_fE1HighDelta                        17      // int32_t
#define LOG_fE1LowDeltaFloat                    13      // float (4 Byte)
#define LOG_fE1HighDeltaFloat                   17      // float (4 Byte)
#define LOG_fE1LowDeltaDouble                   13      // float (4 Byte)
#define LOG_fE1HighDeltaDouble                  17      // float (4 Byte)
#define LOG_fE1Low0Valid                        20      // 1 Bit, Bit 7
#define     LOG_fE1Low0ValidMask 0x80
#define     LOG_fE1Low0ValidShift 7
#define LOG_fE1Low1Valid                        20      // 1 Bit, Bit 6
#define     LOG_fE1Low1ValidMask 0x40
#define     LOG_fE1Low1ValidShift 6
#define LOG_fE1Low2Valid                        20      // 1 Bit, Bit 5
#define     LOG_fE1Low2ValidMask 0x20
#define     LOG_fE1Low2ValidShift 5
#define LOG_fE1Low3Valid                        20      // 1 Bit, Bit 4
#define     LOG_fE1Low3ValidMask 0x10
#define     LOG_fE1Low3ValidShift 4
#define LOG_fE1Low4Valid                        20      // 1 Bit, Bit 3
#define     LOG_fE1Low4ValidMask 0x08
#define     LOG_fE1Low4ValidShift 3
#define LOG_fE1Low5Valid                        20      // 1 Bit, Bit 2
#define     LOG_fE1Low5ValidMask 0x04
#define     LOG_fE1Low5ValidShift 2
#define LOG_fE1Low6Valid                        20      // 1 Bit, Bit 1
#define     LOG_fE1Low6ValidMask 0x02
#define     LOG_fE1Low6ValidShift 1
#define LOG_fE1Low0Dpt2                         13      // 8 Bits, Bit 7-0
#define LOG_fE1Low1Dpt2                         14      // 8 Bits, Bit 7-0
#define LOG_fE1Low2Dpt2                         15      // 8 Bits, Bit 7-0
#define LOG_fE1Low3Dpt2                         16      // 8 Bits, Bit 7-0
#define LOG_fE1LowDpt2Fix                       13      // 8 Bits, Bit 7-0
#define LOG_fE1Low0Dpt3Dir                      13      // 5 Bits, Bit 7-3
#define     LOG_fE1Low0Dpt3DirMask 0xF8
#define     LOG_fE1Low0Dpt3DirShift 3
#define LOG_fE1Low0Dpt3Dim                      13      // 3 Bits, Bit 2-0
#define     LOG_fE1Low0Dpt3DimMask 0x07
#define     LOG_fE1Low0Dpt3DimShift 0
#define LOG_fE1Low1Dpt3Dir                      14      // 5 Bits, Bit 7-3
#define     LOG_fE1Low1Dpt3DirMask 0xF8
#define     LOG_fE1Low1Dpt3DirShift 3
#define LOG_fE1Low1Dpt3Dim                      14      // 3 Bits, Bit 2-0
#define     LOG_fE1Low1Dpt3DimMask 0x07
#define     LOG_fE1Low1Dpt3DimShift 0
#define LOG_fE1Low2Dpt3Dir                      15      // 5 Bits, Bit 7-3
#define     LOG_fE1Low2Dpt3DirMask 0xF8
#define     LOG_fE1Low2Dpt3DirShift 3
#define LOG_fE1Low2Dpt3Dim                      15      // 3 Bits, Bit 2-0
#define     LOG_fE1Low2Dpt3DimMask 0x07
#define     LOG_fE1Low2Dpt3DimShift 0
#define LOG_fE1Low3Dpt3Dir                      16      // 5 Bits, Bit 7-3
#define     LOG_fE1Low3Dpt3DirMask 0xF8
#define     LOG_fE1Low3Dpt3DirShift 3
#define LOG_fE1Low3Dpt3Dim                      16      // 3 Bits, Bit 2-0
#define     LOG_fE1Low3Dpt3DimMask 0x07
#define     LOG_fE1Low3Dpt3DimShift 0
#define LOG_fE1LowDpt3FixDir                    13      // 5 Bits, Bit 7-3
#define     LOG_fE1LowDpt3FixDirMask 0xF8
#define     LOG_fE1LowDpt3FixDirShift 3
#define LOG_fE1LowDpt3FixDim                    13      // 3 Bits, Bit 2-0
#define     LOG_fE1LowDpt3FixDimMask 0x07
#define     LOG_fE1LowDpt3FixDimShift 0
#define LOG_fE1LowDpt5                          13      // uint8_t
#define LOG_fE1HighDpt5                         17      // uint8_t
#define LOG_fE1Low0Dpt5In                       13      // uint8_t
#define LOG_fE1Low1Dpt5In                       14      // uint8_t
#define LOG_fE1Low2Dpt5In                       15      // uint8_t
#define LOG_fE1Low3Dpt5In                       16      // uint8_t
#define LOG_fE1Low4Dpt5In                       17      // uint8_t
#define LOG_fE1Low5Dpt5In                       18      // uint8_t
#define LOG_fE1Low6Dpt5In                       19      // uint8_t
#define LOG_fE1LowDpt5Fix                       13      // uint8_t
#define LOG_fE1LowDpt5001                       13      // uint8_t
#define LOG_fE1HighDpt5001                      17      // uint8_t
#define LOG_fE1Low0Dpt5xIn                      13      // uint8_t
#define LOG_fE1Low1Dpt5xIn                      14      // uint8_t
#define LOG_fE1Low2Dpt5xIn                      15      // uint8_t
#define LOG_fE1Low3Dpt5xIn                      16      // uint8_t
#define LOG_fE1Low4Dpt5xIn                      17      // uint8_t
#define LOG_fE1Low5Dpt5xIn                      18      // uint8_t
#define LOG_fE1Low6Dpt5xIn                      19      // uint8_t
#define LOG_fE1LowDpt5xFix                      13      // uint8_t
#define LOG_fE1LowDpt6                          13      // int8_t
#define LOG_fE1HighDpt6                         17      // int8_t
#define LOG_fE1Low0Dpt6In                       13      // int8_t
#define LOG_fE1Low1Dpt6In                       14      // int8_t
#define LOG_fE1Low2Dpt6In                       15      // int8_t
#define LOG_fE1Low3Dpt6In                       16      // int8_t
#define LOG_fE1Low4Dpt6In                       17      // int8_t
#define LOG_fE1Low5Dpt6In                       18      // int8_t
#define LOG_fE1Low6Dpt6In                       19      // int8_t
#define LOG_fE1LowDpt6Fix                       13      // int8_t
#define LOG_fE1LowDpt7                          13      // uint16_t
#define LOG_fE1HighDpt7                         17      // uint16_t
#define LOG_fE1Low0Dpt7In                       13      // uint16_t
#define LOG_fE1Low1Dpt7In                       15      // uint16_t
#define LOG_fE1Low2Dpt7In                       17      // uint16_t
#define LOG_fE1LowDpt7Fix                       13      // uint16_t
#define LOG_fE1LowDpt8                          13      // int16_t
#define LOG_fE1HighDpt8                         17      // int16_t
#define LOG_fE1Low0Dpt8In                       13      // int16_t
#define LOG_fE1Low1Dpt8In                       15      // int16_t
#define LOG_fE1Low2Dpt8In                       17      // int16_t
#define LOG_fE1LowDpt8Fix                       13      // int16_t
#define LOG_fE1LowDpt9                          13      // float (4 Byte)
#define LOG_fE1HighDpt9                         17      // float (4 Byte)
#define LOG_fE1LowDpt9Fix                       13      // float (4 Byte)
#define LOG_fE1LowDpt12                         13      // uint32_t
#define LOG_fE1HighDpt12                        17      // uint32_t
#define LOG_fE1LowDpt12Fix                      13      // uint32_t
#define LOG_fE1LowDpt13                         13      // int32_t
#define LOG_fE1HighDpt13                        17      // int32_t
#define LOG_fE1LowDpt13Fix                      13      // int32_t
#define LOG_fE1LowDpt14                         13      // float (4 Byte)
#define LOG_fE1HighDpt14                        17      // float (4 Byte)
#define LOG_fE1LowDpt14Fix                      13      // float (4 Byte)
#define LOG_fE1Low0Dpt17                        13      // 8 Bits, Bit 7-0
#define LOG_fE1Low1Dpt17                        14      // 8 Bits, Bit 7-0
#define LOG_fE1Low2Dpt17                        15      // 8 Bits, Bit 7-0
#define LOG_fE1Low3Dpt17                        16      // 8 Bits, Bit 7-0
#define LOG_fE1Low4Dpt17                        17      // 8 Bits, Bit 7-0
#define LOG_fE1Low5Dpt17                        18      // 8 Bits, Bit 7-0
#define LOG_fE1Low6Dpt17                        19      // 8 Bits, Bit 7-0
#define LOG_fE1Low7Dpt17                        20      // 8 Bits, Bit 7-0
#define LOG_fE1LowDpt17Fix                      13      // 8 Bits, Bit 7-0
#define LOG_fE1LowDptRGB                        13      // int32_t
#define LOG_fE1HighDptRGB                       17      // int32_t
#define LOG_fE1LowDptRGBFix                     13      // int32_t
#define LOG_fE2ConvertInt                       21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertIntMask 0xF0
#define     LOG_fE2ConvertIntShift 4
#define LOG_fE2Convert                          21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertMask 0xF0
#define     LOG_fE2ConvertShift 4
#define LOG_fE2ConvertFloat                     21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertFloatMask 0xF0
#define     LOG_fE2ConvertFloatShift 4
#define LOG_fE2ConvertSpecial                   21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertSpecialMask 0xF0
#define     LOG_fE2ConvertSpecialShift 4
#define LOG_fE2ConvertBool                      21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertBoolMask 0xF0
#define     LOG_fE2ConvertBoolShift 4
#define LOG_fE2                                 21      // 2 Bits, Bit 1-0
#define     LOG_fE2Mask 0x03
#define     LOG_fE2Shift 0
#define LOG_fE2Dpt                              22      // 8 Bits, Bit 7-0
#define LOG_fE2RepeatBase                       23      // 2 Bits, Bit 7-6
#define     LOG_fE2RepeatBaseMask 0xC0
#define     LOG_fE2RepeatBaseShift 6
#define LOG_fE2RepeatTime                       23      // 14 Bits, Bit 13-0
#define     LOG_fE2RepeatTimeMask 0x3FFF
#define     LOG_fE2RepeatTimeShift 0
#define LOG_fE2OtherKO                          25      // uint16_t
#define LOG_fE2OtherKORel                       25      // int16_t
#define LOG_fE2Default                          27      // 2 Bits, Bit 1-0
#define     LOG_fE2DefaultMask 0x03
#define     LOG_fE2DefaultShift 0
#define LOG_fE2DefaultExt                       27      // 2 Bits, Bit 1-0
#define     LOG_fE2DefaultExtMask 0x03
#define     LOG_fE2DefaultExtShift 0
#define LOG_fE2DefaultEEPROM                    27      // 1 Bit, Bit 2
#define     LOG_fE2DefaultEEPROMMask 0x04
#define     LOG_fE2DefaultEEPROMShift 2
#define LOG_fE2DefaultRepeat                    27      // 1 Bit, Bit 3
#define     LOG_fE2DefaultRepeatMask 0x08
#define     LOG_fE2DefaultRepeatShift 3
#define LOG_fE2UseOtherKO                       27      // 2 Bits, Bit 5-4
#define     LOG_fE2UseOtherKOMask 0x30
#define     LOG_fE2UseOtherKOShift 4
#define LOG_fE2LowDelta                         28      // int32_t
#define LOG_fE2HighDelta                        32      // int32_t
#define LOG_fE2LowDeltaFloat                    28      // float (4 Byte)
#define LOG_fE2HighDeltaFloat                   32      // float (4 Byte)
#define LOG_fE2LowDeltaDouble                   28      // float (4 Byte)
#define LOG_fE2HighDeltaDouble                  32      // float (4 Byte)
#define LOG_fE2Low0Valid                        35      // 1 Bit, Bit 7
#define     LOG_fE2Low0ValidMask 0x80
#define     LOG_fE2Low0ValidShift 7
#define LOG_fE2Low1Valid                        35      // 1 Bit, Bit 6
#define     LOG_fE2Low1ValidMask 0x40
#define     LOG_fE2Low1ValidShift 6
#define LOG_fE2Low2Valid                        35      // 1 Bit, Bit 5
#define     LOG_fE2Low2ValidMask 0x20
#define     LOG_fE2Low2ValidShift 5
#define LOG_fE2Low3Valid                        35      // 1 Bit, Bit 4
#define     LOG_fE2Low3ValidMask 0x10
#define     LOG_fE2Low3ValidShift 4
#define LOG_fE2Low4Valid                        35      // 1 Bit, Bit 3
#define     LOG_fE2Low4ValidMask 0x08
#define     LOG_fE2Low4ValidShift 3
#define LOG_fE2Low5Valid                        35      // 1 Bit, Bit 2
#define     LOG_fE2Low5ValidMask 0x04
#define     LOG_fE2Low5ValidShift 2
#define LOG_fE2Low6Valid                        35      // 1 Bit, Bit 1
#define     LOG_fE2Low6ValidMask 0x02
#define     LOG_fE2Low6ValidShift 1
#define LOG_fE2Low0Dpt2                         28      // 8 Bits, Bit 7-0
#define LOG_fE2Low1Dpt2                         29      // 8 Bits, Bit 7-0
#define LOG_fE2Low2Dpt2                         30      // 8 Bits, Bit 7-0
#define LOG_fE2Low3Dpt2                         31      // 8 Bits, Bit 7-0
#define LOG_fE2LowDpt2Fix                       28      // 8 Bits, Bit 7-0
#define LOG_fE2Low0Dpt3Dir                      28      // 5 Bits, Bit 7-3
#define     LOG_fE2Low0Dpt3DirMask 0xF8
#define     LOG_fE2Low0Dpt3DirShift 3
#define LOG_fE2Low0Dpt3Dim                      28      // 3 Bits, Bit 2-0
#define     LOG_fE2Low0Dpt3DimMask 0x07
#define     LOG_fE2Low0Dpt3DimShift 0
#define LOG_fE2Low1Dpt3Dir                      29      // 5 Bits, Bit 7-3
#define     LOG_fE2Low1Dpt3DirMask 0xF8
#define     LOG_fE2Low1Dpt3DirShift 3
#define LOG_fE2Low1Dpt3Dim                      29      // 3 Bits, Bit 2-0
#define     LOG_fE2Low1Dpt3DimMask 0x07
#define     LOG_fE2Low1Dpt3DimShift 0
#define LOG_fE2Low2Dpt3Dir                      30      // 5 Bits, Bit 7-3
#define     LOG_fE2Low2Dpt3DirMask 0xF8
#define     LOG_fE2Low2Dpt3DirShift 3
#define LOG_fE2Low2Dpt3Dim                      30      // 3 Bits, Bit 2-0
#define     LOG_fE2Low2Dpt3DimMask 0x07
#define     LOG_fE2Low2Dpt3DimShift 0
#define LOG_fE2Low3Dpt3Dir                      31      // 5 Bits, Bit 7-3
#define     LOG_fE2Low3Dpt3DirMask 0xF8
#define     LOG_fE2Low3Dpt3DirShift 3
#define LOG_fE2Low3Dpt3Dim                      31      // 3 Bits, Bit 2-0
#define     LOG_fE2Low3Dpt3DimMask 0x07
#define     LOG_fE2Low3Dpt3DimShift 0
#define LOG_fE2LowDpt3FixDir                    28      // 5 Bits, Bit 7-3
#define     LOG_fE2LowDpt3FixDirMask 0xF8
#define     LOG_fE2LowDpt3FixDirShift 3
#define LOG_fE2LowDpt3FixDim                    28      // 3 Bits, Bit 2-0
#define     LOG_fE2LowDpt3FixDimMask 0x07
#define     LOG_fE2LowDpt3FixDimShift 0
#define LOG_fE2LowDpt5                          28      // uint8_t
#define LOG_fE2HighDpt5                         32      // uint8_t
#define LOG_fE2Low0Dpt5In                       28      // uint8_t
#define LOG_fE2Low1Dpt5In                       29      // uint8_t
#define LOG_fE2Low2Dpt5In                       30      // uint8_t
#define LOG_fE2Low3Dpt5In                       31      // uint8_t
#define LOG_fE2Low4Dpt5In                       32      // uint8_t
#define LOG_fE2Low5Dpt5In                       33      // uint8_t
#define LOG_fE2Low6Dpt5In                       34      // uint8_t
#define LOG_fE2LowDpt5Fix                       28      // uint8_t
#define LOG_fE2LowDpt5001                       28      // uint8_t
#define LOG_fE2HighDpt5001                      32      // uint8_t
#define LOG_fE2Low0Dpt5xIn                      28      // uint8_t
#define LOG_fE2Low1Dpt5xIn                      29      // uint8_t
#define LOG_fE2Low2Dpt5xIn                      30      // uint8_t
#define LOG_fE2Low3Dpt5xIn                      31      // uint8_t
#define LOG_fE2Low4Dpt5xIn                      32      // uint8_t
#define LOG_fE2Low5Dpt5xIn                      33      // uint8_t
#define LOG_fE2Low6Dpt5xIn                      34      // uint8_t
#define LOG_fE2LowDpt5xFix                      28      // uint8_t
#define LOG_fE2LowDpt6                          28      // int8_t
#define LOG_fE2HighDpt6                         32      // int8_t
#define LOG_fE2Low0Dpt6In                       28      // int8_t
#define LOG_fE2Low1Dpt6In                       29      // int8_t
#define LOG_fE2Low2Dpt6In                       30      // int8_t
#define LOG_fE2Low3Dpt6In                       31      // int8_t
#define LOG_fE2Low4Dpt6In                       32      // int8_t
#define LOG_fE2Low5Dpt6In                       33      // int8_t
#define LOG_fE2Low6Dpt6In                       34      // int8_t
#define LOG_fE2LowDpt6Fix                       28      // int8_t
#define LOG_fE2LowDpt7                          28      // uint16_t
#define LOG_fE2HighDpt7                         32      // uint16_t
#define LOG_fE2Low0Dpt7In                       28      // uint16_t
#define LOG_fE2Low1Dpt7In                       30      // uint16_t
#define LOG_fE2Low2Dpt7In                       32      // uint16_t
#define LOG_fE2LowDpt7Fix                       28      // uint16_t
#define LOG_fE2LowDpt8                          28      // int16_t
#define LOG_fE2HighDpt8                         32      // int16_t
#define LOG_fE2Low0Dpt8In                       28      // int16_t
#define LOG_fE2Low1Dpt8In                       30      // int16_t
#define LOG_fE2Low2Dpt8In                       32      // int16_t
#define LOG_fE2LowDpt8Fix                       28      // int16_t
#define LOG_fE2LowDpt9                          28      // float (4 Byte)
#define LOG_fE2HighDpt9                         32      // float (4 Byte)
#define LOG_fE2LowDpt9Fix                       28      // float (4 Byte)
#define LOG_fE2LowDpt12                         28      // uint32_t
#define LOG_fE2HighDpt12                        32      // uint32_t
#define LOG_fE2LowDpt12Fix                      28      // uint32_t
#define LOG_fE2LowDpt13                         28      // int32_t
#define LOG_fE2HighDpt13                        32      // int32_t
#define LOG_fE2LowDpt13Fix                      28      // int32_t
#define LOG_fE2LowDpt14                         28      // float (4 Byte)
#define LOG_fE2HighDpt14                        32      // float (4 Byte)
#define LOG_fE2LowDpt14Fix                      28      // float (4 Byte)
#define LOG_fE2Low0Dpt17                        28      // 8 Bits, Bit 7-0
#define LOG_fE2Low1Dpt17                        29      // 8 Bits, Bit 7-0
#define LOG_fE2Low2Dpt17                        30      // 8 Bits, Bit 7-0
#define LOG_fE2Low3Dpt17                        31      // 8 Bits, Bit 7-0
#define LOG_fE2Low4Dpt17                        32      // 8 Bits, Bit 7-0
#define LOG_fE2Low5Dpt17                        33      // 8 Bits, Bit 7-0
#define LOG_fE2Low6Dpt17                        34      // 8 Bits, Bit 7-0
#define LOG_fE2Low7Dpt17                        35      // 8 Bits, Bit 7-0
#define LOG_fE2LowDpt17Fix                      28      // 8 Bits, Bit 7-0
#define LOG_fE2LowDptRGB                        28      // int32_t
#define LOG_fE2HighDptRGB                       32      // int32_t
#define LOG_fE2LowDptRGBFix                     28      // int32_t
#define LOG_fTd1DuskDawn                         6      // 4 Bits, Bit 7-4
#define     LOG_fTd1DuskDawnMask 0xF0
#define     LOG_fTd1DuskDawnShift 4
#define LOG_fTd2DuskDawn                         6      // 4 Bits, Bit 3-0
#define     LOG_fTd2DuskDawnMask 0x0F
#define     LOG_fTd2DuskDawnShift 0
#define LOG_fTd3DuskDawn                         7      // 4 Bits, Bit 7-4
#define     LOG_fTd3DuskDawnMask 0xF0
#define     LOG_fTd3DuskDawnShift 4
#define LOG_fTd4DuskDawn                         7      // 4 Bits, Bit 3-0
#define     LOG_fTd4DuskDawnMask 0x0F
#define     LOG_fTd4DuskDawnShift 0
#define LOG_fTd5DuskDawn                         8      // 4 Bits, Bit 7-4
#define     LOG_fTd5DuskDawnMask 0xF0
#define     LOG_fTd5DuskDawnShift 4
#define LOG_fTd6DuskDawn                         8      // 4 Bits, Bit 3-0
#define     LOG_fTd6DuskDawnMask 0x0F
#define     LOG_fTd6DuskDawnShift 0
#define LOG_fTd7DuskDawn                         9      // 4 Bits, Bit 7-4
#define     LOG_fTd7DuskDawnMask 0xF0
#define     LOG_fTd7DuskDawnShift 4
#define LOG_fTd8DuskDawn                         9      // 4 Bits, Bit 3-0
#define     LOG_fTd8DuskDawnMask 0x0F
#define     LOG_fTd8DuskDawnShift 0
#define LOG_fTYearDay                           10      // 2 Bits, Bit 7-6
#define     LOG_fTYearDayMask 0xC0
#define     LOG_fTYearDayShift 6
#define LOG_fTHoliday                           10      // 2 Bits, Bit 5-4
#define     LOG_fTHolidayMask 0x30
#define     LOG_fTHolidayShift 4
#define LOG_fTRestoreState                      10      // 2 Bits, Bit 3-2
#define     LOG_fTRestoreStateMask 0x0C
#define     LOG_fTRestoreStateShift 2
#define LOG_fTVacation                          10      // 2 Bits, Bit 1-0
#define     LOG_fTVacationMask 0x03
#define     LOG_fTVacationShift 0
#define LOG_fTd1ValueNum                        11      // uint8_t
#define LOG_fTd2ValueNum                        12      // uint8_t
#define LOG_fTd3ValueNum                        13      // uint8_t
#define LOG_fTd4ValueNum                        14      // uint8_t
#define LOG_fTd5ValueNum                        15      // uint8_t
#define LOG_fTd6ValueNum                        16      // uint8_t
#define LOG_fTd7ValueNum                        17      // uint8_t
#define LOG_fTd8ValueNum                        18      // uint8_t
#define LOG_fTd1Value                           20      // 1 Bit, Bit 7
#define     LOG_fTd1ValueMask 0x80
#define     LOG_fTd1ValueShift 7
#define LOG_fTd1Degree                          20      // 6 Bits, Bit 6-1
#define     LOG_fTd1DegreeMask 0x7E
#define     LOG_fTd1DegreeShift 1
#define LOG_fTd1HourAbs                         20      // 5 Bits, Bit 5-1
#define     LOG_fTd1HourAbsMask 0x3E
#define     LOG_fTd1HourAbsShift 1
#define LOG_fTd1HourRel                         20      // 5 Bits, Bit 5-1
#define     LOG_fTd1HourRelMask 0x3E
#define     LOG_fTd1HourRelShift 1
#define LOG_fTd1HourRelShort                    20      // 5 Bits, Bit 5-1
#define     LOG_fTd1HourRelShortMask 0x3E
#define     LOG_fTd1HourRelShortShift 1
#define LOG_fTd1MinuteAbs                       20      // 6 Bits, Bit 0--5
#define LOG_fTd1MinuteRel                       20      // 6 Bits, Bit 0--5
#define LOG_fTd1Weekday                         21      // 3 Bits, Bit 2-0
#define     LOG_fTd1WeekdayMask 0x07
#define     LOG_fTd1WeekdayShift 0
#define LOG_fTd2Value                           22      // 1 Bit, Bit 7
#define     LOG_fTd2ValueMask 0x80
#define     LOG_fTd2ValueShift 7
#define LOG_fTd2Degree                          22      // 6 Bits, Bit 6-1
#define     LOG_fTd2DegreeMask 0x7E
#define     LOG_fTd2DegreeShift 1
#define LOG_fTd2HourAbs                         22      // 5 Bits, Bit 5-1
#define     LOG_fTd2HourAbsMask 0x3E
#define     LOG_fTd2HourAbsShift 1
#define LOG_fTd2HourRel                         22      // 5 Bits, Bit 5-1
#define     LOG_fTd2HourRelMask 0x3E
#define     LOG_fTd2HourRelShift 1
#define LOG_fTd2HourRelShort                    22      // 5 Bits, Bit 5-1
#define     LOG_fTd2HourRelShortMask 0x3E
#define     LOG_fTd2HourRelShortShift 1
#define LOG_fTd2MinuteAbs                       22      // 6 Bits, Bit 0--5
#define LOG_fTd2MinuteRel                       22      // 6 Bits, Bit 0--5
#define LOG_fTd2Weekday                         23      // 3 Bits, Bit 2-0
#define     LOG_fTd2WeekdayMask 0x07
#define     LOG_fTd2WeekdayShift 0
#define LOG_fTd3Value                           24      // 1 Bit, Bit 7
#define     LOG_fTd3ValueMask 0x80
#define     LOG_fTd3ValueShift 7
#define LOG_fTd3Degree                          24      // 6 Bits, Bit 6-1
#define     LOG_fTd3DegreeMask 0x7E
#define     LOG_fTd3DegreeShift 1
#define LOG_fTd3HourAbs                         24      // 5 Bits, Bit 5-1
#define     LOG_fTd3HourAbsMask 0x3E
#define     LOG_fTd3HourAbsShift 1
#define LOG_fTd3HourRel                         24      // 5 Bits, Bit 5-1
#define     LOG_fTd3HourRelMask 0x3E
#define     LOG_fTd3HourRelShift 1
#define LOG_fTd3HourRelShort                    24      // 5 Bits, Bit 5-1
#define     LOG_fTd3HourRelShortMask 0x3E
#define     LOG_fTd3HourRelShortShift 1
#define LOG_fTd3MinuteAbs                       24      // 6 Bits, Bit 0--5
#define LOG_fTd3MinuteRel                       24      // 6 Bits, Bit 0--5
#define LOG_fTd3Weekday                         25      // 3 Bits, Bit 2-0
#define     LOG_fTd3WeekdayMask 0x07
#define     LOG_fTd3WeekdayShift 0
#define LOG_fTd4Value                           26      // 1 Bit, Bit 7
#define     LOG_fTd4ValueMask 0x80
#define     LOG_fTd4ValueShift 7
#define LOG_fTd4Degree                          26      // 6 Bits, Bit 6-1
#define     LOG_fTd4DegreeMask 0x7E
#define     LOG_fTd4DegreeShift 1
#define LOG_fTd4HourAbs                         26      // 5 Bits, Bit 5-1
#define     LOG_fTd4HourAbsMask 0x3E
#define     LOG_fTd4HourAbsShift 1
#define LOG_fTd4HourRel                         26      // 5 Bits, Bit 5-1
#define     LOG_fTd4HourRelMask 0x3E
#define     LOG_fTd4HourRelShift 1
#define LOG_fTd4HourRelShort                    26      // 5 Bits, Bit 5-1
#define     LOG_fTd4HourRelShortMask 0x3E
#define     LOG_fTd4HourRelShortShift 1
#define LOG_fTd4MinuteAbs                       26      // 6 Bits, Bit 0--5
#define LOG_fTd4MinuteRel                       26      // 6 Bits, Bit 0--5
#define LOG_fTd4Weekday                         27      // 3 Bits, Bit 2-0
#define     LOG_fTd4WeekdayMask 0x07
#define     LOG_fTd4WeekdayShift 0
#define LOG_fTd5Value                           28      // 1 Bit, Bit 7
#define     LOG_fTd5ValueMask 0x80
#define     LOG_fTd5ValueShift 7
#define LOG_fTd5Degree                          28      // 6 Bits, Bit 6-1
#define     LOG_fTd5DegreeMask 0x7E
#define     LOG_fTd5DegreeShift 1
#define LOG_fTd5HourAbs                         28      // 5 Bits, Bit 5-1
#define     LOG_fTd5HourAbsMask 0x3E
#define     LOG_fTd5HourAbsShift 1
#define LOG_fTd5HourRel                         28      // 5 Bits, Bit 5-1
#define     LOG_fTd5HourRelMask 0x3E
#define     LOG_fTd5HourRelShift 1
#define LOG_fTd5HourRelShort                    28      // 5 Bits, Bit 5-1
#define     LOG_fTd5HourRelShortMask 0x3E
#define     LOG_fTd5HourRelShortShift 1
#define LOG_fTd5MinuteAbs                       28      // 6 Bits, Bit 0--5
#define LOG_fTd5MinuteRel                       28      // 6 Bits, Bit 0--5
#define LOG_fTd5Weekday                         29      // 3 Bits, Bit 2-0
#define     LOG_fTd5WeekdayMask 0x07
#define     LOG_fTd5WeekdayShift 0
#define LOG_fTd6Value                           30      // 1 Bit, Bit 7
#define     LOG_fTd6ValueMask 0x80
#define     LOG_fTd6ValueShift 7
#define LOG_fTd6Degree                          30      // 6 Bits, Bit 6-1
#define     LOG_fTd6DegreeMask 0x7E
#define     LOG_fTd6DegreeShift 1
#define LOG_fTd6HourAbs                         30      // 5 Bits, Bit 5-1
#define     LOG_fTd6HourAbsMask 0x3E
#define     LOG_fTd6HourAbsShift 1
#define LOG_fTd6HourRel                         30      // 5 Bits, Bit 5-1
#define     LOG_fTd6HourRelMask 0x3E
#define     LOG_fTd6HourRelShift 1
#define LOG_fTd6HourRelShort                    30      // 5 Bits, Bit 5-1
#define     LOG_fTd6HourRelShortMask 0x3E
#define     LOG_fTd6HourRelShortShift 1
#define LOG_fTd6MinuteAbs                       30      // 6 Bits, Bit 0--5
#define LOG_fTd6MinuteRel                       30      // 6 Bits, Bit 0--5
#define LOG_fTd6Weekday                         31      // 3 Bits, Bit 2-0
#define     LOG_fTd6WeekdayMask 0x07
#define     LOG_fTd6WeekdayShift 0
#define LOG_fTd7Value                           32      // 1 Bit, Bit 7
#define     LOG_fTd7ValueMask 0x80
#define     LOG_fTd7ValueShift 7
#define LOG_fTd7Degree                          32      // 6 Bits, Bit 6-1
#define     LOG_fTd7DegreeMask 0x7E
#define     LOG_fTd7DegreeShift 1
#define LOG_fTd7HourAbs                         32      // 5 Bits, Bit 5-1
#define     LOG_fTd7HourAbsMask 0x3E
#define     LOG_fTd7HourAbsShift 1
#define LOG_fTd7HourRel                         32      // 5 Bits, Bit 5-1
#define     LOG_fTd7HourRelMask 0x3E
#define     LOG_fTd7HourRelShift 1
#define LOG_fTd7HourRelShort                    32      // 5 Bits, Bit 5-1
#define     LOG_fTd7HourRelShortMask 0x3E
#define     LOG_fTd7HourRelShortShift 1
#define LOG_fTd7MinuteAbs                       32      // 6 Bits, Bit 0--5
#define LOG_fTd7MinuteRel                       32      // 6 Bits, Bit 0--5
#define LOG_fTd7Weekday                         33      // 3 Bits, Bit 2-0
#define     LOG_fTd7WeekdayMask 0x07
#define     LOG_fTd7WeekdayShift 0
#define LOG_fTd8Value                           34      // 1 Bit, Bit 7
#define     LOG_fTd8ValueMask 0x80
#define     LOG_fTd8ValueShift 7
#define LOG_fTd8Degree                          34      // 6 Bits, Bit 6-1
#define     LOG_fTd8DegreeMask 0x7E
#define     LOG_fTd8DegreeShift 1
#define LOG_fTd8HourAbs                         34      // 5 Bits, Bit 5-1
#define     LOG_fTd8HourAbsMask 0x3E
#define     LOG_fTd8HourAbsShift 1
#define LOG_fTd8HourRel                         34      // 5 Bits, Bit 5-1
#define     LOG_fTd8HourRelMask 0x3E
#define     LOG_fTd8HourRelShift 1
#define LOG_fTd8HourRelShort                    34      // 5 Bits, Bit 5-1
#define     LOG_fTd8HourRelShortMask 0x3E
#define     LOG_fTd8HourRelShortShift 1
#define LOG_fTd8MinuteAbs                       34      // 6 Bits, Bit 0--5
#define LOG_fTd8MinuteRel                       34      // 6 Bits, Bit 0--5
#define LOG_fTd8Weekday                         35      // 3 Bits, Bit 2-0
#define     LOG_fTd8WeekdayMask 0x07
#define     LOG_fTd8WeekdayShift 0
#define LOG_fTy1Weekday1                        28      // 1 Bit, Bit 7
#define     LOG_fTy1Weekday1Mask 0x80
#define     LOG_fTy1Weekday1Shift 7
#define LOG_fTy1Weekday2                        28      // 1 Bit, Bit 6
#define     LOG_fTy1Weekday2Mask 0x40
#define     LOG_fTy1Weekday2Shift 6
#define LOG_fTy1Weekday3                        28      // 1 Bit, Bit 5
#define     LOG_fTy1Weekday3Mask 0x20
#define     LOG_fTy1Weekday3Shift 5
#define LOG_fTy1Weekday4                        28      // 1 Bit, Bit 4
#define     LOG_fTy1Weekday4Mask 0x10
#define     LOG_fTy1Weekday4Shift 4
#define LOG_fTy1Weekday5                        28      // 1 Bit, Bit 3
#define     LOG_fTy1Weekday5Mask 0x08
#define     LOG_fTy1Weekday5Shift 3
#define LOG_fTy1Weekday6                        28      // 1 Bit, Bit 2
#define     LOG_fTy1Weekday6Mask 0x04
#define     LOG_fTy1Weekday6Shift 2
#define LOG_fTy1Weekday7                        28      // 1 Bit, Bit 1
#define     LOG_fTy1Weekday7Mask 0x02
#define     LOG_fTy1Weekday7Shift 1
#define LOG_fTy1Day                             28      // 7 Bits, Bit 7-1
#define     LOG_fTy1DayMask 0xFE
#define     LOG_fTy1DayShift 1
#define LOG_fTy1IsWeekday                       28      // 1 Bit, Bit 0
#define     LOG_fTy1IsWeekdayMask 0x01
#define     LOG_fTy1IsWeekdayShift 0
#define LOG_fTy1Month                           29      // 4 Bits, Bit 7-4
#define     LOG_fTy1MonthMask 0xF0
#define     LOG_fTy1MonthShift 4
#define LOG_fTy2Weekday1                        30      // 1 Bit, Bit 7
#define     LOG_fTy2Weekday1Mask 0x80
#define     LOG_fTy2Weekday1Shift 7
#define LOG_fTy2Weekday2                        30      // 1 Bit, Bit 6
#define     LOG_fTy2Weekday2Mask 0x40
#define     LOG_fTy2Weekday2Shift 6
#define LOG_fTy2Weekday3                        30      // 1 Bit, Bit 5
#define     LOG_fTy2Weekday3Mask 0x20
#define     LOG_fTy2Weekday3Shift 5
#define LOG_fTy2Weekday4                        30      // 1 Bit, Bit 4
#define     LOG_fTy2Weekday4Mask 0x10
#define     LOG_fTy2Weekday4Shift 4
#define LOG_fTy2Weekday5                        30      // 1 Bit, Bit 3
#define     LOG_fTy2Weekday5Mask 0x08
#define     LOG_fTy2Weekday5Shift 3
#define LOG_fTy2Weekday6                        30      // 1 Bit, Bit 2
#define     LOG_fTy2Weekday6Mask 0x04
#define     LOG_fTy2Weekday6Shift 2
#define LOG_fTy2Weekday7                        30      // 1 Bit, Bit 1
#define     LOG_fTy2Weekday7Mask 0x02
#define     LOG_fTy2Weekday7Shift 1
#define LOG_fTy2Day                             30      // 7 Bits, Bit 7-1
#define     LOG_fTy2DayMask 0xFE
#define     LOG_fTy2DayShift 1
#define LOG_fTy2IsWeekday                       30      // 1 Bit, Bit 0
#define     LOG_fTy2IsWeekdayMask 0x01
#define     LOG_fTy2IsWeekdayShift 0
#define LOG_fTy2Month                           31      // 4 Bits, Bit 7-4
#define     LOG_fTy2MonthMask 0xF0
#define     LOG_fTy2MonthShift 4
#define LOG_fTy3Weekday1                        32      // 1 Bit, Bit 7
#define     LOG_fTy3Weekday1Mask 0x80
#define     LOG_fTy3Weekday1Shift 7
#define LOG_fTy3Weekday2                        32      // 1 Bit, Bit 6
#define     LOG_fTy3Weekday2Mask 0x40
#define     LOG_fTy3Weekday2Shift 6
#define LOG_fTy3Weekday3                        32      // 1 Bit, Bit 5
#define     LOG_fTy3Weekday3Mask 0x20
#define     LOG_fTy3Weekday3Shift 5
#define LOG_fTy3Weekday4                        32      // 1 Bit, Bit 4
#define     LOG_fTy3Weekday4Mask 0x10
#define     LOG_fTy3Weekday4Shift 4
#define LOG_fTy3Weekday5                        32      // 1 Bit, Bit 3
#define     LOG_fTy3Weekday5Mask 0x08
#define     LOG_fTy3Weekday5Shift 3
#define LOG_fTy3Weekday6                        32      // 1 Bit, Bit 2
#define     LOG_fTy3Weekday6Mask 0x04
#define     LOG_fTy3Weekday6Shift 2
#define LOG_fTy3Weekday7                        32      // 1 Bit, Bit 1
#define     LOG_fTy3Weekday7Mask 0x02
#define     LOG_fTy3Weekday7Shift 1
#define LOG_fTy3Day                             32      // 7 Bits, Bit 7-1
#define     LOG_fTy3DayMask 0xFE
#define     LOG_fTy3DayShift 1
#define LOG_fTy3IsWeekday                       32      // 1 Bit, Bit 0
#define     LOG_fTy3IsWeekdayMask 0x01
#define     LOG_fTy3IsWeekdayShift 0
#define LOG_fTy3Month                           33      // 4 Bits, Bit 7-4
#define     LOG_fTy3MonthMask 0xF0
#define     LOG_fTy3MonthShift 4
#define LOG_fTy4Weekday1                        34      // 1 Bit, Bit 7
#define     LOG_fTy4Weekday1Mask 0x80
#define     LOG_fTy4Weekday1Shift 7
#define LOG_fTy4Weekday2                        34      // 1 Bit, Bit 6
#define     LOG_fTy4Weekday2Mask 0x40
#define     LOG_fTy4Weekday2Shift 6
#define LOG_fTy4Weekday3                        34      // 1 Bit, Bit 5
#define     LOG_fTy4Weekday3Mask 0x20
#define     LOG_fTy4Weekday3Shift 5
#define LOG_fTy4Weekday4                        34      // 1 Bit, Bit 4
#define     LOG_fTy4Weekday4Mask 0x10
#define     LOG_fTy4Weekday4Shift 4
#define LOG_fTy4Weekday5                        34      // 1 Bit, Bit 3
#define     LOG_fTy4Weekday5Mask 0x08
#define     LOG_fTy4Weekday5Shift 3
#define LOG_fTy4Weekday6                        34      // 1 Bit, Bit 2
#define     LOG_fTy4Weekday6Mask 0x04
#define     LOG_fTy4Weekday6Shift 2
#define LOG_fTy4Weekday7                        34      // 1 Bit, Bit 1
#define     LOG_fTy4Weekday7Mask 0x02
#define     LOG_fTy4Weekday7Shift 1
#define LOG_fTy4Day                             34      // 7 Bits, Bit 7-1
#define     LOG_fTy4DayMask 0xFE
#define     LOG_fTy4DayShift 1
#define LOG_fTy4IsWeekday                       34      // 1 Bit, Bit 0
#define     LOG_fTy4IsWeekdayMask 0x01
#define     LOG_fTy4IsWeekdayShift 0
#define LOG_fTy4Month                           35      // 4 Bits, Bit 7-4
#define     LOG_fTy4MonthMask 0xF0
#define     LOG_fTy4MonthShift 4
#define LOG_fI1                                 36      // 2 Bits, Bit 7-6
#define     LOG_fI1Mask 0xC0
#define     LOG_fI1Shift 6
#define LOG_fI1Kind                             36      // 2 Bits, Bit 5-4
#define     LOG_fI1KindMask 0x30
#define     LOG_fI1KindShift 4
#define LOG_fI1AsTrigger                        36      // 1 Bit, Bit 3
#define     LOG_fI1AsTriggerMask 0x08
#define     LOG_fI1AsTriggerShift 3
#define LOG_fI1InternalInputType                36      // 1 Bit, Bit 2
#define     LOG_fI1InternalInputTypeMask 0x04
#define     LOG_fI1InternalInputTypeShift 2
#define LOG_fI1Function                         37      // uint8_t
#define LOG_fI1FunctionRel                      37      // int8_t
#define LOG_fI1StatusLed                        37      // 16 Bits, Bit 15-0
#define LOG_fI2                                 39      // 2 Bits, Bit 7-6
#define     LOG_fI2Mask 0xC0
#define     LOG_fI2Shift 6
#define LOG_fI2Kind                             39      // 2 Bits, Bit 5-4
#define     LOG_fI2KindMask 0x30
#define     LOG_fI2KindShift 4
#define LOG_fI2AsTrigger                        39      // 1 Bit, Bit 3
#define     LOG_fI2AsTriggerMask 0x08
#define     LOG_fI2AsTriggerShift 3
#define LOG_fI2InternalInputType                39      // 1 Bit, Bit 2
#define     LOG_fI2InternalInputTypeMask 0x04
#define     LOG_fI2InternalInputTypeShift 2
#define LOG_fI2Function                         40      // uint8_t
#define LOG_fI2FunctionRel                      40      // int8_t
#define LOG_fI2StatusLed                        40      // 16 Bits, Bit 15-0
#define LOG_fOStairtimeBase                     42      // 2 Bits, Bit 7-6
#define     LOG_fOStairtimeBaseMask 0xC0
#define     LOG_fOStairtimeBaseShift 6
#define LOG_fOStairtimeTime                     42      // 14 Bits, Bit 13-0
#define     LOG_fOStairtimeTimeMask 0x3FFF
#define     LOG_fOStairtimeTimeShift 0
#define LOG_fOBlinkBase                         44      // 2 Bits, Bit 7-6
#define     LOG_fOBlinkBaseMask 0xC0
#define     LOG_fOBlinkBaseShift 6
#define LOG_fOBlinkTime                         44      // 14 Bits, Bit 13-0
#define     LOG_fOBlinkTimeMask 0x3FFF
#define     LOG_fOBlinkTimeShift 0
#define LOG_fODelayOnBase                       46      // 2 Bits, Bit 7-6
#define     LOG_fODelayOnBaseMask 0xC0
#define     LOG_fODelayOnBaseShift 6
#define LOG_fODelayOnTime                       46      // 14 Bits, Bit 13-0
#define     LOG_fODelayOnTimeMask 0x3FFF
#define     LOG_fODelayOnTimeShift 0
#define LOG_fODelayOffBase                      48      // 2 Bits, Bit 7-6
#define     LOG_fODelayOffBaseMask 0xC0
#define     LOG_fODelayOffBaseShift 6
#define LOG_fODelayOffTime                      48      // 14 Bits, Bit 13-0
#define     LOG_fODelayOffTimeMask 0x3FFF
#define     LOG_fODelayOffTimeShift 0
#define LOG_fORepeatOnBase                      50      // 2 Bits, Bit 7-6
#define     LOG_fORepeatOnBaseMask 0xC0
#define     LOG_fORepeatOnBaseShift 6
#define LOG_fORepeatOnTime                      50      // 14 Bits, Bit 13-0
#define     LOG_fORepeatOnTimeMask 0x3FFF
#define     LOG_fORepeatOnTimeShift 0
#define LOG_fORepeatOffBase                     52      // 2 Bits, Bit 7-6
#define     LOG_fORepeatOffBaseMask 0xC0
#define     LOG_fORepeatOffBaseShift 6
#define LOG_fORepeatOffTime                     52      // 14 Bits, Bit 13-0
#define     LOG_fORepeatOffTimeMask 0x3FFF
#define     LOG_fORepeatOffTimeShift 0
#define LOG_fODelay                             54      // 1 Bit, Bit 7
#define     LOG_fODelayMask 0x80
#define     LOG_fODelayShift 7
#define LOG_fODelayOnRepeat                     54      // 2 Bits, Bit 6-5
#define     LOG_fODelayOnRepeatMask 0x60
#define     LOG_fODelayOnRepeatShift 5
#define LOG_fODelayOnReset                      54      // 1 Bit, Bit 4
#define     LOG_fODelayOnResetMask 0x10
#define     LOG_fODelayOnResetShift 4
#define LOG_fODelayOffRepeat                    54      // 2 Bits, Bit 3-2
#define     LOG_fODelayOffRepeatMask 0x0C
#define     LOG_fODelayOffRepeatShift 2
#define LOG_fODelayOffReset                     54      // 1 Bit, Bit 1
#define     LOG_fODelayOffResetMask 0x02
#define     LOG_fODelayOffResetShift 1
#define LOG_fOStair                             54      // 1 Bit, Bit 0
#define     LOG_fOStairMask 0x01
#define     LOG_fOStairShift 0
#define LOG_fORetrigger                         55      // 1 Bit, Bit 7
#define     LOG_fORetriggerMask 0x80
#define     LOG_fORetriggerShift 7
#define LOG_fOStairOff                          55      // 1 Bit, Bit 6
#define     LOG_fOStairOffMask 0x40
#define     LOG_fOStairOffShift 6
#define LOG_fORepeat                            55      // 1 Bit, Bit 5
#define     LOG_fORepeatMask 0x20
#define     LOG_fORepeatShift 5
#define LOG_fOOutputFilter                      55      // 2 Bits, Bit 4-3
#define     LOG_fOOutputFilterMask 0x18
#define     LOG_fOOutputFilterShift 3
#define LOG_fOSendOnChange                      55      // 1 Bit, Bit 2
#define     LOG_fOSendOnChangeMask 0x04
#define     LOG_fOSendOnChangeShift 2
#define LOG_fOLockEnabled                       55      // 1 Bit, Bit 1
#define     LOG_fOLockEnabledMask 0x02
#define     LOG_fOLockEnabledShift 1
#define LOG_fODpt                               56      // 8 Bits, Bit 7-0
#define LOG_fOLockTriggerLock                   57      // 2 Bits, Bit 7-6
#define     LOG_fOLockTriggerLockMask 0xC0
#define     LOG_fOLockTriggerLockShift 6
#define LOG_fOLockTriggerUnlock                 57      // 2 Bits, Bit 5-4
#define     LOG_fOLockTriggerUnlockMask 0x30
#define     LOG_fOLockTriggerUnlockShift 4
#define LOG_fOLockResetQueue                    57      // 2 Bits, Bit 3-2
#define     LOG_fOLockResetQueueMask 0x0C
#define     LOG_fOLockResetQueueShift 2
#define LOG_fOLockKind                          57      // 2 Bits, Bit 1-0
#define     LOG_fOLockKindMask 0x03
#define     LOG_fOLockKindShift 0
#define LOG_fOLockFunction                      58      // uint8_t
#define LOG_fOLockFunctionRel                   58      // int8_t
#define LOG_fOOnAll                             59      // 8 Bits, Bit 7-0
#define LOG_fOOnDpt1                            60      // 8 Bits, Bit 7-0
#define LOG_fOOnDpt2                            60      // 8 Bits, Bit 7-0
#define LOG_fOOnDpt3Dir                         60      // 5 Bits, Bit 7-3
#define     LOG_fOOnDpt3DirMask 0xF8
#define     LOG_fOOnDpt3DirShift 3
#define LOG_fOOnDpt3Dim                         60      // 3 Bits, Bit 2-0
#define     LOG_fOOnDpt3DimMask 0x07
#define     LOG_fOOnDpt3DimShift 0
#define LOG_fOOnDpt5                            60      // uint8_t
#define LOG_fOOnDpt5001                         60      // uint8_t
#define LOG_fOOnDpt6                            60      // int8_t
#define LOG_fOOnDpt7                            60      // uint16_t
#define LOG_fOOnDpt8                            60      // int16_t
#define LOG_fOOnDpt9                            60      // float (4 Byte)
#define LOG_fOOnDpt12                           60      // uint32_t
#define LOG_fOOnDpt13                           60      // int32_t
#define LOG_fOOnDpt14                           60      // float (4 Byte)
#define LOG_fOOnDpt16                           60      // char*, 14 Byte
#define     LOG_fOOnDpt16Length 14
#define LOG_fOOnDpt17                           60      // 8 Bits, Bit 7-0
#define LOG_fOOnRGB                             60      // 24 Bits, Bit 31-8
#define     LOG_fOOnRGBMask 0xFFFFFF00
#define     LOG_fOOnRGBShift 8
#define LOG_fOOnLedProvider                     64      // 3 Bits, Bit 2-0
#define     LOG_fOOnLedProviderMask 0x07
#define     LOG_fOOnLedProviderShift 0
#define LOG_fOOnLedEffect                       65      // 3 Bits, Bit 2-0
#define     LOG_fOOnLedEffectMask 0x07
#define     LOG_fOOnLedEffectShift 0
#define LOG_fOOnLedDuration                     66      // uint16_t
#define LOG_fOOnPAArea                          60      // 4 Bits, Bit 7-4
#define     LOG_fOOnPAAreaMask 0xF0
#define     LOG_fOOnPAAreaShift 4
#define LOG_fOOnPALine                          60      // 4 Bits, Bit 3-0
#define     LOG_fOOnPALineMask 0x0F
#define     LOG_fOOnPALineShift 0
#define LOG_fOOnPADevice                        61      // uint8_t
#define LOG_fOOnFunction                        60      // 8 Bits, Bit 7-0
#define LOG_fOOnKOKind                          65      // 2 Bits, Bit 7-6
#define     LOG_fOOnKOKindMask 0xC0
#define     LOG_fOOnKOKindShift 6
#define LOG_fOOnKONumber                        60      // uint16_t
#define LOG_fOOnKONumberRel                     60      // int16_t
#define LOG_fOOnKODpt                           62      // 8 Bits, Bit 7-0
#define LOG_fOOnKOSend                          65      // 2 Bits, Bit 5-4
#define     LOG_fOOnKOSendMask 0x30
#define     LOG_fOOnKOSendShift 4
#define LOG_fOOnKOSendNumber                    66      // uint16_t
#define LOG_fOOnKOSendNumberRel                 66      // int16_t
#define LOG_fOOffAll                            74      // 8 Bits, Bit 7-0
#define LOG_fOOffDpt1                           75      // 8 Bits, Bit 7-0
#define LOG_fOOffDpt2                           75      // 8 Bits, Bit 7-0
#define LOG_fOOffDpt3Dir                        75      // 5 Bits, Bit 7-3
#define     LOG_fOOffDpt3DirMask 0xF8
#define     LOG_fOOffDpt3DirShift 3
#define LOG_fOOffDpt3Dim                        75      // 3 Bits, Bit 2-0
#define     LOG_fOOffDpt3DimMask 0x07
#define     LOG_fOOffDpt3DimShift 0
#define LOG_fOOffDpt5                           75      // uint8_t
#define LOG_fOOffDpt5001                        75      // uint8_t
#define LOG_fOOffDpt6                           75      // int8_t
#define LOG_fOOffDpt7                           75      // uint16_t
#define LOG_fOOffDpt8                           75      // int16_t
#define LOG_fOOffDpt9                           75      // float (4 Byte)
#define LOG_fOOffDpt12                          75      // uint32_t
#define LOG_fOOffDpt13                          75      // int32_t
#define LOG_fOOffDpt14                          75      // float (4 Byte)
#define LOG_fOOffDpt16                          75      // char*, 14 Byte
#define     LOG_fOOffDpt16Length 14
#define LOG_fOOffDpt17                          75      // 8 Bits, Bit 7-0
#define LOG_fOOffRGB                            75      // 24 Bits, Bit 31-8
#define     LOG_fOOffRGBMask 0xFFFFFF00
#define     LOG_fOOffRGBShift 8
#define LOG_fOOffLedProvider                    79      // 3 Bits, Bit 2-0
#define     LOG_fOOffLedProviderMask 0x07
#define     LOG_fOOffLedProviderShift 0
#define LOG_fOOffLedEffect                      80      // 3 Bits, Bit 2-0
#define     LOG_fOOffLedEffectMask 0x07
#define     LOG_fOOffLedEffectShift 0
#define LOG_fOOffLedDuration                    81      // uint16_t
#define LOG_fOOffPAArea                         75      // 4 Bits, Bit 7-4
#define     LOG_fOOffPAAreaMask 0xF0
#define     LOG_fOOffPAAreaShift 4
#define LOG_fOOffPALine                         75      // 4 Bits, Bit 3-0
#define     LOG_fOOffPALineMask 0x0F
#define     LOG_fOOffPALineShift 0
#define LOG_fOOffPADevice                       76      // uint8_t
#define LOG_fOOffFunction                       75      // 8 Bits, Bit 7-0
#define LOG_fOOffKOKind                         80      // 2 Bits, Bit 7-6
#define     LOG_fOOffKOKindMask 0xC0
#define     LOG_fOOffKOKindShift 6
#define LOG_fOOffKONumber                       75      // uint16_t
#define LOG_fOOffKONumberRel                    75      // int16_t
#define LOG_fOOffKODpt                          77      // 8 Bits, Bit 7-0
#define LOG_fOOffKOSend                         80      // 2 Bits, Bit 5-4
#define     LOG_fOOffKOSendMask 0x30
#define     LOG_fOOffKOSendShift 4
#define LOG_fOOffKOSendNumber                   81      // uint16_t
#define LOG_fOOffKOSendNumberRel                81      // int16_t

// Zeit bis der Kanal nach einem Neustart aktiv wird
#define ParamLOG_fChannelDelayBase                   ((knx.paramByte(LOG_ParamCalcIndex(LOG_fChannelDelayBase)) & LOG_fChannelDelayBaseMask) >> LOG_fChannelDelayBaseShift)
// Zeit bis der Kanal nach einem Neustart aktiv wird
#define ParamLOG_fChannelDelayTime                   (knx.paramWord(LOG_ParamCalcIndex(LOG_fChannelDelayTime)) & LOG_fChannelDelayTimeMask)
// Zeit bis der Kanal nach einem Neustart aktiv wird (in Millisekunden)
#define ParamLOG_fChannelDelayTimeMS                 (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fChannelDelayTime))))
// Logik-Operation
#define ParamLOG_fLogic                              (PT_Logic)(knx.paramByte(LOG_ParamCalcIndex(LOG_fLogic)))
// Logik auswerten
#define ParamLOG_fCalculate                          (PT_Calculate)(knx.paramByte(LOG_ParamCalcIndex(LOG_fCalculate)) & LOG_fCalculateMask)
// Kanal deaktivieren (zu Testzwecken)
#define ParamLOG_fDisable                            ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fDisable)) & LOG_fDisableMask))
// Tor geht sofort wieder zu
#define ParamLOG_fTGate                              ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTGate)) & LOG_fTGateMask))
// Wert EIN intern weiterleiten
#define ParamLOG_fOInternalOn                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOInternalOn)) & LOG_fOInternalOnMask))
// Wert AUS intern weiterleiten
#define ParamLOG_fOInternalOff                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOInternalOff)) & LOG_fOInternalOffMask))
// Logik sendet ihren Wert weiter
#define ParamLOG_fTrigger                            (knx.paramByte(LOG_ParamCalcIndex(LOG_fTrigger)))
//           Eingang 1
#define ParamLOG_fTriggerE1                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerE1)) & LOG_fTriggerE1Mask))
//           Eingang 2
#define ParamLOG_fTriggerE2                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerE2)) & LOG_fTriggerE2Mask))
//           Interner Eingang 3
#define ParamLOG_fTriggerI1                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerI1)) & LOG_fTriggerI1Mask))
//           Interner Eingang 4
#define ParamLOG_fTriggerI2                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerI2)) & LOG_fTriggerI2Mask))
// Logik sendet ihren Wert weiter
#define ParamLOG_fTriggerTime                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerTime)))
// Beim schließen vom Tor wird
#define ParamLOG_fTriggerGateClose                   (PT_GateTrigger)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerGateClose)) & LOG_fTriggerGateCloseMask) >> LOG_fTriggerGateCloseShift)
// Beim öffnen vom Tor wird
#define ParamLOG_fTriggerGateOpen                    (PT_GateTrigger)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerGateOpen)) & LOG_fTriggerGateOpenMask) >> LOG_fTriggerGateOpenShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1ConvertInt                       (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1ConvertInt)) & LOG_fE1ConvertIntMask) >> LOG_fE1ConvertIntShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1Convert                          (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Convert)) & LOG_fE1ConvertMask) >> LOG_fE1ConvertShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1ConvertFloat                     (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1ConvertFloat)) & LOG_fE1ConvertFloatMask) >> LOG_fE1ConvertFloatShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1ConvertSpecial                   (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1ConvertSpecial)) & LOG_fE1ConvertSpecialMask) >> LOG_fE1ConvertSpecialShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1ConvertBool                      (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1ConvertBool)) & LOG_fE1ConvertBoolMask) >> LOG_fE1ConvertBoolShift)
// Eingang 1
#define ParamLOG_fE1                                 (PT_InputEnable)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1)) & LOG_fE1Mask)
// DPT für Eingang
#define ParamLOG_fE1Dpt                              (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Dpt)))
// Eingang wird gelesen alle
#define ParamLOG_fE1RepeatBase                       ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1RepeatBase)) & LOG_fE1RepeatBaseMask) >> LOG_fE1RepeatBaseShift)
// Eingang wird gelesen alle
#define ParamLOG_fE1RepeatTime                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1RepeatTime)) & LOG_fE1RepeatTimeMask)
// Eingang wird gelesen alle (in Millisekunden)
#define ParamLOG_fE1RepeatTimeMS                     (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fE1RepeatTime))))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fE1OtherKO                          (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1OtherKO)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fE1OtherKORel                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1OtherKORel)))
// Falls Vorbelegung aus dem Speicher nicht möglich oder nicht gewünscht, dann vorbelegen mit
#define ParamLOG_fE1Default                          (PT_InputDefault)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Default)) & LOG_fE1DefaultMask)
// Eingang vorbelegen mit
#define ParamLOG_fE1DefaultExt                       (PT_InputDefault)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1DefaultExt)) & LOG_fE1DefaultExtMask)
// Eingangswert speichern und beim nächsten Neustart als Vorbelegung nutzen?
#define ParamLOG_fE1DefaultEEPROM                    ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1DefaultEEPROM)) & LOG_fE1DefaultEEPROMMask))
// Nur so lange zyklisch lesen, bis erstes Telegramm eingeht
#define ParamLOG_fE1DefaultRepeat                    ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1DefaultRepeat)) & LOG_fE1DefaultRepeatMask))
// Kommunikationsobjekt für Eingang
#define ParamLOG_fE1UseOtherKO                       (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1UseOtherKO)) & LOG_fE1UseOtherKOMask) >> LOG_fE1UseOtherKOShift)
// Von-Wert
#define ParamLOG_fE1LowDelta                         ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDelta)))
// Bis-Wert
#define ParamLOG_fE1HighDelta                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1HighDelta)))
// Von-Wert
#define ParamLOG_fE1LowDeltaFloat                    (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDeltaFloat), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE1HighDeltaFloat                   (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1HighDeltaFloat), Float_Enc_IEEE754Single))
// Von-Wert
#define ParamLOG_fE1LowDeltaDouble                   (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDeltaDouble), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE1HighDeltaDouble                  (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1HighDeltaDouble), Float_Enc_IEEE754Single))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low0Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Valid)) & LOG_fE1Low0ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low1Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Valid)) & LOG_fE1Low1ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low2Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Valid)) & LOG_fE1Low2ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low3Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Valid)) & LOG_fE1Low3ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low4Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Valid)) & LOG_fE1Low4ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low5Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Valid)) & LOG_fE1Low5ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low6Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Valid)) & LOG_fE1Low6ValidMask))
// Eingang ist EIN, wenn Wert gleich
#define ParamLOG_fE1Low0Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low1Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low2Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low3Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt2)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt2Fix                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt2Fix)))
// Eingang ist EIN, wenn Wert gleich
#define ParamLOG_fE1Low0Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt3Dir)) & LOG_fE1Low0Dpt3DirMask) >> LOG_fE1Low0Dpt3DirShift)
// 
#define ParamLOG_fE1Low0Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt3Dim)) & LOG_fE1Low0Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low1Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt3Dir)) & LOG_fE1Low1Dpt3DirMask) >> LOG_fE1Low1Dpt3DirShift)
// 
#define ParamLOG_fE1Low1Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt3Dim)) & LOG_fE1Low1Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low2Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt3Dir)) & LOG_fE1Low2Dpt3DirMask) >> LOG_fE1Low2Dpt3DirShift)
// 
#define ParamLOG_fE1Low2Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt3Dim)) & LOG_fE1Low2Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low3Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt3Dir)) & LOG_fE1Low3Dpt3DirMask) >> LOG_fE1Low3Dpt3DirShift)
// 
#define ParamLOG_fE1Low3Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt3Dim)) & LOG_fE1Low3Dpt3DimMask)
// Eingang ist konstant
#define ParamLOG_fE1LowDpt3FixDir                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt3FixDir)) & LOG_fE1LowDpt3FixDirMask) >> LOG_fE1LowDpt3FixDirShift)
// 
#define ParamLOG_fE1LowDpt3FixDim                    (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt3FixDim)) & LOG_fE1LowDpt3FixDimMask)
// Von-Wert
#define ParamLOG_fE1LowDpt5                          (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt5)))
// Bis-Wert
#define ParamLOG_fE1HighDpt5                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1HighDpt5)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low3Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low4Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low5Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low6Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Dpt5In)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt5Fix                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt5Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt5001                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt5001)))
// Bis-Wert
#define ParamLOG_fE1HighDpt5001                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1HighDpt5001)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low3Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low4Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low5Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low6Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Dpt5xIn)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt5xFix                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt5xFix)))
// Von-Wert
#define ParamLOG_fE1LowDpt6                          ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt6)))
// Bis-Wert
#define ParamLOG_fE1HighDpt6                         ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1HighDpt6)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low3Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low4Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low5Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low6Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Dpt6In)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt6Fix                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt6Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt7                          (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1LowDpt7)))
// Bis-Wert
#define ParamLOG_fE1HighDpt7                         (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1HighDpt7)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low0Dpt7In)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low1Dpt7In)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low2Dpt7In)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt7Fix                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1LowDpt7Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt8                          ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1LowDpt8)))
// Bis-Wert
#define ParamLOG_fE1HighDpt8                         ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1HighDpt8)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low0Dpt8In)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low1Dpt8In)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low2Dpt8In)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt8Fix                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1LowDpt8Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt9                          (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDpt9), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE1HighDpt9                         (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1HighDpt9), Float_Enc_IEEE754Single))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt9Fix                       (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDpt9Fix), Float_Enc_IEEE754Single))
// Von-Wert
#define ParamLOG_fE1LowDpt12                         (knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDpt12)))
// Bis-Wert
#define ParamLOG_fE1HighDpt12                        (knx.paramInt(LOG_ParamCalcIndex(LOG_fE1HighDpt12)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt12Fix                      (knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDpt12Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt13                         ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDpt13)))
// Bis-Wert
#define ParamLOG_fE1HighDpt13                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1HighDpt13)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt13Fix                      ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDpt13Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt14                         (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDpt14), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE1HighDpt14                        (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1HighDpt14), Float_Enc_IEEE754Single))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt14Fix                      (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDpt14Fix), Float_Enc_IEEE754Single))
// Eingang ist EIN bei Szene
#define ParamLOG_fE1Low0Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low1Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low2Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low3Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low4Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low5Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low6Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low7Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low7Dpt17)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt17Fix                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt17Fix)))
// Von-Wert
#define ParamLOG_fE1LowDptRGB                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDptRGB)))
// Bis-Wert
#define ParamLOG_fE1HighDptRGB                       ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1HighDptRGB)))
// Eingang ist konstant
#define ParamLOG_fE1LowDptRGBFix                     ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDptRGBFix)))
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2ConvertInt                       (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2ConvertInt)) & LOG_fE2ConvertIntMask) >> LOG_fE2ConvertIntShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2Convert                          (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Convert)) & LOG_fE2ConvertMask) >> LOG_fE2ConvertShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2ConvertFloat                     (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2ConvertFloat)) & LOG_fE2ConvertFloatMask) >> LOG_fE2ConvertFloatShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2ConvertSpecial                   (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2ConvertSpecial)) & LOG_fE2ConvertSpecialMask) >> LOG_fE2ConvertSpecialShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2ConvertBool                      (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2ConvertBool)) & LOG_fE2ConvertBoolMask) >> LOG_fE2ConvertBoolShift)
// Eingang 2
#define ParamLOG_fE2                                 (PT_InputEnable)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2)) & LOG_fE2Mask)
// DPT für Eingang
#define ParamLOG_fE2Dpt                              (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Dpt)))
// Eingang wird gelesen alle
#define ParamLOG_fE2RepeatBase                       ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2RepeatBase)) & LOG_fE2RepeatBaseMask) >> LOG_fE2RepeatBaseShift)
// Eingang wird gelesen alle
#define ParamLOG_fE2RepeatTime                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2RepeatTime)) & LOG_fE2RepeatTimeMask)
// Eingang wird gelesen alle (in Millisekunden)
#define ParamLOG_fE2RepeatTimeMS                     (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fE2RepeatTime))))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fE2OtherKO                          (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2OtherKO)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fE2OtherKORel                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2OtherKORel)))
// Falls Vorbelegung aus dem Speicher nicht möglich oder nicht gewünscht, dann vorbelegen mit
#define ParamLOG_fE2Default                          (PT_InputDefault)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Default)) & LOG_fE2DefaultMask)
// Eingang vorbelegen mit
#define ParamLOG_fE2DefaultExt                       (PT_InputDefault)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2DefaultExt)) & LOG_fE2DefaultExtMask)
// Eingangswert speichern und beim nächsten Neustart als Vorbelegung nutzen?
#define ParamLOG_fE2DefaultEEPROM                    ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2DefaultEEPROM)) & LOG_fE2DefaultEEPROMMask))
// Nur so lange zyklisch lesen, bis erstes Telegramm eingeht
#define ParamLOG_fE2DefaultRepeat                    ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2DefaultRepeat)) & LOG_fE2DefaultRepeatMask))
// Kommunikationsobjekt für Eingang
#define ParamLOG_fE2UseOtherKO                       (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2UseOtherKO)) & LOG_fE2UseOtherKOMask) >> LOG_fE2UseOtherKOShift)
// Von-Wert
#define ParamLOG_fE2LowDelta                         ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDelta)))
// Bis-Wert
#define ParamLOG_fE2HighDelta                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2HighDelta)))
// Von-Wert
#define ParamLOG_fE2LowDeltaFloat                    (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDeltaFloat), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE2HighDeltaFloat                   (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2HighDeltaFloat), Float_Enc_IEEE754Single))
// Von-Wert
#define ParamLOG_fE2LowDeltaDouble                   (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDeltaDouble), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE2HighDeltaDouble                  (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2HighDeltaDouble), Float_Enc_IEEE754Single))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low0Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Valid)) & LOG_fE2Low0ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low1Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Valid)) & LOG_fE2Low1ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low2Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Valid)) & LOG_fE2Low2ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low3Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Valid)) & LOG_fE2Low3ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low4Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Valid)) & LOG_fE2Low4ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low5Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Valid)) & LOG_fE2Low5ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low6Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Valid)) & LOG_fE2Low6ValidMask))
// Eingang ist EIN, wenn Wert gleich
#define ParamLOG_fE2Low0Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low1Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low2Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low3Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt2)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt2Fix                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt2Fix)))
// Eingang ist EIN, wenn Wert gleich
#define ParamLOG_fE2Low0Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt3Dir)) & LOG_fE2Low0Dpt3DirMask) >> LOG_fE2Low0Dpt3DirShift)
// 
#define ParamLOG_fE2Low0Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt3Dim)) & LOG_fE2Low0Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low1Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt3Dir)) & LOG_fE2Low1Dpt3DirMask) >> LOG_fE2Low1Dpt3DirShift)
// 
#define ParamLOG_fE2Low1Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt3Dim)) & LOG_fE2Low1Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low2Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt3Dir)) & LOG_fE2Low2Dpt3DirMask) >> LOG_fE2Low2Dpt3DirShift)
// 
#define ParamLOG_fE2Low2Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt3Dim)) & LOG_fE2Low2Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low3Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt3Dir)) & LOG_fE2Low3Dpt3DirMask) >> LOG_fE2Low3Dpt3DirShift)
// 
#define ParamLOG_fE2Low3Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt3Dim)) & LOG_fE2Low3Dpt3DimMask)
// Eingang ist konstant
#define ParamLOG_fE2LowDpt3FixDir                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt3FixDir)) & LOG_fE2LowDpt3FixDirMask) >> LOG_fE2LowDpt3FixDirShift)
// 
#define ParamLOG_fE2LowDpt3FixDim                    (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt3FixDim)) & LOG_fE2LowDpt3FixDimMask)
// Von-Wert
#define ParamLOG_fE2LowDpt5                          (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt5)))
// Bis-Wert
#define ParamLOG_fE2HighDpt5                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2HighDpt5)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low3Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low4Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low5Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low6Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Dpt5In)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt5Fix                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt5Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt5001                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt5001)))
// Bis-Wert
#define ParamLOG_fE2HighDpt5001                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2HighDpt5001)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low3Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low4Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low5Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low6Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Dpt5xIn)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt5xFix                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt5xFix)))
// Von-Wert
#define ParamLOG_fE2LowDpt6                          ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt6)))
// Bis-Wert
#define ParamLOG_fE2HighDpt6                         ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2HighDpt6)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low3Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low4Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low5Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low6Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Dpt6In)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt6Fix                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt6Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt7                          (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2LowDpt7)))
// Bis-Wert
#define ParamLOG_fE2HighDpt7                         (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2HighDpt7)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low0Dpt7In)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low1Dpt7In)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low2Dpt7In)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt7Fix                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2LowDpt7Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt8                          ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2LowDpt8)))
// Bis-Wert
#define ParamLOG_fE2HighDpt8                         ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2HighDpt8)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low0Dpt8In)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low1Dpt8In)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low2Dpt8In)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt8Fix                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2LowDpt8Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt9                          (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDpt9), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE2HighDpt9                         (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2HighDpt9), Float_Enc_IEEE754Single))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt9Fix                       (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDpt9Fix), Float_Enc_IEEE754Single))
// Von-Wert
#define ParamLOG_fE2LowDpt12                         (knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDpt12)))
// Bis-Wert
#define ParamLOG_fE2HighDpt12                        (knx.paramInt(LOG_ParamCalcIndex(LOG_fE2HighDpt12)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt12Fix                      (knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDpt12Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt13                         ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDpt13)))
// Bis-Wert
#define ParamLOG_fE2HighDpt13                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2HighDpt13)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt13Fix                      ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDpt13Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt14                         (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDpt14), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE2HighDpt14                        (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2HighDpt14), Float_Enc_IEEE754Single))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt14Fix                      (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDpt14Fix), Float_Enc_IEEE754Single))
// Eingang ist EIN bei Szene
#define ParamLOG_fE2Low0Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low1Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low2Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low3Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low4Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low5Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low6Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low7Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low7Dpt17)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt17Fix                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt17Fix)))
// Von-Wert
#define ParamLOG_fE2LowDptRGB                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDptRGB)))
// Bis-Wert
#define ParamLOG_fE2HighDptRGB                       ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2HighDptRGB)))
// Eingang ist konstant
#define ParamLOG_fE2LowDptRGBFix                     ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDptRGBFix)))
// Zeitbezug
#define ParamLOG_fTd1DuskDawn                        (PT_DuskDawn)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1DuskDawn)) & LOG_fTd1DuskDawnMask) >> LOG_fTd1DuskDawnShift)
// Zeitbezug
#define ParamLOG_fTd2DuskDawn                        (PT_DuskDawn)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2DuskDawn)) & LOG_fTd2DuskDawnMask)
// Zeitbezug
#define ParamLOG_fTd3DuskDawn                        (PT_DuskDawn)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3DuskDawn)) & LOG_fTd3DuskDawnMask) >> LOG_fTd3DuskDawnShift)
// Zeitbezug
#define ParamLOG_fTd4DuskDawn                        (PT_DuskDawn)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4DuskDawn)) & LOG_fTd4DuskDawnMask)
// Zeitbezug
#define ParamLOG_fTd5DuskDawn                        (PT_DuskDawn)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5DuskDawn)) & LOG_fTd5DuskDawnMask) >> LOG_fTd5DuskDawnShift)
// Zeitbezug
#define ParamLOG_fTd6DuskDawn                        (PT_DuskDawn)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6DuskDawn)) & LOG_fTd6DuskDawnMask)
// Zeitbezug
#define ParamLOG_fTd7DuskDawn                        (PT_DuskDawn)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7DuskDawn)) & LOG_fTd7DuskDawnMask) >> LOG_fTd7DuskDawnShift)
// Zeitbezug
#define ParamLOG_fTd8DuskDawn                        (PT_DuskDawn)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8DuskDawn)) & LOG_fTd8DuskDawnMask)
// Typ der Zeitschaltuhr
#define ParamLOG_fTYearDay                           (PT_YearDay)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTYearDay)) & LOG_fTYearDayMask) >> LOG_fTYearDayShift)
// Feiertagsbehandlung
#define ParamLOG_fTHoliday                           (PT_Holiday)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTHoliday)) & LOG_fTHolidayMask) >> LOG_fTHolidayShift)
// Bei Neustart letzte Schaltzeit nachholen
#define ParamLOG_fTRestoreState                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTRestoreState)) & LOG_fTRestoreStateMask) >> LOG_fTRestoreStateShift)
// Urlaubsbehandlung
#define ParamLOG_fTVacation                          (PT_Vacation)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTVacation)) & LOG_fTVacationMask)
// Zahlenwert
#define ParamLOG_fTd1ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1ValueNum)))
// Zahlenwert
#define ParamLOG_fTd2ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2ValueNum)))
// Zahlenwert
#define ParamLOG_fTd3ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3ValueNum)))
// Zahlenwert
#define ParamLOG_fTd4ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4ValueNum)))
// Zahlenwert
#define ParamLOG_fTd5ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5ValueNum)))
// Zahlenwert
#define ParamLOG_fTd6ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6ValueNum)))
// Zahlenwert
#define ParamLOG_fTd7ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7ValueNum)))
// Zahlenwert
#define ParamLOG_fTd8ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8ValueNum)))
// Schaltwert
#define ParamLOG_fTd1Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1Value)) & LOG_fTd1ValueMask))
// Grad
#define ParamLOG_fTd1Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1Degree)) & LOG_fTd1DegreeMask) >> LOG_fTd1DegreeShift)
// Stunde
#define ParamLOG_fTd1HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1HourAbs)) & LOG_fTd1HourAbsMask) >> LOG_fTd1HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd1HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1HourRel)) & LOG_fTd1HourRelMask) >> LOG_fTd1HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd1HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1HourRelShort)) & LOG_fTd1HourRelShortMask) >> LOG_fTd1HourRelShortShift)
// Minute
#define ParamLOG_fTd1MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1MinuteAbs)))
// Minute
#define ParamLOG_fTd1MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1MinuteRel)))
// Wochentag
#define ParamLOG_fTd1Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1Weekday)) & LOG_fTd1WeekdayMask)
// Schaltwert
#define ParamLOG_fTd2Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2Value)) & LOG_fTd2ValueMask))
// Grad
#define ParamLOG_fTd2Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2Degree)) & LOG_fTd2DegreeMask) >> LOG_fTd2DegreeShift)
// Stunde
#define ParamLOG_fTd2HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2HourAbs)) & LOG_fTd2HourAbsMask) >> LOG_fTd2HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd2HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2HourRel)) & LOG_fTd2HourRelMask) >> LOG_fTd2HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd2HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2HourRelShort)) & LOG_fTd2HourRelShortMask) >> LOG_fTd2HourRelShortShift)
// Minute
#define ParamLOG_fTd2MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2MinuteAbs)))
// Minute
#define ParamLOG_fTd2MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2MinuteRel)))
// Wochentag
#define ParamLOG_fTd2Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2Weekday)) & LOG_fTd2WeekdayMask)
// Schaltwert
#define ParamLOG_fTd3Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3Value)) & LOG_fTd3ValueMask))
// Grad
#define ParamLOG_fTd3Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3Degree)) & LOG_fTd3DegreeMask) >> LOG_fTd3DegreeShift)
// Stunde
#define ParamLOG_fTd3HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3HourAbs)) & LOG_fTd3HourAbsMask) >> LOG_fTd3HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd3HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3HourRel)) & LOG_fTd3HourRelMask) >> LOG_fTd3HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd3HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3HourRelShort)) & LOG_fTd3HourRelShortMask) >> LOG_fTd3HourRelShortShift)
// Minute
#define ParamLOG_fTd3MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3MinuteAbs)))
// Minute
#define ParamLOG_fTd3MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3MinuteRel)))
// Wochentag
#define ParamLOG_fTd3Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3Weekday)) & LOG_fTd3WeekdayMask)
// Schaltwert
#define ParamLOG_fTd4Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4Value)) & LOG_fTd4ValueMask))
// Grad
#define ParamLOG_fTd4Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4Degree)) & LOG_fTd4DegreeMask) >> LOG_fTd4DegreeShift)
// Stunde
#define ParamLOG_fTd4HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4HourAbs)) & LOG_fTd4HourAbsMask) >> LOG_fTd4HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd4HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4HourRel)) & LOG_fTd4HourRelMask) >> LOG_fTd4HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd4HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4HourRelShort)) & LOG_fTd4HourRelShortMask) >> LOG_fTd4HourRelShortShift)
// Minute
#define ParamLOG_fTd4MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4MinuteAbs)))
// Minute
#define ParamLOG_fTd4MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4MinuteRel)))
// Wochentag
#define ParamLOG_fTd4Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4Weekday)) & LOG_fTd4WeekdayMask)
// Schaltwert
#define ParamLOG_fTd5Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5Value)) & LOG_fTd5ValueMask))
// Grad
#define ParamLOG_fTd5Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5Degree)) & LOG_fTd5DegreeMask) >> LOG_fTd5DegreeShift)
// Stunde
#define ParamLOG_fTd5HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5HourAbs)) & LOG_fTd5HourAbsMask) >> LOG_fTd5HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd5HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5HourRel)) & LOG_fTd5HourRelMask) >> LOG_fTd5HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd5HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5HourRelShort)) & LOG_fTd5HourRelShortMask) >> LOG_fTd5HourRelShortShift)
// Minute
#define ParamLOG_fTd5MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5MinuteAbs)))
// Minute
#define ParamLOG_fTd5MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5MinuteRel)))
// Wochentag
#define ParamLOG_fTd5Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5Weekday)) & LOG_fTd5WeekdayMask)
// Schaltwert
#define ParamLOG_fTd6Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6Value)) & LOG_fTd6ValueMask))
// Grad
#define ParamLOG_fTd6Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6Degree)) & LOG_fTd6DegreeMask) >> LOG_fTd6DegreeShift)
// Stunde
#define ParamLOG_fTd6HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6HourAbs)) & LOG_fTd6HourAbsMask) >> LOG_fTd6HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd6HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6HourRel)) & LOG_fTd6HourRelMask) >> LOG_fTd6HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd6HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6HourRelShort)) & LOG_fTd6HourRelShortMask) >> LOG_fTd6HourRelShortShift)
// Minute
#define ParamLOG_fTd6MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6MinuteAbs)))
// Minute
#define ParamLOG_fTd6MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6MinuteRel)))
// Wochentag
#define ParamLOG_fTd6Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6Weekday)) & LOG_fTd6WeekdayMask)
// Schaltwert
#define ParamLOG_fTd7Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7Value)) & LOG_fTd7ValueMask))
// Grad
#define ParamLOG_fTd7Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7Degree)) & LOG_fTd7DegreeMask) >> LOG_fTd7DegreeShift)
// Stunde
#define ParamLOG_fTd7HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7HourAbs)) & LOG_fTd7HourAbsMask) >> LOG_fTd7HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd7HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7HourRel)) & LOG_fTd7HourRelMask) >> LOG_fTd7HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd7HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7HourRelShort)) & LOG_fTd7HourRelShortMask) >> LOG_fTd7HourRelShortShift)
// Minute
#define ParamLOG_fTd7MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7MinuteAbs)))
// Minute
#define ParamLOG_fTd7MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7MinuteRel)))
// Wochentag
#define ParamLOG_fTd7Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7Weekday)) & LOG_fTd7WeekdayMask)
// Schaltwert
#define ParamLOG_fTd8Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8Value)) & LOG_fTd8ValueMask))
// Grad
#define ParamLOG_fTd8Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8Degree)) & LOG_fTd8DegreeMask) >> LOG_fTd8DegreeShift)
// Stunde
#define ParamLOG_fTd8HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8HourAbs)) & LOG_fTd8HourAbsMask) >> LOG_fTd8HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd8HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8HourRel)) & LOG_fTd8HourRelMask) >> LOG_fTd8HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd8HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8HourRelShort)) & LOG_fTd8HourRelShortMask) >> LOG_fTd8HourRelShortShift)
// Minute
#define ParamLOG_fTd8MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8MinuteAbs)))
// Minute
#define ParamLOG_fTd8MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8MinuteRel)))
// Wochentag
#define ParamLOG_fTd8Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8Weekday)) & LOG_fTd8WeekdayMask)
// Mo
#define ParamLOG_fTy1Weekday1                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday1)) & LOG_fTy1Weekday1Mask))
// Di
#define ParamLOG_fTy1Weekday2                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday2)) & LOG_fTy1Weekday2Mask))
// Mi
#define ParamLOG_fTy1Weekday3                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday3)) & LOG_fTy1Weekday3Mask))
// Do
#define ParamLOG_fTy1Weekday4                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday4)) & LOG_fTy1Weekday4Mask))
// Fr
#define ParamLOG_fTy1Weekday5                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday5)) & LOG_fTy1Weekday5Mask))
// Sa
#define ParamLOG_fTy1Weekday6                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday6)) & LOG_fTy1Weekday6Mask))
// So
#define ParamLOG_fTy1Weekday7                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday7)) & LOG_fTy1Weekday7Mask))
// Tag
#define ParamLOG_fTy1Day                             ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Day)) & LOG_fTy1DayMask) >> LOG_fTy1DayShift)
// Wochentag
#define ParamLOG_fTy1IsWeekday                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1IsWeekday)) & LOG_fTy1IsWeekdayMask))
// Monat
#define ParamLOG_fTy1Month                           ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Month)) & LOG_fTy1MonthMask) >> LOG_fTy1MonthShift)
// Mo
#define ParamLOG_fTy2Weekday1                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday1)) & LOG_fTy2Weekday1Mask))
// Di
#define ParamLOG_fTy2Weekday2                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday2)) & LOG_fTy2Weekday2Mask))
// Mi
#define ParamLOG_fTy2Weekday3                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday3)) & LOG_fTy2Weekday3Mask))
// Do
#define ParamLOG_fTy2Weekday4                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday4)) & LOG_fTy2Weekday4Mask))
// Fr
#define ParamLOG_fTy2Weekday5                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday5)) & LOG_fTy2Weekday5Mask))
// Sa
#define ParamLOG_fTy2Weekday6                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday6)) & LOG_fTy2Weekday6Mask))
// So
#define ParamLOG_fTy2Weekday7                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday7)) & LOG_fTy2Weekday7Mask))
// Tag
#define ParamLOG_fTy2Day                             ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Day)) & LOG_fTy2DayMask) >> LOG_fTy2DayShift)
// Wochentag
#define ParamLOG_fTy2IsWeekday                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2IsWeekday)) & LOG_fTy2IsWeekdayMask))
// Monat
#define ParamLOG_fTy2Month                           ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Month)) & LOG_fTy2MonthMask) >> LOG_fTy2MonthShift)
// Mo
#define ParamLOG_fTy3Weekday1                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday1)) & LOG_fTy3Weekday1Mask))
// Di
#define ParamLOG_fTy3Weekday2                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday2)) & LOG_fTy3Weekday2Mask))
// Mi
#define ParamLOG_fTy3Weekday3                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday3)) & LOG_fTy3Weekday3Mask))
// Do
#define ParamLOG_fTy3Weekday4                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday4)) & LOG_fTy3Weekday4Mask))
// Fr
#define ParamLOG_fTy3Weekday5                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday5)) & LOG_fTy3Weekday5Mask))
// Sa
#define ParamLOG_fTy3Weekday6                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday6)) & LOG_fTy3Weekday6Mask))
// So
#define ParamLOG_fTy3Weekday7                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday7)) & LOG_fTy3Weekday7Mask))
// Tag
#define ParamLOG_fTy3Day                             ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Day)) & LOG_fTy3DayMask) >> LOG_fTy3DayShift)
// Wochentag
#define ParamLOG_fTy3IsWeekday                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3IsWeekday)) & LOG_fTy3IsWeekdayMask))
// Monat
#define ParamLOG_fTy3Month                           ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Month)) & LOG_fTy3MonthMask) >> LOG_fTy3MonthShift)
// Mo
#define ParamLOG_fTy4Weekday1                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday1)) & LOG_fTy4Weekday1Mask))
// Di
#define ParamLOG_fTy4Weekday2                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday2)) & LOG_fTy4Weekday2Mask))
// Mi
#define ParamLOG_fTy4Weekday3                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday3)) & LOG_fTy4Weekday3Mask))
// Do
#define ParamLOG_fTy4Weekday4                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday4)) & LOG_fTy4Weekday4Mask))
// Fr
#define ParamLOG_fTy4Weekday5                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday5)) & LOG_fTy4Weekday5Mask))
// Sa
#define ParamLOG_fTy4Weekday6                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday6)) & LOG_fTy4Weekday6Mask))
// So
#define ParamLOG_fTy4Weekday7                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday7)) & LOG_fTy4Weekday7Mask))
// Tag
#define ParamLOG_fTy4Day                             ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Day)) & LOG_fTy4DayMask) >> LOG_fTy4DayShift)
// Wochentag
#define ParamLOG_fTy4IsWeekday                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4IsWeekday)) & LOG_fTy4IsWeekdayMask))
// Monat
#define ParamLOG_fTy4Month                           ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Month)) & LOG_fTy4MonthMask) >> LOG_fTy4MonthShift)
// Interner Eingang 3
#define ParamLOG_fI1                                 (PT_InputEnable)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI1)) & LOG_fI1Mask) >> LOG_fI1Shift)
// Art der Verknüpfung
#define ParamLOG_fI1Kind                             (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI1Kind)) & LOG_fI1KindMask) >> LOG_fI1KindShift)
// Internen Eingang als Trigger nutzen(ist immer logisch EIN)
#define ParamLOG_fI1AsTrigger                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fI1AsTrigger)) & LOG_fI1AsTriggerMask))
// Interner Eingang wird versorgt vom
#define ParamLOG_fI1InternalInputType                (PT_InternalInputType)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI1InternalInputType)) & LOG_fI1InternalInputTypeMask) >> LOG_fI1InternalInputTypeShift)
// Internen Eingang verbinden mit Kanal Nr.
#define ParamLOG_fI1Function                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fI1Function)))
// Internen Eingang verbinden mit Kanal Nr.
#define ParamLOG_fI1FunctionRel                      ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fI1FunctionRel)))
// Statuskanal
#define ParamLOG_fI1StatusLed                        (knx.paramWord(LOG_ParamCalcIndex(LOG_fI1StatusLed)))
// Interner Eingang 4
#define ParamLOG_fI2                                 (PT_InputEnable)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI2)) & LOG_fI2Mask) >> LOG_fI2Shift)
// Art der Verknüpfung
#define ParamLOG_fI2Kind                             (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI2Kind)) & LOG_fI2KindMask) >> LOG_fI2KindShift)
// Internen Eingang als Trigger nutzen(ist immer logisch EIN)
#define ParamLOG_fI2AsTrigger                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fI2AsTrigger)) & LOG_fI2AsTriggerMask))
// Interner Eingang wird versorgt vom
#define ParamLOG_fI2InternalInputType                (PT_InternalInputType)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI2InternalInputType)) & LOG_fI2InternalInputTypeMask) >> LOG_fI2InternalInputTypeShift)
// Internen Eingang verbinden mit Kanal Nr.
#define ParamLOG_fI2Function                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fI2Function)))
// Internen Eingang verbinden mit Kanal Nr.
#define ParamLOG_fI2FunctionRel                      ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fI2FunctionRel)))
// Statuskanal
#define ParamLOG_fI2StatusLed                        (knx.paramWord(LOG_ParamCalcIndex(LOG_fI2StatusLed)))
// Zeit für Treppenlicht
#define ParamLOG_fOStairtimeBase                     ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOStairtimeBase)) & LOG_fOStairtimeBaseMask) >> LOG_fOStairtimeBaseShift)
// Zeit für Treppenlicht
#define ParamLOG_fOStairtimeTime                     (knx.paramWord(LOG_ParamCalcIndex(LOG_fOStairtimeTime)) & LOG_fOStairtimeTimeMask)
// Zeit für Treppenlicht (in Millisekunden)
#define ParamLOG_fOStairtimeTimeMS                   (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fOStairtimeTime))))
// Treppenlicht blinkt im Rhythmus
#define ParamLOG_fOBlinkBase                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOBlinkBase)) & LOG_fOBlinkBaseMask) >> LOG_fOBlinkBaseShift)
// Treppenlicht blinkt im Rhythmus
#define ParamLOG_fOBlinkTime                         (knx.paramWord(LOG_ParamCalcIndex(LOG_fOBlinkTime)) & LOG_fOBlinkTimeMask)
// Treppenlicht blinkt im Rhythmus (in Millisekunden)
#define ParamLOG_fOBlinkTimeMS                       (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fOBlinkTime))))
// EINschalten wird verzögert um
#define ParamLOG_fODelayOnBase                       ((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOnBase)) & LOG_fODelayOnBaseMask) >> LOG_fODelayOnBaseShift)
// EINschalten wird verzögert um
#define ParamLOG_fODelayOnTime                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fODelayOnTime)) & LOG_fODelayOnTimeMask)
// EINschalten wird verzögert um (in Millisekunden)
#define ParamLOG_fODelayOnTimeMS                     (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fODelayOnTime))))
// AUSschalten wird verzögert um
#define ParamLOG_fODelayOffBase                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOffBase)) & LOG_fODelayOffBaseMask) >> LOG_fODelayOffBaseShift)
// AUSschalten wird verzögert um
#define ParamLOG_fODelayOffTime                      (knx.paramWord(LOG_ParamCalcIndex(LOG_fODelayOffTime)) & LOG_fODelayOffTimeMask)
// AUSschalten wird verzögert um (in Millisekunden)
#define ParamLOG_fODelayOffTimeMS                    (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fODelayOffTime))))
// EIN-Telegramm wird wiederholt alle
#define ParamLOG_fORepeatOnBase                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fORepeatOnBase)) & LOG_fORepeatOnBaseMask) >> LOG_fORepeatOnBaseShift)
// EIN-Telegramm wird wiederholt alle
#define ParamLOG_fORepeatOnTime                      (knx.paramWord(LOG_ParamCalcIndex(LOG_fORepeatOnTime)) & LOG_fORepeatOnTimeMask)
// EIN-Telegramm wird wiederholt alle (in Millisekunden)
#define ParamLOG_fORepeatOnTimeMS                    (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fORepeatOnTime))))
// AUS-Telegramm wird wiederholt alle
#define ParamLOG_fORepeatOffBase                     ((knx.paramByte(LOG_ParamCalcIndex(LOG_fORepeatOffBase)) & LOG_fORepeatOffBaseMask) >> LOG_fORepeatOffBaseShift)
// AUS-Telegramm wird wiederholt alle
#define ParamLOG_fORepeatOffTime                     (knx.paramWord(LOG_ParamCalcIndex(LOG_fORepeatOffTime)) & LOG_fORepeatOffTimeMask)
// AUS-Telegramm wird wiederholt alle (in Millisekunden)
#define ParamLOG_fORepeatOffTimeMS                   (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fORepeatOffTime))))
// Ausgang schaltet zeitverzögert
#define ParamLOG_fODelay                             ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fODelay)) & LOG_fODelayMask))
// Erneutes EIN führt zu
#define ParamLOG_fODelayOnRepeat                     (PT_OnOffRepeat)((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOnRepeat)) & LOG_fODelayOnRepeatMask) >> LOG_fODelayOnRepeatShift)
// Darauffolgendes AUS führt zu
#define ParamLOG_fODelayOnReset                      (PT_OnOffReset)((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOnReset)) & LOG_fODelayOnResetMask) >> LOG_fODelayOnResetShift)
// Erneutes AUS führt zu
#define ParamLOG_fODelayOffRepeat                    (PT_OnOffRepeat)((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOffRepeat)) & LOG_fODelayOffRepeatMask) >> LOG_fODelayOffRepeatShift)
// Darauffolgendes EIN führt zu
#define ParamLOG_fODelayOffReset                     (PT_OnOffReset)((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOffReset)) & LOG_fODelayOffResetMask) >> LOG_fODelayOffResetShift)
// Ausgang hat eine Treppenlichtfunktion
#define ParamLOG_fOStair                             ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOStair)) & LOG_fOStairMask))
// Treppenlicht kann verlängert werden
#define ParamLOG_fORetrigger                         ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fORetrigger)) & LOG_fORetriggerMask))
// Treppenlicht kann ausgeschaltet werden
#define ParamLOG_fOStairOff                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOStairOff)) & LOG_fOStairOffMask))
// Ausgang wiederholt zyklisch
#define ParamLOG_fORepeat                            ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fORepeat)) & LOG_fORepeatMask))
// Wiederholungsfilter
#define ParamLOG_fOOutputFilter                      (PT_OutputFilter)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOutputFilter)) & LOG_fOOutputFilterMask) >> LOG_fOOutputFilterShift)
// Sendeverhalten für Ausgang
#define ParamLOG_fOSendOnChange                      (PT_SendOnChange)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOSendOnChange)) & LOG_fOSendOnChangeMask) >> LOG_fOSendOnChangeShift)
// Sperre aktivieren
#define ParamLOG_fOLockEnabled                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockEnabled)) & LOG_fOLockEnabledMask))
// DPT für Ausgang
#define ParamLOG_fODpt                               (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fODpt)))
// Beim Sperren
#define ParamLOG_fOLockTriggerLock                   (PT_LockTrigger)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockTriggerLock)) & LOG_fOLockTriggerLockMask) >> LOG_fOLockTriggerLockShift)
// Beim Entsperren
#define ParamLOG_fOLockTriggerUnlock                 (PT_LockTrigger)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockTriggerUnlock)) & LOG_fOLockTriggerUnlockMask) >> LOG_fOLockTriggerUnlockShift)
// Anschließend die Signalverarbeitung
#define ParamLOG_fOLockResetQueue                    (PT_LockResetQueue)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockResetQueue)) & LOG_fOLockResetQueueMask) >> LOG_fOLockResetQueueShift)
// Art der Verknüpfung
#define ParamLOG_fOLockKind                          (PT_KORelInput)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockKind)) & LOG_fOLockKindMask)
// Sperre verbinden mit Kanal Nr.
#define ParamLOG_fOLockFunction                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockFunction)))
// Sperre verbinden mit Kanal Nr.
#define ParamLOG_fOLockFunctionRel                   ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockFunctionRel)))
// Wert für EIN senden?
#define ParamLOG_fOOnAll                             (PT_OutputSend)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnAll)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt1                            (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt1)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt2                            (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt2)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt3Dir                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt3Dir)) & LOG_fOOnDpt3DirMask) >> LOG_fOOnDpt3DirShift)
// 
#define ParamLOG_fOOnDpt3Dim                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt3Dim)) & LOG_fOOnDpt3DimMask)
//     Wert für EIN senden als 
#define ParamLOG_fOOnDpt5                            (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt5)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt5001                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt5001)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt6                            ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt6)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt7                            (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnDpt7)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt8                            ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnDpt8)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt9                            (knx.paramFloat(LOG_ParamCalcIndex(LOG_fOOnDpt9), Float_Enc_IEEE754Single))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt12                           (knx.paramInt(LOG_ParamCalcIndex(LOG_fOOnDpt12)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt13                           ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fOOnDpt13)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt14                           (knx.paramFloat(LOG_ParamCalcIndex(LOG_fOOnDpt14), Float_Enc_IEEE754Single))
//     Wert für EIN senden als 
#define ParamLOG_fOOnDpt16                           (knx.paramData(LOG_ParamCalcIndex(LOG_fOOnDpt16)))
#define ParamLOG_fOOnDpt16Str                        (knx.paramString(LOG_ParamCalcIndex(LOG_fOOnDpt16), LOG_fOOnDpt16Length))
//     Wert für EIN senden als 
#define ParamLOG_fOOnDpt17                           (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt17)))
//     Wert für EIN senden als (3-Byte-RGB)
#define ParamLOG_fOOnRGB                             ((knx.paramInt(LOG_ParamCalcIndex(LOG_fOOnRGB)) & LOG_fOOnRGBMask) >> LOG_fOOnRGBShift)
//     Status-LED Kanal
#define ParamLOG_fOOnLedProvider                     (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnLedProvider)) & LOG_fOOnLedProviderMask)
//     Status-LED Effekt
#define ParamLOG_fOOnLedEffect                       (PT_StatusLedEffect)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnLedEffect)) & LOG_fOOnLedEffectMask)
//     Status-LED Effektdauer
#define ParamLOG_fOOnLedDuration                     (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnLedDuration)))
// 
#define ParamLOG_fOOnPAArea                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnPAArea)) & LOG_fOOnPAAreaMask) >> LOG_fOOnPAAreaShift)
// 
#define ParamLOG_fOOnPALine                          (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnPALine)) & LOG_fOOnPALineMask)
// 
#define ParamLOG_fOOnPADevice                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnPADevice)))
//     Wert für EIN ermitteln als
#define ParamLOG_fOOnFunction                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnFunction)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOnKOKind                          (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnKOKind)) & LOG_fOOnKOKindMask) >> LOG_fOOnKOKindShift)
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOnKONumber                        (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnKONumber)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOnKONumberRel                     ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnKONumberRel)))
//     DPT des Kommunikationsobjekts
#define ParamLOG_fOOnKODpt                           (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnKODpt)))
//     Wert für EIN an ein zusätzliches    KO senden?
#define ParamLOG_fOOnKOSend                          (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnKOSend)) & LOG_fOOnKOSendMask) >> LOG_fOOnKOSendShift)
//         Nummer des zusätzlichen KO
#define ParamLOG_fOOnKOSendNumber                    (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnKOSendNumber)))
//         Nummer des zusätzlichen KO
#define ParamLOG_fOOnKOSendNumberRel                 ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnKOSendNumberRel)))
// Wert für AUS senden?
#define ParamLOG_fOOffAll                            (PT_OutputSend)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffAll)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt1                           (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt1)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt2                           (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt2)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt3Dir                        ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt3Dir)) & LOG_fOOffDpt3DirMask) >> LOG_fOOffDpt3DirShift)
// 
#define ParamLOG_fOOffDpt3Dim                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt3Dim)) & LOG_fOOffDpt3DimMask)
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt5                           (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt5)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt5001                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt5001)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt6                           ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt6)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt7                           (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffDpt7)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt8                           ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffDpt8)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt9                           (knx.paramFloat(LOG_ParamCalcIndex(LOG_fOOffDpt9), Float_Enc_IEEE754Single))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt12                          (knx.paramInt(LOG_ParamCalcIndex(LOG_fOOffDpt12)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt13                          ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fOOffDpt13)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt14                          (knx.paramFloat(LOG_ParamCalcIndex(LOG_fOOffDpt14), Float_Enc_IEEE754Single))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt16                          (knx.paramData(LOG_ParamCalcIndex(LOG_fOOffDpt16)))
#define ParamLOG_fOOffDpt16Str                       (knx.paramString(LOG_ParamCalcIndex(LOG_fOOffDpt16), LOG_fOOffDpt16Length))
//     Wert für AUS senden als 
#define ParamLOG_fOOffDpt17                          (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt17)))
//     Wert für AUS senden als (3-Byte-RGB)
#define ParamLOG_fOOffRGB                            ((knx.paramInt(LOG_ParamCalcIndex(LOG_fOOffRGB)) & LOG_fOOffRGBMask) >> LOG_fOOffRGBShift)
//     Status-LED-Kanal
#define ParamLOG_fOOffLedProvider                    (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffLedProvider)) & LOG_fOOffLedProviderMask)
//     Status-LED Effekt
#define ParamLOG_fOOffLedEffect                      (PT_StatusLedEffect)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffLedEffect)) & LOG_fOOffLedEffectMask)
//     Status-LED Effektdauer
#define ParamLOG_fOOffLedDuration                    (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffLedDuration)))
// 
#define ParamLOG_fOOffPAArea                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffPAArea)) & LOG_fOOffPAAreaMask) >> LOG_fOOffPAAreaShift)
// 
#define ParamLOG_fOOffPALine                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffPALine)) & LOG_fOOffPALineMask)
// 
#define ParamLOG_fOOffPADevice                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffPADevice)))
//     Wert für AUS ermitteln als
#define ParamLOG_fOOffFunction                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffFunction)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOffKOKind                         (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffKOKind)) & LOG_fOOffKOKindMask) >> LOG_fOOffKOKindShift)
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOffKONumber                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffKONumber)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOffKONumberRel                    ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffKONumberRel)))
//     DPT des Kommunikationsobjekts
#define ParamLOG_fOOffKODpt                          (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffKODpt)))
//     Wert für AUS an ein zusätzliches    KO senden?
#define ParamLOG_fOOffKOSend                         (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffKOSend)) & LOG_fOOffKOSendMask) >> LOG_fOOffKOSendShift)
//         Nummer des zusätzlichen KO
#define ParamLOG_fOOffKOSendNumber                   (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffKOSendNumber)))
//         Nummer des zusätzlichen KO
#define ParamLOG_fOOffKOSendNumberRel                ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffKOSendNumberRel)))

// deprecated
#define LOG_KoOffset 50

// Communication objects per channel (multiple occurrence)
#define LOG_KoBlockOffset 50
#define LOG_KoBlockSize 3

#define LOG_KoCalcNumber(index) (index + LOG_KoBlockOffset + _channelIndex * LOG_KoBlockSize)
#define LOG_KoCalcIndex(number) ((number >= LOG_KoCalcNumber(0) && number < LOG_KoCalcNumber(LOG_KoBlockSize)) ? (number - LOG_KoBlockOffset) % LOG_KoBlockSize : -1)
#define LOG_KoCalcChannel(number) ((number >= LOG_KoBlockOffset && number < LOG_KoBlockOffset + LOG_ChannelCount * LOG_KoBlockSize) ? (number - LOG_KoBlockOffset) / LOG_KoBlockSize : -1)

#define LOG_KoKOfE1 0
#define LOG_KoKOfE2 1
#define LOG_KoKOfO 2

// Eingang 1
#define KoLOG_KOfE1                               (knx.getGroupObject(LOG_KoCalcNumber(LOG_KoKOfE1)))
// Eingang 2
#define KoLOG_KOfE2                               (knx.getGroupObject(LOG_KoCalcNumber(LOG_KoKOfE2)))
// Ausgang
#define KoLOG_KOfO                                (knx.getGroupObject(LOG_KoCalcNumber(LOG_KoKOfO)))

#define FCB_VisibleChannels                     12839      // uint8_t

// Verfügbare Kanäle
#define ParamFCB_VisibleChannels                     (knx.paramByte(FCB_VisibleChannels))

#define FCB_ChannelCount 10

// Parameter per channel
#define FCB_ParamBlockOffset 12840
#define FCB_ParamBlockSize 81
#define FCB_ParamCalcIndex(index) (index + FCB_ParamBlockOffset + _channelIndex * FCB_ParamBlockSize)

#define FCB_CHChannelType                        0      // 8 Bits, Bit 7-0
#define FCB_CHChannelDisabled                    1      // 1 Bit, Bit 7
#define     FCB_CHChannelDisabledMask 0x80
#define     FCB_CHChannelDisabledShift 7
#define FCB_CHLogicKo0D                          2      // 2 Bits, Bit 7-6
#define     FCB_CHLogicKo0DMask 0xC0
#define     FCB_CHLogicKo0DShift 6
#define FCB_CHLogicKo1D                          2      // 2 Bits, Bit 5-4
#define     FCB_CHLogicKo1DMask 0x30
#define     FCB_CHLogicKo1DShift 4
#define FCB_CHLogicKo2D                          2      // 2 Bits, Bit 3-2
#define     FCB_CHLogicKo2DMask 0x0C
#define     FCB_CHLogicKo2DShift 2
#define FCB_CHLogicKo3D                          2      // 2 Bits, Bit 1-0
#define     FCB_CHLogicKo3DMask 0x03
#define     FCB_CHLogicKo3DShift 0
#define FCB_CHLogicKo4D                          3      // 2 Bits, Bit 7-6
#define     FCB_CHLogicKo4DMask 0xC0
#define     FCB_CHLogicKo4DShift 6
#define FCB_CHLogicKo5D                          3      // 2 Bits, Bit 5-4
#define     FCB_CHLogicKo5DMask 0x30
#define     FCB_CHLogicKo5DShift 4
#define FCB_CHLogicKo6D                          3      // 2 Bits, Bit 3-2
#define     FCB_CHLogicKo6DMask 0x0C
#define     FCB_CHLogicKo6DShift 2
#define FCB_CHLogicKo7D                          3      // 2 Bits, Bit 1-0
#define     FCB_CHLogicKo7DMask 0x03
#define     FCB_CHLogicKo7DShift 0
#define FCB_CHLogicKo8D                          4      // 2 Bits, Bit 7-6
#define     FCB_CHLogicKo8DMask 0xC0
#define     FCB_CHLogicKo8DShift 6
#define FCB_CHLogicOutInv                        4      // 1 Bit, Bit 4
#define     FCB_CHLogicOutInvMask 0x10
#define     FCB_CHLogicOutInvShift 4
#define FCB_CHLogicBehavOut                      4      // 1 Bit, Bit 3
#define     FCB_CHLogicBehavOutMask 0x08
#define     FCB_CHLogicBehavOutShift 3
#define FCB_CHLogicBehavKo0                      5      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo0Mask 0xF0
#define     FCB_CHLogicBehavKo0Shift 4
#define FCB_CHLogicBehavKo1                      5      // 4 Bits, Bit 3-0
#define     FCB_CHLogicBehavKo1Mask 0x0F
#define     FCB_CHLogicBehavKo1Shift 0
#define FCB_CHLogicBehavKo2                      6      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo2Mask 0xF0
#define     FCB_CHLogicBehavKo2Shift 4
#define FCB_CHLogicBehavKo3                      6      // 4 Bits, Bit 3-0
#define     FCB_CHLogicBehavKo3Mask 0x0F
#define     FCB_CHLogicBehavKo3Shift 0
#define FCB_CHLogicBehavKo4                      7      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo4Mask 0xF0
#define     FCB_CHLogicBehavKo4Shift 4
#define FCB_CHLogicBehavKo5                      7      // 4 Bits, Bit 3-0
#define     FCB_CHLogicBehavKo5Mask 0x0F
#define     FCB_CHLogicBehavKo5Shift 0
#define FCB_CHLogicBehavKo6                      8      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo6Mask 0xF0
#define     FCB_CHLogicBehavKo6Shift 4
#define FCB_CHLogicBehavKo7                      8      // 4 Bits, Bit 3-0
#define     FCB_CHLogicBehavKo7Mask 0x0F
#define     FCB_CHLogicBehavKo7Shift 0
#define FCB_CHLogicBehavKo8                      9      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo8Mask 0xF0
#define     FCB_CHLogicBehavKo8Shift 4
#define FCB_CHBayesianPrior                     10      // uint8_t
#define FCB_CHBayesianThreshold                 11      // uint8_t
#define FCB_CHBayesianEnableProbOutput          12      // 1 Bit, Bit 7
#define     FCB_CHBayesianEnableProbOutputMask 0x80
#define     FCB_CHBayesianEnableProbOutputShift 7
#define FCB_CHLogicKo0BayesProbTrue             15      // uint8_t
#define FCB_CHLogicKo0BayesProbFalse            16      // uint8_t
#define FCB_CHLogicKo1BayesProbTrue             17      // uint8_t
#define FCB_CHLogicKo1BayesProbFalse            18      // uint8_t
#define FCB_CHLogicKo2BayesProbTrue             19      // uint8_t
#define FCB_CHLogicKo2BayesProbFalse            20      // uint8_t
#define FCB_CHLogicKo3BayesProbTrue             21      // uint8_t
#define FCB_CHLogicKo3BayesProbFalse            22      // uint8_t
#define FCB_CHLogicKo4BayesProbTrue             23      // uint8_t
#define FCB_CHLogicKo4BayesProbFalse            24      // uint8_t
#define FCB_CHLogicKo5BayesProbTrue             25      // uint8_t
#define FCB_CHLogicKo5BayesProbFalse            26      // uint8_t
#define FCB_CHLogicKo6BayesProbTrue             27      // uint8_t
#define FCB_CHLogicKo6BayesProbFalse            28      // uint8_t
#define FCB_CHLogicKo7BayesProbTrue             29      // uint8_t
#define FCB_CHLogicKo7BayesProbFalse            30      // uint8_t
#define FCB_CHLogicKo8BayesProbTrue             31      // uint8_t
#define FCB_CHLogicKo8BayesProbFalse            32      // uint8_t
#define FCB_CHPrioKo0D                           2      // 2 Bits, Bit 7-6
#define     FCB_CHPrioKo0DMask 0xC0
#define     FCB_CHPrioKo0DShift 6
#define FCB_CHPrioKo1D                           2      // 2 Bits, Bit 5-4
#define     FCB_CHPrioKo1DMask 0x30
#define     FCB_CHPrioKo1DShift 4
#define FCB_CHPrioKo2D                           2      // 2 Bits, Bit 3-2
#define     FCB_CHPrioKo2DMask 0x0C
#define     FCB_CHPrioKo2DShift 2
#define FCB_CHPrioKo3D                           2      // 2 Bits, Bit 1-0
#define     FCB_CHPrioKo3DMask 0x03
#define     FCB_CHPrioKo3DShift 0
#define FCB_CHPrioKo4D                           3      // 2 Bits, Bit 7-6
#define     FCB_CHPrioKo4DMask 0xC0
#define     FCB_CHPrioKo4DShift 6
#define FCB_CHPrioKo5D                           3      // 2 Bits, Bit 5-4
#define     FCB_CHPrioKo5DMask 0x30
#define     FCB_CHPrioKo5DShift 4
#define FCB_CHPrioKo6D                           3      // 2 Bits, Bit 3-2
#define     FCB_CHPrioKo6DMask 0x0C
#define     FCB_CHPrioKo6DShift 2
#define FCB_CHPrioKo7D                           3      // 2 Bits, Bit 1-0
#define     FCB_CHPrioKo7DMask 0x03
#define     FCB_CHPrioKo7DShift 0
#define FCB_CHPrioKo8D                           4      // 2 Bits, Bit 7-6
#define     FCB_CHPrioKo8DMask 0xC0
#define     FCB_CHPrioKo8DShift 6
#define FCB_CHPrioOutputType                     4      // 2 Bits, Bit 5-4
#define     FCB_CHPrioOutputTypeMask 0x30
#define     FCB_CHPrioOutputTypeShift 4
#define FCB_CHPrioOutPKo0                        5      // uint8_t
#define FCB_CHPrioOutByteKo0                     5      // uint8_t
#define FCB_CHPrioOutSceneKo0                    5      // uint8_t
#define FCB_CHPrioOutPKo1                        6      // uint8_t
#define FCB_CHPrioOutByteKo1                     6      // uint8_t
#define FCB_CHPrioOutSceneKo1                    6      // uint8_t
#define FCB_CHPrioOutPKo2                        7      // uint8_t
#define FCB_CHPrioOutByteKo2                     7      // uint8_t
#define FCB_CHPrioOutSceneKo2                    7      // uint8_t
#define FCB_CHPrioOutPKo3                        8      // uint8_t
#define FCB_CHPrioOutByteKo3                     8      // uint8_t
#define FCB_CHPrioOutSceneKo3                    8      // uint8_t
#define FCB_CHPrioOutPKo4                        9      // uint8_t
#define FCB_CHPrioOutByteKo4                     9      // uint8_t
#define FCB_CHPrioOutSceneKo4                    9      // uint8_t
#define FCB_CHPrioOutPKo5                       10      // uint8_t
#define FCB_CHPrioOutByteKo5                    10      // uint8_t
#define FCB_CHPrioOutSceneKo5                   10      // uint8_t
#define FCB_CHPrioOutPKo6                       11      // uint8_t
#define FCB_CHPrioOutByteKo6                    11      // uint8_t
#define FCB_CHPrioOutSceneKo6                   11      // uint8_t
#define FCB_CHPrioOutPKo7                       12      // uint8_t
#define FCB_CHPrioOutByteKo7                    12      // uint8_t
#define FCB_CHPrioOutSceneKo7                   12      // uint8_t
#define FCB_CHPrioOutPKo8                       13      // uint8_t
#define FCB_CHPrioOutByteKo8                    13      // uint8_t
#define FCB_CHPrioOutSceneKo8                   13      // uint8_t
#define FCB_CHPrioOutPDefault                   14      // uint8_t
#define FCB_CHPrioOutByteDefault                14      // uint8_t
#define FCB_CHPrioOutSceneDefault               14      // uint8_t
#define FCB_CHPrioBehavKo0                      15      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo0Mask 0xF0
#define     FCB_CHPrioBehavKo0Shift 4
#define FCB_CHPrioBehavKo1                      15      // 4 Bits, Bit 3-0
#define     FCB_CHPrioBehavKo1Mask 0x0F
#define     FCB_CHPrioBehavKo1Shift 0
#define FCB_CHPrioBehavKo2                      16      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo2Mask 0xF0
#define     FCB_CHPrioBehavKo2Shift 4
#define FCB_CHPrioBehavKo3                      16      // 4 Bits, Bit 3-0
#define     FCB_CHPrioBehavKo3Mask 0x0F
#define     FCB_CHPrioBehavKo3Shift 0
#define FCB_CHPrioBehavKo4                      17      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo4Mask 0xF0
#define     FCB_CHPrioBehavKo4Shift 4
#define FCB_CHPrioBehavKo5                      17      // 4 Bits, Bit 3-0
#define     FCB_CHPrioBehavKo5Mask 0x0F
#define     FCB_CHPrioBehavKo5Shift 0
#define FCB_CHPrioBehavKo6                      18      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo6Mask 0xF0
#define     FCB_CHPrioBehavKo6Shift 4
#define FCB_CHPrioBehavKo7                      18      // 4 Bits, Bit 3-0
#define     FCB_CHPrioBehavKo7Mask 0x0F
#define     FCB_CHPrioBehavKo7Shift 0
#define FCB_CHPrioBehavKo8                      19      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo8Mask 0xF0
#define     FCB_CHPrioBehavKo8Shift 4
#define FCB_CHPrioBehavOut                      19      // 1 Bit, Bit 3
#define     FCB_CHPrioBehavOutMask 0x08
#define     FCB_CHPrioBehavOutShift 3
#define FCB_CHAggWeight                          2      // 1 Bit, Bit 7
#define     FCB_CHAggWeightMask 0x80
#define     FCB_CHAggWeightShift 7
#define FCB_CHAggType                            2      // 7 Bits, Bit 6-0
#define     FCB_CHAggTypeMask 0x7F
#define     FCB_CHAggTypeShift 0
#define FCB_CHAggKo0D                            3      // 2 Bits, Bit 7-6
#define     FCB_CHAggKo0DMask 0xC0
#define     FCB_CHAggKo0DShift 6
#define FCB_CHAggKo1D                            3      // 2 Bits, Bit 5-4
#define     FCB_CHAggKo1DMask 0x30
#define     FCB_CHAggKo1DShift 4
#define FCB_CHAggKo2D                            3      // 2 Bits, Bit 3-2
#define     FCB_CHAggKo2DMask 0x0C
#define     FCB_CHAggKo2DShift 2
#define FCB_CHAggKo3D                            3      // 2 Bits, Bit 1-0
#define     FCB_CHAggKo3DMask 0x03
#define     FCB_CHAggKo3DShift 0
#define FCB_CHAggKo4D                            4      // 2 Bits, Bit 7-6
#define     FCB_CHAggKo4DMask 0xC0
#define     FCB_CHAggKo4DShift 6
#define FCB_CHAggKo5D                            4      // 2 Bits, Bit 5-4
#define     FCB_CHAggKo5DMask 0x30
#define     FCB_CHAggKo5DShift 4
#define FCB_CHAggKo6D                            4      // 2 Bits, Bit 3-2
#define     FCB_CHAggKo6DMask 0x0C
#define     FCB_CHAggKo6DShift 2
#define FCB_CHAggKo7D                            4      // 2 Bits, Bit 1-0
#define     FCB_CHAggKo7DMask 0x03
#define     FCB_CHAggKo7DShift 0
#define FCB_CHAggKo8D                            5      // 2 Bits, Bit 7-6
#define     FCB_CHAggKo8DMask 0xC0
#define     FCB_CHAggKo8DShift 6
#define FCB_CHAggBehavOut                        5      // 1 Bit, Bit 5
#define     FCB_CHAggBehavOutMask 0x20
#define     FCB_CHAggBehavOutShift 5
#define FCB_CHAggOutputRounding                  5      // 1 Bit, Bit 3
#define     FCB_CHAggOutputRoundingMask 0x08
#define     FCB_CHAggOutputRoundingShift 3
#define FCB_CHAggOutputOverflow                  5      // 2 Bits, Bit 2-1
#define     FCB_CHAggOutputOverflowMask 0x06
#define     FCB_CHAggOutputOverflowShift 1
#define FCB_CHAggInputDpt                        6      // 8 Bits, Bit 7-0
#define FCB_CHAggOutputDptEff                    7      // 8 Bits, Bit 7-0
#define FCB_CHAggKo0W                            8      // int8_t
#define FCB_CHAggKo1W                            9      // int8_t
#define FCB_CHAggKo2W                           10      // int8_t
#define FCB_CHAggKo3W                           11      // int8_t
#define FCB_CHAggKo4W                           12      // int8_t
#define FCB_CHAggKo5W                           13      // int8_t
#define FCB_CHAggKo6W                           14      // int8_t
#define FCB_CHAggKo7W                           15      // int8_t
#define FCB_CHAggKo8W                           16      // int8_t
#define FCB_CHCountDownTimeStartKo               2      // 4 Bits, Bit 7-4
#define     FCB_CHCountDownTimeStartKoMask 0xF0
#define     FCB_CHCountDownTimeStartKoShift 4
#define FCB_CHCountDownDelayBase                 3      // 2 Bits, Bit 7-6
#define     FCB_CHCountDownDelayBaseMask 0xC0
#define     FCB_CHCountDownDelayBaseShift 6
#define FCB_CHCountDownDelayTime                 3      // 14 Bits, Bit 13-0
#define     FCB_CHCountDownDelayTimeMask 0x3FFF
#define     FCB_CHCountDownDelayTimeShift 0
#define FCB_CHCountDownTimeOffset                5      // 4 Bits, Bit 7-4
#define     FCB_CHCountDownTimeOffsetMask 0xF0
#define     FCB_CHCountDownTimeOffsetShift 4
#define FCB_CHCountDownTrigger                   5      // 4 Bits, Bit 3-0
#define     FCB_CHCountDownTriggerMask 0x0F
#define     FCB_CHCountDownTriggerShift 0
#define FCB_CHCountDownTemplate                  6      // char*, 14 Byte
#define     FCB_CHCountDownTemplateLength 14
#define FCB_CHCountDownTemplate1h               20      // char*, 14 Byte
#define     FCB_CHCountDownTemplate1hLength 14
#define FCB_CHCountDownTemplate1m               34      // char*, 14 Byte
#define     FCB_CHCountDownTemplate1mLength 14
#define FCB_CHCountDownTemplateEnd              48      // char*, 14 Byte
#define     FCB_CHCountDownTemplateEndLength 14
#define FCB_CHCountDownTextPause                62      // char*, 1 Byte
#define     FCB_CHCountDownTextPauseLength 1
#define FCB_CHCountDownTextRun                  63      // char*, 1 Byte
#define     FCB_CHCountDownTextRunLength 1
#define FCB_CHCountDownCounterKo                64      // 4 Bits, Bit 7-4
#define     FCB_CHCountDownCounterKoMask 0xF0
#define     FCB_CHCountDownCounterKoShift 4
#define FCB_CHCountDownTextKo                   64      // 2 Bits, Bit 3-2
#define     FCB_CHCountDownTextKoMask 0x0C
#define     FCB_CHCountDownTextKoShift 2
#define FCB_CHCountDownTemplateStopp            65      // char*, 14 Byte
#define     FCB_CHCountDownTemplateStoppLength 14
#define FCB_CHCountDownMaxDelayBase             79      // 2 Bits, Bit 7-6
#define     FCB_CHCountDownMaxDelayBaseMask 0xC0
#define     FCB_CHCountDownMaxDelayBaseShift 6
#define FCB_CHCountDownMaxDelayTime             79      // 14 Bits, Bit 13-0
#define     FCB_CHCountDownMaxDelayTimeMask 0x3FFF
#define     FCB_CHCountDownMaxDelayTimeShift 0
#define FCB_CHMonitoringValueType                2      // 8 Bits, Bit 7-0
#define FCB_CHMonitoringWDEnabled                3      // 1 Bit, Bit 7
#define     FCB_CHMonitoringWDEnabledMask 0x80
#define     FCB_CHMonitoringWDEnabledShift 7
#define FCB_CHMonitoringWDTTimeoutDelayBase      4      // 2 Bits, Bit 7-6
#define     FCB_CHMonitoringWDTTimeoutDelayBaseMask 0xC0
#define     FCB_CHMonitoringWDTTimeoutDelayBaseShift 6
#define FCB_CHMonitoringWDTTimeoutDelayTime      4      // 14 Bits, Bit 13-0
#define     FCB_CHMonitoringWDTTimeoutDelayTimeMask 0x3FFF
#define     FCB_CHMonitoringWDTTimeoutDelayTimeShift 0
#define FCB_CHMonitoringWDBehavior               6      // 4 Bits, Bit 7-4
#define     FCB_CHMonitoringWDBehaviorMask 0xF0
#define     FCB_CHMonitoringWDBehaviorShift 4
#define FCB_CHMonitoringStart                    6      // 2 Bits, Bit 3-2
#define     FCB_CHMonitoringStartMask 0x0C
#define     FCB_CHMonitoringStartShift 2
#define FCB_CHMonitoringWDDpt1                   7      // 8 Bits, Bit 7-0
#define FCB_CHMonitoringWDDpt5                   7      // uint8_t
#define FCB_CHMonitoringWDDpt5001                7      // uint8_t
#define FCB_CHMonitoringWDDpt6                   7      // int8_t
#define FCB_CHMonitoringWDDpt7                   7      // uint16_t
#define FCB_CHMonitoringWDDpt8                   7      // int16_t
#define FCB_CHMonitoringWDDpt9                   7      // float (4 Byte)
#define FCB_CHMonitoringWDDpt12                  7      // uint32_t
#define FCB_CHMonitoringWDDpt13                  7      // int32_t
#define FCB_CHMonitoringWDDpt14                  7      // float (4 Byte)
#define FCB_CHMonitoringWDDpt16                  7      // char*, 14 Byte
#define     FCB_CHMonitoringWDDpt16Length 14
#define FCB_CHMonitoringMin                     22      // 4 Bits, Bit 7-4
#define     FCB_CHMonitoringMinMask 0xF0
#define     FCB_CHMonitoringMinShift 4
#define FCB_CHMonitoringMinDpt1                 23      // 1 Bit, Bit 7
#define     FCB_CHMonitoringMinDpt1Mask 0x80
#define     FCB_CHMonitoringMinDpt1Shift 7
#define FCB_CHMonitoringMinDpt5                 23      // uint8_t
#define FCB_CHMonitoringMinDpt5001              23      // uint8_t
#define FCB_CHMonitoringMinDpt6                 23      // int8_t
#define FCB_CHMonitoringMinDpt7                 23      // uint16_t
#define FCB_CHMonitoringMinDpt8                 23      // int16_t
#define FCB_CHMonitoringMinDpt9                 23      // float (4 Byte)
#define FCB_CHMonitoringMinDpt12                23      // uint32_t
#define FCB_CHMonitoringMinDpt13                23      // int32_t
#define FCB_CHMonitoringMinDpt14                23      // float (4 Byte)
#define FCB_CHMonitoringMax                     27      // 4 Bits, Bit 7-4
#define     FCB_CHMonitoringMaxMask 0xF0
#define     FCB_CHMonitoringMaxShift 4
#define FCB_CHMonitoringMaxDpt1                 28      // 1 Bit, Bit 7
#define     FCB_CHMonitoringMaxDpt1Mask 0x80
#define     FCB_CHMonitoringMaxDpt1Shift 7
#define FCB_CHMonitoringMaxDpt5                 28      // uint8_t
#define FCB_CHMonitoringMaxDpt5001              28      // uint8_t
#define FCB_CHMonitoringMaxDpt6                 28      // int8_t
#define FCB_CHMonitoringMaxDpt7                 28      // uint16_t
#define FCB_CHMonitoringMaxDpt8                 28      // int16_t
#define FCB_CHMonitoringMaxDpt9                 28      // float (4 Byte)
#define FCB_CHMonitoringMaxDpt12                28      // uint32_t
#define FCB_CHMonitoringMaxDpt13                28      // int32_t
#define FCB_CHMonitoringMaxDpt14                28      // float (4 Byte)
#define FCB_CHMonitoringOutput                  32      // 4 Bits, Bit 7-4
#define     FCB_CHMonitoringOutputMask 0xF0
#define     FCB_CHMonitoringOutputShift 4
#define FCB_CHSelectionValueType                 2      // 8 Bits, Bit 7-0
#define FCB_CHSelectionType                      3      // 8 Bits, Bit 7-0
#define FCB_CHSelectionSwitching                 4      // 4 Bits, Bit 7-4
#define     FCB_CHSelectionSwitchingMask 0xF0
#define     FCB_CHSelectionSwitchingShift 4
#define FCB_CHSelectionStateOutput               4      // 1 Bit, Bit 3
#define     FCB_CHSelectionStateOutputMask 0x08
#define     FCB_CHSelectionStateOutputShift 3
#define FCB_CHBlinkerOnDelayBase                 4      // 2 Bits, Bit 7-6
#define     FCB_CHBlinkerOnDelayBaseMask 0xC0
#define     FCB_CHBlinkerOnDelayBaseShift 6
#define FCB_CHBlinkerOnDelayTime                 4      // 14 Bits, Bit 13-0
#define     FCB_CHBlinkerOnDelayTimeMask 0x3FFF
#define     FCB_CHBlinkerOnDelayTimeShift 0
#define FCB_CHBlinkerOffDelayBase                6      // 2 Bits, Bit 7-6
#define     FCB_CHBlinkerOffDelayBaseMask 0xC0
#define     FCB_CHBlinkerOffDelayBaseShift 6
#define FCB_CHBlinkerOffDelayTime                6      // 14 Bits, Bit 13-0
#define     FCB_CHBlinkerOffDelayTimeMask 0x3FFF
#define     FCB_CHBlinkerOffDelayTimeShift 0
#define FCB_CHBlinkerStart                       8      // 4 Bits, Bit 7-4
#define     FCB_CHBlinkerStartMask 0xF0
#define     FCB_CHBlinkerStartShift 4
#define FCB_CHBlinkerStop                        8      // 4 Bits, Bit 3-0
#define     FCB_CHBlinkerStopMask 0x0F
#define     FCB_CHBlinkerStopShift 0
#define FCB_CHBlinkerBreak                       9      // 4 Bits, Bit 7-4
#define     FCB_CHBlinkerBreakMask 0xF0
#define     FCB_CHBlinkerBreakShift 4
#define FCB_CHBlinkerBreakWithoutBreak           9      // 4 Bits, Bit 7-4
#define     FCB_CHBlinkerBreakWithoutBreakMask 0xF0
#define     FCB_CHBlinkerBreakWithoutBreakShift 4
#define FCB_CHBlinkerOutputDpt                  10      // 8 Bits, Bit 7-0
#define FCB_CHBlinkerOnPercentage               11      // uint8_t
#define FCB_CHBlinkerOffPercentage              12      // uint8_t
#define FCB_CHBlinkerCount                      13      // 8 Bits, Bit 7-0
#define FCB_CHBlinkerStartAnzahl                14      // 1 Bit, Bit 7
#define     FCB_CHBlinkerStartAnzahlMask 0x80
#define     FCB_CHBlinkerStartAnzahlShift 7
#define FCB_CHFormatString                       2      // char*, 28 Byte
#define     FCB_CHFormatStringLength 28
#define FCB_CHFormatOff                         30      // char*, 14 Byte
#define     FCB_CHFormatOffLength 14
#define FCB_CHFormatOn                          44      // char*, 14 Byte
#define     FCB_CHFormatOnLength 14
#define FCB_CHFormatThousand                    58      // char*, 1 Byte
#define     FCB_CHFormatThousandLength 1
#define FCB_CHFormatIn1                         59      // 8 Bits, Bit 7-0
#define FCB_CHFormatRoundFloat1                 60      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRoundFloat1Mask 0xC0
#define     FCB_CHFormatRoundFloat1Shift 6
#define FCB_CHFormatRound1                      60      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRound1Mask 0xC0
#define     FCB_CHFormatRound1Shift 6
#define FCB_CHFCBFormatRound5_1                 60      // 1 Bit, Bit 5
#define     FCB_CHFCBFormatRound5_1Mask 0x20
#define     FCB_CHFCBFormatRound5_1Shift 5
#define FCB_CHFormatDecimalPlaces1              60      // 4 Bits, Bit 3-0
#define     FCB_CHFormatDecimalPlaces1Mask 0x0F
#define     FCB_CHFormatDecimalPlaces1Shift 0
#define FCB_CHFormatSignificant1                60      // 4 Bits, Bit 3-0
#define     FCB_CHFormatSignificant1Mask 0x0F
#define     FCB_CHFormatSignificant1Shift 0
#define FCB_CHFormatFillupPrecomma1             61      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupPrecomma1Mask 0xF0
#define     FCB_CHFormatFillupPrecomma1Shift 4
#define FCB_CHFormatFillupMode1                 61      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupMode1Mask 0xF0
#define     FCB_CHFormatFillupMode1Shift 4
#define FCB_CHFormatFillupAfterComma1           61      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupAfterComma1Mask 0x0F
#define     FCB_CHFormatFillupAfterComma1Shift 0
#define FCB_CHFCBFormatRoundType1               62      // 4 Bits, Bit 7-4
#define     FCB_CHFCBFormatRoundType1Mask 0xF0
#define     FCB_CHFCBFormatRoundType1Shift 4
#define FCB_CHFormatFillupLength1               62      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupLength1Mask 0x0F
#define     FCB_CHFormatFillupLength1Shift 0
#define FCB_CHFormatBit1                        60      // 8 Bits, Bit 7-0
#define FCB_CHFormatIn2                         63      // 8 Bits, Bit 7-0
#define FCB_CHFormatRoundFloat2                 64      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRoundFloat2Mask 0xC0
#define     FCB_CHFormatRoundFloat2Shift 6
#define FCB_CHFormatRound2                      64      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRound2Mask 0xC0
#define     FCB_CHFormatRound2Shift 6
#define FCB_CHFCBFormatRound5_2                 64      // 1 Bit, Bit 5
#define     FCB_CHFCBFormatRound5_2Mask 0x20
#define     FCB_CHFCBFormatRound5_2Shift 5
#define FCB_CHFormatDecimalPlaces2              64      // 4 Bits, Bit 3-0
#define     FCB_CHFormatDecimalPlaces2Mask 0x0F
#define     FCB_CHFormatDecimalPlaces2Shift 0
#define FCB_CHFormatSignificant2                64      // 4 Bits, Bit 3-0
#define     FCB_CHFormatSignificant2Mask 0x0F
#define     FCB_CHFormatSignificant2Shift 0
#define FCB_CHFormatFillupPrecomma2             65      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupPrecomma2Mask 0xF0
#define     FCB_CHFormatFillupPrecomma2Shift 4
#define FCB_CHFormatFillupMode2                 65      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupMode2Mask 0xF0
#define     FCB_CHFormatFillupMode2Shift 4
#define FCB_CHFormatFillupAfterComma2           65      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupAfterComma2Mask 0x0F
#define     FCB_CHFormatFillupAfterComma2Shift 0
#define FCB_CHFCBFormatRoundType2               66      // 4 Bits, Bit 7-4
#define     FCB_CHFCBFormatRoundType2Mask 0xF0
#define     FCB_CHFCBFormatRoundType2Shift 4
#define FCB_CHFormatFillupLength2               66      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupLength2Mask 0x0F
#define     FCB_CHFormatFillupLength2Shift 0
#define FCB_CHFormatBit2                        64      // 8 Bits, Bit 7-0
#define FCB_CHFormatIn3                         67      // 8 Bits, Bit 7-0
#define FCB_CHFormatRoundFloat3                 68      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRoundFloat3Mask 0xC0
#define     FCB_CHFormatRoundFloat3Shift 6
#define FCB_CHFormatRound3                      68      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRound3Mask 0xC0
#define     FCB_CHFormatRound3Shift 6
#define FCB_CHFCBFormatRound5_3                 68      // 1 Bit, Bit 5
#define     FCB_CHFCBFormatRound5_3Mask 0x20
#define     FCB_CHFCBFormatRound5_3Shift 5
#define FCB_CHFormatDecimalPlaces3              68      // 4 Bits, Bit 3-0
#define     FCB_CHFormatDecimalPlaces3Mask 0x0F
#define     FCB_CHFormatDecimalPlaces3Shift 0
#define FCB_CHFormatSignificant3                68      // 4 Bits, Bit 3-0
#define     FCB_CHFormatSignificant3Mask 0x0F
#define     FCB_CHFormatSignificant3Shift 0
#define FCB_CHFormatFillupPrecomma3             69      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupPrecomma3Mask 0xF0
#define     FCB_CHFormatFillupPrecomma3Shift 4
#define FCB_CHFormatFillupMode3                 69      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupMode3Mask 0xF0
#define     FCB_CHFormatFillupMode3Shift 4
#define FCB_CHFormatFillupAfterComma3           69      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupAfterComma3Mask 0x0F
#define     FCB_CHFormatFillupAfterComma3Shift 0
#define FCB_CHFCBFormatRoundType3               70      // 4 Bits, Bit 7-4
#define     FCB_CHFCBFormatRoundType3Mask 0xF0
#define     FCB_CHFCBFormatRoundType3Shift 4
#define FCB_CHFormatFillupLength3               70      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupLength3Mask 0x0F
#define     FCB_CHFormatFillupLength3Shift 0
#define FCB_CHFormatBit3                        68      // 8 Bits, Bit 7-0
#define FCB_CHFormatIn4                         71      // 8 Bits, Bit 7-0
#define FCB_CHFormatRoundFloat4                 72      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRoundFloat4Mask 0xC0
#define     FCB_CHFormatRoundFloat4Shift 6
#define FCB_CHFormatRound4                      72      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRound4Mask 0xC0
#define     FCB_CHFormatRound4Shift 6
#define FCB_CHFCBFormatRound5_4                 72      // 1 Bit, Bit 5
#define     FCB_CHFCBFormatRound5_4Mask 0x20
#define     FCB_CHFCBFormatRound5_4Shift 5
#define FCB_CHFormatDecimalPlaces4              72      // 4 Bits, Bit 3-0
#define     FCB_CHFormatDecimalPlaces4Mask 0x0F
#define     FCB_CHFormatDecimalPlaces4Shift 0
#define FCB_CHFormatSignificant4                72      // 4 Bits, Bit 3-0
#define     FCB_CHFormatSignificant4Mask 0x0F
#define     FCB_CHFormatSignificant4Shift 0
#define FCB_CHFormatFillupPrecomma4             73      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupPrecomma4Mask 0xF0
#define     FCB_CHFormatFillupPrecomma4Shift 4
#define FCB_CHFormatFillupMode4                 73      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupMode4Mask 0xF0
#define     FCB_CHFormatFillupMode4Shift 4
#define FCB_CHFormatFillupAfterComma4           73      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupAfterComma4Mask 0x0F
#define     FCB_CHFormatFillupAfterComma4Shift 0
#define FCB_CHFCBFormatRoundType4               74      // 4 Bits, Bit 7-4
#define     FCB_CHFCBFormatRoundType4Mask 0xF0
#define     FCB_CHFCBFormatRoundType4Shift 4
#define FCB_CHFormatFillupLength4               74      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupLength4Mask 0x0F
#define     FCB_CHFormatFillupLength4Shift 0
#define FCB_CHFormatBit4                        72      // 8 Bits, Bit 7-0

// Type
#define ParamFCB_CHChannelType                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHChannelType)))
// Kanal deaktivieren (zu Testzwecken)
#define ParamFCB_CHChannelDisabled                   ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHChannelDisabled)) & FCB_CHChannelDisabledMask))
// Eingang 1
#define ParamFCB_CHLogicKo0D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo0D)) & FCB_CHLogicKo0DMask) >> FCB_CHLogicKo0DShift)
// Eingang 2
#define ParamFCB_CHLogicKo1D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo1D)) & FCB_CHLogicKo1DMask) >> FCB_CHLogicKo1DShift)
// Eingang 3
#define ParamFCB_CHLogicKo2D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo2D)) & FCB_CHLogicKo2DMask) >> FCB_CHLogicKo2DShift)
// Eingang 4
#define ParamFCB_CHLogicKo3D                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo3D)) & FCB_CHLogicKo3DMask)
// Eingang 5
#define ParamFCB_CHLogicKo4D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo4D)) & FCB_CHLogicKo4DMask) >> FCB_CHLogicKo4DShift)
// Eingang 6
#define ParamFCB_CHLogicKo5D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo5D)) & FCB_CHLogicKo5DMask) >> FCB_CHLogicKo5DShift)
// Eingang 7
#define ParamFCB_CHLogicKo6D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo6D)) & FCB_CHLogicKo6DMask) >> FCB_CHLogicKo6DShift)
// Eingang 8
#define ParamFCB_CHLogicKo7D                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo7D)) & FCB_CHLogicKo7DMask)
// Eingang 9
#define ParamFCB_CHLogicKo8D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo8D)) & FCB_CHLogicKo8DMask) >> FCB_CHLogicKo8DShift)
// Invertiert
#define ParamFCB_CHLogicOutInv                       ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicOutInv)) & FCB_CHLogicOutInvMask))
// Sendeverhalten
#define ParamFCB_CHLogicBehavOut                     ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavOut)) & FCB_CHLogicBehavOutMask))
// Initialisierung
#define ParamFCB_CHLogicBehavKo0                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo0)) & FCB_CHLogicBehavKo0Mask) >> FCB_CHLogicBehavKo0Shift)
// Initialisierung
#define ParamFCB_CHLogicBehavKo1                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo1)) & FCB_CHLogicBehavKo1Mask)
// Initialisierung
#define ParamFCB_CHLogicBehavKo2                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo2)) & FCB_CHLogicBehavKo2Mask) >> FCB_CHLogicBehavKo2Shift)
// Initialisierung
#define ParamFCB_CHLogicBehavKo3                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo3)) & FCB_CHLogicBehavKo3Mask)
// Initialisierung
#define ParamFCB_CHLogicBehavKo4                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo4)) & FCB_CHLogicBehavKo4Mask) >> FCB_CHLogicBehavKo4Shift)
// Initialisierung
#define ParamFCB_CHLogicBehavKo5                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo5)) & FCB_CHLogicBehavKo5Mask)
// Initialisierung
#define ParamFCB_CHLogicBehavKo6                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo6)) & FCB_CHLogicBehavKo6Mask) >> FCB_CHLogicBehavKo6Shift)
// Initialisierung
#define ParamFCB_CHLogicBehavKo7                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo7)) & FCB_CHLogicBehavKo7Mask)
// Initialisierung
#define ParamFCB_CHLogicBehavKo8                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo8)) & FCB_CHLogicBehavKo8Mask) >> FCB_CHLogicBehavKo8Shift)
// Prior-Wahrscheinlichkeit
#define ParamFCB_CHBayesianPrior                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBayesianPrior)))
// Schwellwert für binären Ausgang
#define ParamFCB_CHBayesianThreshold                 (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBayesianThreshold)))
// Wahrscheinlichkeits-Ausgang aktivieren
#define ParamFCB_CHBayesianEnableProbOutput          ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHBayesianEnableProbOutput)) & FCB_CHBayesianEnableProbOutputMask))
// P(A|E_1)
#define ParamFCB_CHLogicKo0BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo0BayesProbTrue)))
// P(A|!E_1)
#define ParamFCB_CHLogicKo0BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo0BayesProbFalse)))
// P(A|E_2)
#define ParamFCB_CHLogicKo1BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo1BayesProbTrue)))
// P(A|!E_2)
#define ParamFCB_CHLogicKo1BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo1BayesProbFalse)))
// P(A|E_3)
#define ParamFCB_CHLogicKo2BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo2BayesProbTrue)))
// P(A|!E_3)
#define ParamFCB_CHLogicKo2BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo2BayesProbFalse)))
// P(A|E_4)
#define ParamFCB_CHLogicKo3BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo3BayesProbTrue)))
// P(A|!E_4)
#define ParamFCB_CHLogicKo3BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo3BayesProbFalse)))
// P(A|E_5)
#define ParamFCB_CHLogicKo4BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo4BayesProbTrue)))
// P(A|!E_5)
#define ParamFCB_CHLogicKo4BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo4BayesProbFalse)))
// P(A|E_6)
#define ParamFCB_CHLogicKo5BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo5BayesProbTrue)))
// P(A|!E_6)
#define ParamFCB_CHLogicKo5BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo5BayesProbFalse)))
// P(A|E_7)
#define ParamFCB_CHLogicKo6BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo6BayesProbTrue)))
// P(A|!E_7)
#define ParamFCB_CHLogicKo6BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo6BayesProbFalse)))
// P(A|E_8)
#define ParamFCB_CHLogicKo7BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo7BayesProbTrue)))
// P(A|!E_8)
#define ParamFCB_CHLogicKo7BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo7BayesProbFalse)))
// P(A|E_9)
#define ParamFCB_CHLogicKo8BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo8BayesProbTrue)))
// P(A|!E_9)
#define ParamFCB_CHLogicKo8BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo8BayesProbFalse)))
// Eingang 1
#define ParamFCB_CHPrioKo0D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo0D)) & FCB_CHPrioKo0DMask) >> FCB_CHPrioKo0DShift)
// Eingang 2
#define ParamFCB_CHPrioKo1D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo1D)) & FCB_CHPrioKo1DMask) >> FCB_CHPrioKo1DShift)
// Eingang 3
#define ParamFCB_CHPrioKo2D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo2D)) & FCB_CHPrioKo2DMask) >> FCB_CHPrioKo2DShift)
// Eingang 4
#define ParamFCB_CHPrioKo3D                          (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo3D)) & FCB_CHPrioKo3DMask)
// Eingang 5
#define ParamFCB_CHPrioKo4D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo4D)) & FCB_CHPrioKo4DMask) >> FCB_CHPrioKo4DShift)
// Eingang 6
#define ParamFCB_CHPrioKo5D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo5D)) & FCB_CHPrioKo5DMask) >> FCB_CHPrioKo5DShift)
// Eingang 7
#define ParamFCB_CHPrioKo6D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo6D)) & FCB_CHPrioKo6DMask) >> FCB_CHPrioKo6DShift)
// Eingang 8
#define ParamFCB_CHPrioKo7D                          (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo7D)) & FCB_CHPrioKo7DMask)
// Eingang 9
#define ParamFCB_CHPrioKo8D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo8D)) & FCB_CHPrioKo8DMask) >> FCB_CHPrioKo8DShift)
// Type
#define ParamFCB_CHPrioOutputType                    ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutputType)) & FCB_CHPrioOutputTypeMask) >> FCB_CHPrioOutputTypeShift)
// Ausgangswert
#define ParamFCB_CHPrioOutPKo0                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo0)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo0                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo0)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo0                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo0)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo1                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo1)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo1                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo1)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo1                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo1)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo2                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo2)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo2                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo2)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo2                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo2)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo3                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo3)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo3                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo3)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo3                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo3)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo4                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo4)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo4                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo4)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo4                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo4)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo5                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo5)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo5                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo5)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo5                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo5)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo6                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo6)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo6                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo6)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo6                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo6)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo7                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo7)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo7                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo7)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo7                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo7)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo8                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo8)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo8                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo8)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo8                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo8)))
// Ausgangswert wenn alle Eingänge AUS
#define ParamFCB_CHPrioOutPDefault                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPDefault)))
// Ausgangswert wenn alle Eingänge AUS
#define ParamFCB_CHPrioOutByteDefault                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteDefault)))
// Ausgangswert Szenennummer wenn alle Eingänge AUS
#define ParamFCB_CHPrioOutSceneDefault               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneDefault)))
// Initialisierung
#define ParamFCB_CHPrioBehavKo0                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo0)) & FCB_CHPrioBehavKo0Mask) >> FCB_CHPrioBehavKo0Shift)
// Initialisierung
#define ParamFCB_CHPrioBehavKo1                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo1)) & FCB_CHPrioBehavKo1Mask)
// Initialisierung
#define ParamFCB_CHPrioBehavKo2                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo2)) & FCB_CHPrioBehavKo2Mask) >> FCB_CHPrioBehavKo2Shift)
// Initialisierung
#define ParamFCB_CHPrioBehavKo3                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo3)) & FCB_CHPrioBehavKo3Mask)
// Initialisierung
#define ParamFCB_CHPrioBehavKo4                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo4)) & FCB_CHPrioBehavKo4Mask) >> FCB_CHPrioBehavKo4Shift)
// Initialisierung
#define ParamFCB_CHPrioBehavKo5                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo5)) & FCB_CHPrioBehavKo5Mask)
// Initialisierung
#define ParamFCB_CHPrioBehavKo6                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo6)) & FCB_CHPrioBehavKo6Mask) >> FCB_CHPrioBehavKo6Shift)
// Initialisierung
#define ParamFCB_CHPrioBehavKo7                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo7)) & FCB_CHPrioBehavKo7Mask)
// Initialisierung
#define ParamFCB_CHPrioBehavKo8                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo8)) & FCB_CHPrioBehavKo8Mask) >> FCB_CHPrioBehavKo8Shift)
// Sendeverhalten
#define ParamFCB_CHPrioBehavOut                      ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavOut)) & FCB_CHPrioBehavOutMask))
// Gewichtung der Eingänge
#define ParamFCB_CHAggWeight                         ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggWeight)) & FCB_CHAggWeightMask))
// Funktion
#define ParamFCB_CHAggType                           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggType)) & FCB_CHAggTypeMask)
// Eingang 1
#define ParamFCB_CHAggKo0D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo0D)) & FCB_CHAggKo0DMask) >> FCB_CHAggKo0DShift)
// Eingang 2
#define ParamFCB_CHAggKo1D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo1D)) & FCB_CHAggKo1DMask) >> FCB_CHAggKo1DShift)
// Eingang 3
#define ParamFCB_CHAggKo2D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo2D)) & FCB_CHAggKo2DMask) >> FCB_CHAggKo2DShift)
// Eingang 4
#define ParamFCB_CHAggKo3D                           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo3D)) & FCB_CHAggKo3DMask)
// Eingang 5
#define ParamFCB_CHAggKo4D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo4D)) & FCB_CHAggKo4DMask) >> FCB_CHAggKo4DShift)
// Eingang 6
#define ParamFCB_CHAggKo5D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo5D)) & FCB_CHAggKo5DMask) >> FCB_CHAggKo5DShift)
// Eingang 7
#define ParamFCB_CHAggKo6D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo6D)) & FCB_CHAggKo6DMask) >> FCB_CHAggKo6DShift)
// Eingang 8
#define ParamFCB_CHAggKo7D                           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo7D)) & FCB_CHAggKo7DMask)
// Eingang 9
#define ParamFCB_CHAggKo8D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo8D)) & FCB_CHAggKo8DMask) >> FCB_CHAggKo8DShift)
// Sendeverhalten
#define ParamFCB_CHAggBehavOut                       ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggBehavOut)) & FCB_CHAggBehavOutMask))
// Rundungsmodus
#define ParamFCB_CHAggOutputRounding                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggOutputRounding)) & FCB_CHAggOutputRoundingMask))
// Bei Überschreiten des Wertebereichs
#define ParamFCB_CHAggOutputOverflow                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggOutputOverflow)) & FCB_CHAggOutputOverflowMask) >> FCB_CHAggOutputOverflowShift)
// Wertetype / DPT
#define ParamFCB_CHAggInputDpt                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggInputDpt)))
// DPT Ausgang
#define ParamFCB_CHAggOutputDptEff                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggOutputDptEff)))
// Gewicht Eingang 1
#define ParamFCB_CHAggKo0W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo0W)))
// Gewicht Eingang 2
#define ParamFCB_CHAggKo1W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo1W)))
// Gewicht Eingang 3
#define ParamFCB_CHAggKo2W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo2W)))
// Gewicht Eingang 4
#define ParamFCB_CHAggKo3W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo3W)))
// Gewicht Eingang 5
#define ParamFCB_CHAggKo4W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo4W)))
// Gewicht Eingang 6
#define ParamFCB_CHAggKo5W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo5W)))
// Gewicht Eingang 7
#define ParamFCB_CHAggKo6W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo6W)))
// Gewicht Eingang 8
#define ParamFCB_CHAggKo7W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo7W)))
// Gewicht Eingang 9
#define ParamFCB_CHAggKo8W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo8W)))
// Start mit Zeit
#define ParamFCB_CHCountDownTimeStartKo              ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownTimeStartKo)) & FCB_CHCountDownTimeStartKoMask) >> FCB_CHCountDownTimeStartKoShift)
// Ablaufzeit Einheit
#define ParamFCB_CHCountDownDelayBase                ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownDelayBase)) & FCB_CHCountDownDelayBaseMask) >> FCB_CHCountDownDelayBaseShift)
// Ablaufzeit
#define ParamFCB_CHCountDownDelayTime                (knx.paramWord(FCB_ParamCalcIndex(FCB_CHCountDownDelayTime)) & FCB_CHCountDownDelayTimeMask)
// Ablaufzeit (in Millisekunden)
#define ParamFCB_CHCountDownDelayTimeMS              (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHCountDownDelayTime))))
// Laufzeit Verringern / Erhöhen
#define ParamFCB_CHCountDownTimeOffset               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownTimeOffset)) & FCB_CHCountDownTimeOffsetMask) >> FCB_CHCountDownTimeOffsetShift)
// Auslöser / Ende
#define ParamFCB_CHCountDownTrigger                  (knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownTrigger)) & FCB_CHCountDownTriggerMask)
// Standard
#define ParamFCB_CHCountDownTemplate                 (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplate)))
#define ParamFCB_CHCountDownTemplateStr              (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplate), FCB_CHCountDownTemplateLength))
// kleiner eine Stunde
#define ParamFCB_CHCountDownTemplate1h               (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplate1h)))
#define ParamFCB_CHCountDownTemplate1hStr            (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplate1h), FCB_CHCountDownTemplate1hLength))
// kleiner eine Minute
#define ParamFCB_CHCountDownTemplate1m               (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplate1m)))
#define ParamFCB_CHCountDownTemplate1mStr            (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplate1m), FCB_CHCountDownTemplate1mLength))
// Ende
#define ParamFCB_CHCountDownTemplateEnd              (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplateEnd)))
#define ParamFCB_CHCountDownTemplateEndStr           (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplateEnd), FCB_CHCountDownTemplateEndLength))
// Pause
#define ParamFCB_CHCountDownTextPause                (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTextPause)))
#define ParamFCB_CHCountDownTextPauseStr             (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTextPause), FCB_CHCountDownTextPauseLength))
// Läuft
#define ParamFCB_CHCountDownTextRun                  (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTextRun)))
#define ParamFCB_CHCountDownTextRunStr               (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTextRun), FCB_CHCountDownTextRunLength))
// Zähler
#define ParamFCB_CHCountDownCounterKo                ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownCounterKo)) & FCB_CHCountDownCounterKoMask) >> FCB_CHCountDownCounterKoShift)
// Text
#define ParamFCB_CHCountDownTextKo                   ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownTextKo)) & FCB_CHCountDownTextKoMask) >> FCB_CHCountDownTextKoShift)
// Stopp
#define ParamFCB_CHCountDownTemplateStopp            (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplateStopp)))
#define ParamFCB_CHCountDownTemplateStoppStr         (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplateStopp), FCB_CHCountDownTemplateStoppLength))
// Maximalzeit Einheit
#define ParamFCB_CHCountDownMaxDelayBase             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownMaxDelayBase)) & FCB_CHCountDownMaxDelayBaseMask) >> FCB_CHCountDownMaxDelayBaseShift)
// Maximalzeit
#define ParamFCB_CHCountDownMaxDelayTime             (knx.paramWord(FCB_ParamCalcIndex(FCB_CHCountDownMaxDelayTime)) & FCB_CHCountDownMaxDelayTimeMask)
// Maximalzeit (in Millisekunden)
#define ParamFCB_CHCountDownMaxDelayTimeMS           (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHCountDownMaxDelayTime))))
// Werttype
#define ParamFCB_CHMonitoringValueType               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringValueType)))
// Zeitüberwachung aktiv
#define ParamFCB_CHMonitoringWDEnabled               ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDEnabled)) & FCB_CHMonitoringWDEnabledMask))
// Watchdog Zeitbasis
#define ParamFCB_CHMonitoringWDTTimeoutDelayBase     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDTTimeoutDelayBase)) & FCB_CHMonitoringWDTTimeoutDelayBaseMask) >> FCB_CHMonitoringWDTTimeoutDelayBaseShift)
// Watchdog Zeit
#define ParamFCB_CHMonitoringWDTTimeoutDelayTime     (knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringWDTTimeoutDelayTime)) & FCB_CHMonitoringWDTTimeoutDelayTimeMask)
// Watchdog Zeit (in Millisekunden)
#define ParamFCB_CHMonitoringWDTTimeoutDelayTimeMS   (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringWDTTimeoutDelayTime))))
// Verhalten bei Zeitüberschreitung
#define ParamFCB_CHMonitoringWDBehavior              ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDBehavior)) & FCB_CHMonitoringWDBehaviorMask) >> FCB_CHMonitoringWDBehaviorShift)
// Verhalten beim Start
#define ParamFCB_CHMonitoringStart                   ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringStart)) & FCB_CHMonitoringStartMask) >> FCB_CHMonitoringStartShift)
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt1                  (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt1)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt5                  (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt5)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt5001               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt5001)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt6                  ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt6)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt7                  (knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt7)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt8                  ((int16_t)knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt8)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt9                  (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt9), Float_Enc_IEEE754Single))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt12                 (knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt12)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt13                 ((int32_t)knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt13)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt14                 (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt14), Float_Enc_IEEE754Single))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt16                 (knx.paramData(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt16)))
#define ParamFCB_CHMonitoringWDDpt16Str              (knx.paramString(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt16), FCB_CHMonitoringWDDpt16Length))
// Verhalten bei Wertunterschreitung
#define ParamFCB_CHMonitoringMin                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMin)) & FCB_CHMonitoringMinMask) >> FCB_CHMonitoringMinShift)
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt1                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt1)) & FCB_CHMonitoringMinDpt1Mask))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt5                 (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt5)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt5001              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt5001)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt6                 ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt6)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt7                 (knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt7)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt8                 ((int16_t)knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt8)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt9                 (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt9), Float_Enc_IEEE754Single))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt12                (knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt12)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt13                ((int32_t)knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt13)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt14                (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt14), Float_Enc_IEEE754Single))
// Verhalten bei Wertüberschreitung
#define ParamFCB_CHMonitoringMax                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMax)) & FCB_CHMonitoringMaxMask) >> FCB_CHMonitoringMaxShift)
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt1                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt1)) & FCB_CHMonitoringMaxDpt1Mask))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt5                 (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt5)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt5001              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt5001)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt6                 ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt6)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt7                 (knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt7)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt8                 ((int16_t)knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt8)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt9                 (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt9), Float_Enc_IEEE754Single))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt12                (knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt12)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt13                ((int32_t)knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt13)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt14                (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt14), Float_Enc_IEEE754Single))
// Sendeverhalten
#define ParamFCB_CHMonitoringOutput                  ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringOutput)) & FCB_CHMonitoringOutputMask) >> FCB_CHMonitoringOutputShift)
// Datentype
#define ParamFCB_CHSelectionValueType                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHSelectionValueType)))
// Anzahl und Typ der Auswahlen (mit gemeinsamen Auswahl-Eingang)
#define ParamFCB_CHSelectionType                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHSelectionType)))
// Bei Umschaltung
#define ParamFCB_CHSelectionSwitching                ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHSelectionSwitching)) & FCB_CHSelectionSwitchingMask) >> FCB_CHSelectionSwitchingShift)
// Auswahl Status Objekt
#define ParamFCB_CHSelectionStateOutput              ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHSelectionStateOutput)) & FCB_CHSelectionStateOutputMask))
// Blinker EIN Zeitbasis
#define ParamFCB_CHBlinkerOnDelayBase                ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOnDelayBase)) & FCB_CHBlinkerOnDelayBaseMask) >> FCB_CHBlinkerOnDelayBaseShift)
// Blinker EIN Zeit
#define ParamFCB_CHBlinkerOnDelayTime                (knx.paramWord(FCB_ParamCalcIndex(FCB_CHBlinkerOnDelayTime)) & FCB_CHBlinkerOnDelayTimeMask)
// Blinker EIN Zeit (in Millisekunden)
#define ParamFCB_CHBlinkerOnDelayTimeMS              (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHBlinkerOnDelayTime))))
// Blinker AUS Zeitbasis
#define ParamFCB_CHBlinkerOffDelayBase               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOffDelayBase)) & FCB_CHBlinkerOffDelayBaseMask) >> FCB_CHBlinkerOffDelayBaseShift)
// Blinker AUS Zeit
#define ParamFCB_CHBlinkerOffDelayTime               (knx.paramWord(FCB_ParamCalcIndex(FCB_CHBlinkerOffDelayTime)) & FCB_CHBlinkerOffDelayTimeMask)
// Blinker AUS Zeit (in Millisekunden)
#define ParamFCB_CHBlinkerOffDelayTimeMS             (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHBlinkerOffDelayTime))))
// Start
#define ParamFCB_CHBlinkerStart                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerStart)) & FCB_CHBlinkerStartMask) >> FCB_CHBlinkerStartShift)
// Ende
#define ParamFCB_CHBlinkerStop                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerStop)) & FCB_CHBlinkerStopMask)
// AUS Telegram am 'Start' Eingang
#define ParamFCB_CHBlinkerBreak                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerBreak)) & FCB_CHBlinkerBreakMask) >> FCB_CHBlinkerBreakShift)
// AUS Telegram am 'Start' Eingang
#define ParamFCB_CHBlinkerBreakWithoutBreak          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerBreakWithoutBreak)) & FCB_CHBlinkerBreakWithoutBreakMask) >> FCB_CHBlinkerBreakWithoutBreakShift)
// Ausgang
#define ParamFCB_CHBlinkerOutputDpt                  (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOutputDpt)))
// Wert für EIN
#define ParamFCB_CHBlinkerOnPercentage               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOnPercentage)))
// Wert für AUS
#define ParamFCB_CHBlinkerOffPercentage              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOffPercentage)))
// Anzahl der Blinkvorgänge
#define ParamFCB_CHBlinkerCount                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerCount)))
// Objekt zum Starten mit Anzahl
#define ParamFCB_CHBlinkerStartAnzahl                ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerStartAnzahl)) & FCB_CHBlinkerStartAnzahlMask))
// Format
#define ParamFCB_CHFormatString                      (knx.paramData(FCB_ParamCalcIndex(FCB_CHFormatString)))
#define ParamFCB_CHFormatStringStr                   (knx.paramString(FCB_ParamCalcIndex(FCB_CHFormatString), FCB_CHFormatStringLength))
// Textbaustein Aus
#define ParamFCB_CHFormatOff                         (knx.paramData(FCB_ParamCalcIndex(FCB_CHFormatOff)))
#define ParamFCB_CHFormatOffStr                      (knx.paramString(FCB_ParamCalcIndex(FCB_CHFormatOff), FCB_CHFormatOffLength))
// Textbaustein Ein
#define ParamFCB_CHFormatOn                          (knx.paramData(FCB_ParamCalcIndex(FCB_CHFormatOn)))
#define ParamFCB_CHFormatOnStr                       (knx.paramString(FCB_ParamCalcIndex(FCB_CHFormatOn), FCB_CHFormatOnLength))
// Tausendertrennzeichen
#define ParamFCB_CHFormatThousand                    (knx.paramData(FCB_ParamCalcIndex(FCB_CHFormatThousand)))
#define ParamFCB_CHFormatThousandStr                 (knx.paramString(FCB_ParamCalcIndex(FCB_CHFormatThousand), FCB_CHFormatThousandLength))
// Datentype
#define ParamFCB_CHFormatIn1                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatIn1)))
// Runden
#define ParamFCB_CHFormatRoundFloat1                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRoundFloat1)) & FCB_CHFormatRoundFloat1Mask) >> FCB_CHFormatRoundFloat1Shift)
// Runden
#define ParamFCB_CHFormatRound1                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRound1)) & FCB_CHFormatRound1Mask) >> FCB_CHFormatRound1Shift)
// Auf 5 Runden
#define ParamFCB_CHFCBFormatRound5_1                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRound5_1)) & FCB_CHFCBFormatRound5_1Mask))
// Stellen
#define ParamFCB_CHFormatDecimalPlaces1              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatDecimalPlaces1)) & FCB_CHFormatDecimalPlaces1Mask)
// Stellenanzahl
#define ParamFCB_CHFormatSignificant1                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatSignificant1)) & FCB_CHFormatSignificant1Mask)
// Auffüllen
#define ParamFCB_CHFormatFillupPrecomma1             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupPrecomma1)) & FCB_CHFormatFillupPrecomma1Mask) >> FCB_CHFormatFillupPrecomma1Shift)
// Auffüllen
#define ParamFCB_CHFormatFillupMode1                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupMode1)) & FCB_CHFormatFillupMode1Mask) >> FCB_CHFormatFillupMode1Shift)
// Auffüllen nach Komma
#define ParamFCB_CHFormatFillupAfterComma1           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupAfterComma1)) & FCB_CHFormatFillupAfterComma1Mask)
// Rundungsart
#define ParamFCB_CHFCBFormatRoundType1               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRoundType1)) & FCB_CHFCBFormatRoundType1Mask) >> FCB_CHFCBFormatRoundType1Shift)
// Stellen
#define ParamFCB_CHFormatFillupLength1               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupLength1)) & FCB_CHFormatFillupLength1Mask)
// Anzeige als
#define ParamFCB_CHFormatBit1                        (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatBit1)))
// Datentype
#define ParamFCB_CHFormatIn2                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatIn2)))
// Runden
#define ParamFCB_CHFormatRoundFloat2                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRoundFloat2)) & FCB_CHFormatRoundFloat2Mask) >> FCB_CHFormatRoundFloat2Shift)
// Runden
#define ParamFCB_CHFormatRound2                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRound2)) & FCB_CHFormatRound2Mask) >> FCB_CHFormatRound2Shift)
// Auf 5 Runden
#define ParamFCB_CHFCBFormatRound5_2                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRound5_2)) & FCB_CHFCBFormatRound5_2Mask))
// Stellen
#define ParamFCB_CHFormatDecimalPlaces2              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatDecimalPlaces2)) & FCB_CHFormatDecimalPlaces2Mask)
// Stellenanzahl
#define ParamFCB_CHFormatSignificant2                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatSignificant2)) & FCB_CHFormatSignificant2Mask)
// Auffüllen
#define ParamFCB_CHFormatFillupPrecomma2             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupPrecomma2)) & FCB_CHFormatFillupPrecomma2Mask) >> FCB_CHFormatFillupPrecomma2Shift)
// Auffüllen
#define ParamFCB_CHFormatFillupMode2                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupMode2)) & FCB_CHFormatFillupMode2Mask) >> FCB_CHFormatFillupMode2Shift)
// Auffüllen nach Komma
#define ParamFCB_CHFormatFillupAfterComma2           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupAfterComma2)) & FCB_CHFormatFillupAfterComma2Mask)
// Rundungsart
#define ParamFCB_CHFCBFormatRoundType2               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRoundType2)) & FCB_CHFCBFormatRoundType2Mask) >> FCB_CHFCBFormatRoundType2Shift)
// Stellen
#define ParamFCB_CHFormatFillupLength2               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupLength2)) & FCB_CHFormatFillupLength2Mask)
// Anzeige als
#define ParamFCB_CHFormatBit2                        (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatBit2)))
// Datentype
#define ParamFCB_CHFormatIn3                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatIn3)))
// Runden
#define ParamFCB_CHFormatRoundFloat3                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRoundFloat3)) & FCB_CHFormatRoundFloat3Mask) >> FCB_CHFormatRoundFloat3Shift)
// Runden
#define ParamFCB_CHFormatRound3                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRound3)) & FCB_CHFormatRound3Mask) >> FCB_CHFormatRound3Shift)
// Auf 5 Runden
#define ParamFCB_CHFCBFormatRound5_3                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRound5_3)) & FCB_CHFCBFormatRound5_3Mask))
// Stellen
#define ParamFCB_CHFormatDecimalPlaces3              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatDecimalPlaces3)) & FCB_CHFormatDecimalPlaces3Mask)
// Stellenanzahl
#define ParamFCB_CHFormatSignificant3                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatSignificant3)) & FCB_CHFormatSignificant3Mask)
// Auffüllen
#define ParamFCB_CHFormatFillupPrecomma3             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupPrecomma3)) & FCB_CHFormatFillupPrecomma3Mask) >> FCB_CHFormatFillupPrecomma3Shift)
// Auffüllen
#define ParamFCB_CHFormatFillupMode3                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupMode3)) & FCB_CHFormatFillupMode3Mask) >> FCB_CHFormatFillupMode3Shift)
// Auffüllen nach Komma
#define ParamFCB_CHFormatFillupAfterComma3           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupAfterComma3)) & FCB_CHFormatFillupAfterComma3Mask)
// Rundungsart
#define ParamFCB_CHFCBFormatRoundType3               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRoundType3)) & FCB_CHFCBFormatRoundType3Mask) >> FCB_CHFCBFormatRoundType3Shift)
// Stellen
#define ParamFCB_CHFormatFillupLength3               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupLength3)) & FCB_CHFormatFillupLength3Mask)
// Anzeige als
#define ParamFCB_CHFormatBit3                        (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatBit3)))
// Datentype
#define ParamFCB_CHFormatIn4                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatIn4)))
// Runden
#define ParamFCB_CHFormatRoundFloat4                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRoundFloat4)) & FCB_CHFormatRoundFloat4Mask) >> FCB_CHFormatRoundFloat4Shift)
// Runden
#define ParamFCB_CHFormatRound4                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRound4)) & FCB_CHFormatRound4Mask) >> FCB_CHFormatRound4Shift)
// Auf 5 Runden
#define ParamFCB_CHFCBFormatRound5_4                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRound5_4)) & FCB_CHFCBFormatRound5_4Mask))
// Stellen
#define ParamFCB_CHFormatDecimalPlaces4              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatDecimalPlaces4)) & FCB_CHFormatDecimalPlaces4Mask)
// Stellenanzahl
#define ParamFCB_CHFormatSignificant4                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatSignificant4)) & FCB_CHFormatSignificant4Mask)
// Auffüllen
#define ParamFCB_CHFormatFillupPrecomma4             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupPrecomma4)) & FCB_CHFormatFillupPrecomma4Mask) >> FCB_CHFormatFillupPrecomma4Shift)
// Auffüllen
#define ParamFCB_CHFormatFillupMode4                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupMode4)) & FCB_CHFormatFillupMode4Mask) >> FCB_CHFormatFillupMode4Shift)
// Auffüllen nach Komma
#define ParamFCB_CHFormatFillupAfterComma4           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupAfterComma4)) & FCB_CHFormatFillupAfterComma4Mask)
// Rundungsart
#define ParamFCB_CHFCBFormatRoundType4               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRoundType4)) & FCB_CHFCBFormatRoundType4Mask) >> FCB_CHFCBFormatRoundType4Shift)
// Stellen
#define ParamFCB_CHFormatFillupLength4               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupLength4)) & FCB_CHFormatFillupLength4Mask)
// Anzeige als
#define ParamFCB_CHFormatBit4                        (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatBit4)))

// deprecated
#define FCB_KoOffset 350

// Communication objects per channel (multiple occurrence)
#define FCB_KoBlockOffset 350
#define FCB_KoBlockSize 10

#define FCB_KoCalcNumber(index) (index + FCB_KoBlockOffset + _channelIndex * FCB_KoBlockSize)
#define FCB_KoCalcIndex(number) ((number >= FCB_KoCalcNumber(0) && number < FCB_KoCalcNumber(FCB_KoBlockSize)) ? (number - FCB_KoBlockOffset) % FCB_KoBlockSize : -1)
#define FCB_KoCalcChannel(number) ((number >= FCB_KoBlockOffset && number < FCB_KoBlockOffset + FCB_ChannelCount * FCB_KoBlockSize) ? (number - FCB_KoBlockOffset) / FCB_KoBlockSize : -1)

#define FCB_KoCHKO0 0
#define FCB_KoCHKO1 1
#define FCB_KoCHKO2 2
#define FCB_KoCHKO3 3
#define FCB_KoCHKO4 4
#define FCB_KoCHKO5 5
#define FCB_KoCHKO6 6
#define FCB_KoCHKO7 7
#define FCB_KoCHKO8 8
#define FCB_KoCHKO9 9

// 
#define KoFCB_CHKO0                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO0)))
// 
#define KoFCB_CHKO1                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO1)))
// 
#define KoFCB_CHKO2                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO2)))
// 
#define KoFCB_CHKO3                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO3)))
// 
#define KoFCB_CHKO4                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO4)))
// 
#define KoFCB_CHKO5                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO5)))
// 
#define KoFCB_CHKO6                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO6)))
// 
#define KoFCB_CHKO7                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO7)))
// 
#define KoFCB_CHKO8                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO8)))
// 
#define KoFCB_CHKO9                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO9)))

#define SAX_Ch1FunctionSel                      13650      // 3 Bits, Bit 7-5
#define     SAX_Ch1FunctionSelMask 0xE0
#define     SAX_Ch1FunctionSelShift 5
#define SAX_Ch1Phase                            13650      // 2 Bits, Bit 1-0
#define     SAX_Ch1PhaseMask 0x03
#define     SAX_Ch1PhaseShift 0
#define SAX_Ch1Function                         13651      // 4 Bits, Bit 7-4
#define     SAX_Ch1FunctionMask 0xF0
#define     SAX_Ch1FunctionShift 4
#define SAX_Ch1PhaseMonitor                     13651      // 1 Bit, Bit 3
#define     SAX_Ch1PhaseMonitorMask 0x08
#define     SAX_Ch1PhaseMonitorShift 3
#define SAX_Ch1RuntimeMode                      13652      // 1 Bit, Bit 7
#define     SAX_Ch1RuntimeModeMask 0x80
#define     SAX_Ch1RuntimeModeShift 7
#define SAX_Ch1AlarmWind                        13652      // 1 Bit, Bit 6
#define     SAX_Ch1AlarmWindMask 0x40
#define     SAX_Ch1AlarmWindShift 6
#define SAX_Ch1AlarmRain                        13652      // 1 Bit, Bit 5
#define     SAX_Ch1AlarmRainMask 0x20
#define     SAX_Ch1AlarmRainShift 5
#define SAX_Ch1AlarmFrost                       13652      // 1 Bit, Bit 4
#define     SAX_Ch1AlarmFrostMask 0x10
#define     SAX_Ch1AlarmFrostShift 4
#define SAX_Ch1AlarmAction                      13652      // 2 Bits, Bit 3-2
#define     SAX_Ch1AlarmActionMask 0x0C
#define     SAX_Ch1AlarmActionShift 2
#define SAX_Ch1LockAction                       13652      // 2 Bits, Bit 1-0
#define     SAX_Ch1LockActionMask 0x03
#define     SAX_Ch1LockActionShift 0
#define SAX_Ch1BusReturnAction                  13653      // 2 Bits, Bit 7-6
#define     SAX_Ch1BusReturnActionMask 0xC0
#define     SAX_Ch1BusReturnActionShift 6
#define SAX_Ch1TimeUp                           13654      // float (4 Byte)
#define SAX_Ch1TimeDown                         13658      // float (4 Byte)
#define SAX_Ch1SlatTime                         13662      // float (4 Byte)
#define SAX_Ch1SlatStep                         13666      // uint8_t
#define SAX_Ch1PauseReverse                     13667      // uint8_t
#define SAX_Ch1EndExtra                         13668      // uint8_t
#define SAX_Ch1CurrentThreshold                 13669      // uint8_t
#define SAX_Ch1TMode                            13653      // 1 Bit, Bit 5
#define     SAX_Ch1TModeMask 0x20
#define     SAX_Ch1TModeShift 5
#define SAX_Ch1TModeByKo                        13653      // 1 Bit, Bit 4
#define     SAX_Ch1TModeByKoMask 0x10
#define     SAX_Ch1TModeByKoShift 4
#define SAX_Ch1TEmergency                       13653      // 2 Bits, Bit 3-2
#define     SAX_Ch1TEmergencyMask 0x0C
#define     SAX_Ch1TEmergencyShift 2
#define SAX_Ch1TContact                         13653      // 1 Bit, Bit 1
#define     SAX_Ch1TContactMask 0x02
#define     SAX_Ch1TContactShift 1
#define SAX_Ch1TSetpoint                        13670      // float (4 Byte)
#define SAX_Ch1THysteresis                      13674      // float (4 Byte)
#define SAX_Ch1TMonitor                         13678      // uint8_t
#define SAX_Ch1TEmergencyPwm                    13679      // uint8_t
#define SAX_Ch1TPwmCycle                        13680      // uint8_t
#define SAX_Ch1TFrost                           13681      // uint8_t
#define SAX_Ch1ForceEnd                         13682      // 2 Bits, Bit 7-6
#define     SAX_Ch1ForceEndMask 0xC0
#define     SAX_Ch1ForceEndShift 6
#define SAX_Ch1LinkMode                         13682      // 3 Bits, Bit 5-3
#define     SAX_Ch1LinkModeMask 0x38
#define     SAX_Ch1LinkModeShift 3
#define SAX_Ch1LinkInit                         13682      // 1 Bit, Bit 2
#define     SAX_Ch1LinkInitMask 0x04
#define     SAX_Ch1LinkInitShift 2
#define SAX_Ch1CountersOn                       13682      // 1 Bit, Bit 1
#define     SAX_Ch1CountersOnMask 0x02
#define     SAX_Ch1CountersOnShift 1
#define SAX_Ch1LoadOn                           13682      // 1 Bit, Bit 0
#define     SAX_Ch1LoadOnMask 0x01
#define     SAX_Ch1LoadOnShift 0
#define SAX_Ch1ForceActive                      13683      // 1 Bit, Bit 7
#define     SAX_Ch1ForceActiveMask 0x80
#define     SAX_Ch1ForceActiveShift 7
#define SAX_Ch1UnderAlarm                       13683      // 1 Bit, Bit 6
#define     SAX_Ch1UnderAlarmMask 0x40
#define     SAX_Ch1UnderAlarmShift 6
#define SAX_Ch1OverAlarm                        13683      // 1 Bit, Bit 5
#define     SAX_Ch1OverAlarmMask 0x20
#define     SAX_Ch1OverAlarmShift 5
#define SAX_Ch1OverOff                          13683      // 1 Bit, Bit 4
#define     SAX_Ch1OverOffMask 0x10
#define     SAX_Ch1OverOffShift 4
#define SAX_Ch1HoursLimit                       13684      // uint16_t
#define SAX_Ch1CyclesLimit                      13686      // uint32_t
#define SAX_Ch1LoadThreshold                    13690      // uint8_t
#define SAX_Ch1UnderThreshold                   13691      // uint16_t
#define SAX_Ch1OverThreshold                    13693      // uint16_t
#define SAX_Ch1AlarmDelay                       13695      // uint8_t
#define SAX_Ch1AutoOn                           13683      // 1 Bit, Bit 3
#define     SAX_Ch1AutoOnMask 0x08
#define     SAX_Ch1AutoOnShift 3
#define SAX_Ch1RestartKo                        13683      // 1 Bit, Bit 2
#define     SAX_Ch1RestartKoMask 0x04
#define     SAX_Ch1RestartKoShift 2
#define SAX_Ch1RestartTime                      13696      // uint16_t
#define SAX_Ch1MeasureOnly                      13683      // 1 Bit, Bit 1
#define     SAX_Ch1MeasureOnlyMask 0x02
#define     SAX_Ch1MeasureOnlyShift 1
#define SAX_Ch1WinOn                            13705      // 1 Bit, Bit 2
#define     SAX_Ch1WinOnMask 0x04
#define     SAX_Ch1WinOnShift 2
#define SAX_Ch1WinTiltOn                        13705      // 1 Bit, Bit 1
#define     SAX_Ch1WinTiltOnMask 0x02
#define     SAX_Ch1WinTiltOnShift 1
#define SAX_Ch1WinOpenInvert                    13705      // 1 Bit, Bit 7
#define     SAX_Ch1WinOpenInvertMask 0x80
#define     SAX_Ch1WinOpenInvertShift 7
#define SAX_Ch1WinTiltInvert                    13705      // 1 Bit, Bit 6
#define     SAX_Ch1WinTiltInvertMask 0x40
#define     SAX_Ch1WinTiltInvertShift 6
#define SAX_Ch1WinOpenPosCtl                    13698      // 2 Bits, Bit 7-6
#define     SAX_Ch1WinOpenPosCtlMask 0xC0
#define     SAX_Ch1WinOpenPosCtlShift 6
#define SAX_Ch1WinOpenSlatCtl                   13698      // 2 Bits, Bit 5-4
#define     SAX_Ch1WinOpenSlatCtlMask 0x30
#define     SAX_Ch1WinOpenSlatCtlShift 4
#define SAX_Ch1WinTiltPosCtl                    13698      // 2 Bits, Bit 3-2
#define     SAX_Ch1WinTiltPosCtlMask 0x0C
#define     SAX_Ch1WinTiltPosCtlShift 2
#define SAX_Ch1WinTiltSlatCtl                   13698      // 2 Bits, Bit 1-0
#define     SAX_Ch1WinTiltSlatCtlMask 0x03
#define     SAX_Ch1WinTiltSlatCtlShift 0
#define SAX_Ch1WinOpenPos                       13699      // uint8_t
#define SAX_Ch1WinOpenSlat                      13700      // uint8_t
#define SAX_Ch1WinTiltPos                       13701      // uint8_t
#define SAX_Ch1WinTiltSlat                      13702      // uint8_t
#define SAX_Ch1WinLockOutOn                     13705      // 1 Bit, Bit 3
#define     SAX_Ch1WinLockOutOnMask 0x08
#define     SAX_Ch1WinLockOutOnShift 3
#define SAX_Ch1WinLockOut                       13703      // uint8_t
#define SAX_Ch1WinWait                          13704      // uint8_t
#define SAX_Ch1WinAfter                         13705      // 2 Bits, Bit 5-4
#define     SAX_Ch1WinAfterMask 0x30
#define     SAX_Ch1WinAfterShift 4
#define SAX_Ch1DsSend                           13708      // 1 Bit, Bit 7
#define     SAX_Ch1DsSendMask 0x80
#define     SAX_Ch1DsSendShift 7
#define SAX_Ch1DsChangePct                      13709      // uint8_t
#define SAX_Ch1DsCyclic                         13710      // uint16_t
#define SAX_Ch1TWinOn                           13706      // 1 Bit, Bit 7
#define     SAX_Ch1TWinOnMask 0x80
#define     SAX_Ch1TWinOnShift 7
#define SAX_Ch1TWinInvert                       13706      // 1 Bit, Bit 6
#define     SAX_Ch1TWinInvertMask 0x40
#define     SAX_Ch1TWinInvertShift 6
#define SAX_Ch1TWinAction                       13706      // 2 Bits, Bit 5-4
#define     SAX_Ch1TWinActionMask 0x30
#define     SAX_Ch1TWinActionShift 4
#define SAX_Ch1TWinDelay                        13707      // uint8_t
#define SAX_Ch2FunctionSel                      13714      // 3 Bits, Bit 7-5
#define     SAX_Ch2FunctionSelMask 0xE0
#define     SAX_Ch2FunctionSelShift 5
#define SAX_Ch2Phase                            13714      // 2 Bits, Bit 1-0
#define     SAX_Ch2PhaseMask 0x03
#define     SAX_Ch2PhaseShift 0
#define SAX_Ch2Function                         13715      // 4 Bits, Bit 7-4
#define     SAX_Ch2FunctionMask 0xF0
#define     SAX_Ch2FunctionShift 4
#define SAX_Ch2PhaseMonitor                     13715      // 1 Bit, Bit 3
#define     SAX_Ch2PhaseMonitorMask 0x08
#define     SAX_Ch2PhaseMonitorShift 3
#define SAX_Ch2RuntimeMode                      13716      // 1 Bit, Bit 7
#define     SAX_Ch2RuntimeModeMask 0x80
#define     SAX_Ch2RuntimeModeShift 7
#define SAX_Ch2AlarmWind                        13716      // 1 Bit, Bit 6
#define     SAX_Ch2AlarmWindMask 0x40
#define     SAX_Ch2AlarmWindShift 6
#define SAX_Ch2AlarmRain                        13716      // 1 Bit, Bit 5
#define     SAX_Ch2AlarmRainMask 0x20
#define     SAX_Ch2AlarmRainShift 5
#define SAX_Ch2AlarmFrost                       13716      // 1 Bit, Bit 4
#define     SAX_Ch2AlarmFrostMask 0x10
#define     SAX_Ch2AlarmFrostShift 4
#define SAX_Ch2AlarmAction                      13716      // 2 Bits, Bit 3-2
#define     SAX_Ch2AlarmActionMask 0x0C
#define     SAX_Ch2AlarmActionShift 2
#define SAX_Ch2LockAction                       13716      // 2 Bits, Bit 1-0
#define     SAX_Ch2LockActionMask 0x03
#define     SAX_Ch2LockActionShift 0
#define SAX_Ch2BusReturnAction                  13717      // 2 Bits, Bit 7-6
#define     SAX_Ch2BusReturnActionMask 0xC0
#define     SAX_Ch2BusReturnActionShift 6
#define SAX_Ch2TimeUp                           13718      // float (4 Byte)
#define SAX_Ch2TimeDown                         13722      // float (4 Byte)
#define SAX_Ch2SlatTime                         13726      // float (4 Byte)
#define SAX_Ch2SlatStep                         13730      // uint8_t
#define SAX_Ch2PauseReverse                     13731      // uint8_t
#define SAX_Ch2EndExtra                         13732      // uint8_t
#define SAX_Ch2CurrentThreshold                 13733      // uint8_t
#define SAX_Ch2TMode                            13717      // 1 Bit, Bit 5
#define     SAX_Ch2TModeMask 0x20
#define     SAX_Ch2TModeShift 5
#define SAX_Ch2TModeByKo                        13717      // 1 Bit, Bit 4
#define     SAX_Ch2TModeByKoMask 0x10
#define     SAX_Ch2TModeByKoShift 4
#define SAX_Ch2TEmergency                       13717      // 2 Bits, Bit 3-2
#define     SAX_Ch2TEmergencyMask 0x0C
#define     SAX_Ch2TEmergencyShift 2
#define SAX_Ch2TContact                         13717      // 1 Bit, Bit 1
#define     SAX_Ch2TContactMask 0x02
#define     SAX_Ch2TContactShift 1
#define SAX_Ch2TSetpoint                        13734      // float (4 Byte)
#define SAX_Ch2THysteresis                      13738      // float (4 Byte)
#define SAX_Ch2TMonitor                         13742      // uint8_t
#define SAX_Ch2TEmergencyPwm                    13743      // uint8_t
#define SAX_Ch2TPwmCycle                        13744      // uint8_t
#define SAX_Ch2TFrost                           13745      // uint8_t
#define SAX_Ch2ForceEnd                         13746      // 2 Bits, Bit 7-6
#define     SAX_Ch2ForceEndMask 0xC0
#define     SAX_Ch2ForceEndShift 6
#define SAX_Ch2LinkMode                         13746      // 3 Bits, Bit 5-3
#define     SAX_Ch2LinkModeMask 0x38
#define     SAX_Ch2LinkModeShift 3
#define SAX_Ch2LinkInit                         13746      // 1 Bit, Bit 2
#define     SAX_Ch2LinkInitMask 0x04
#define     SAX_Ch2LinkInitShift 2
#define SAX_Ch2CountersOn                       13746      // 1 Bit, Bit 1
#define     SAX_Ch2CountersOnMask 0x02
#define     SAX_Ch2CountersOnShift 1
#define SAX_Ch2LoadOn                           13746      // 1 Bit, Bit 0
#define     SAX_Ch2LoadOnMask 0x01
#define     SAX_Ch2LoadOnShift 0
#define SAX_Ch2ForceActive                      13747      // 1 Bit, Bit 7
#define     SAX_Ch2ForceActiveMask 0x80
#define     SAX_Ch2ForceActiveShift 7
#define SAX_Ch2UnderAlarm                       13747      // 1 Bit, Bit 6
#define     SAX_Ch2UnderAlarmMask 0x40
#define     SAX_Ch2UnderAlarmShift 6
#define SAX_Ch2OverAlarm                        13747      // 1 Bit, Bit 5
#define     SAX_Ch2OverAlarmMask 0x20
#define     SAX_Ch2OverAlarmShift 5
#define SAX_Ch2OverOff                          13747      // 1 Bit, Bit 4
#define     SAX_Ch2OverOffMask 0x10
#define     SAX_Ch2OverOffShift 4
#define SAX_Ch2HoursLimit                       13748      // uint16_t
#define SAX_Ch2CyclesLimit                      13750      // uint32_t
#define SAX_Ch2LoadThreshold                    13754      // uint8_t
#define SAX_Ch2UnderThreshold                   13755      // uint16_t
#define SAX_Ch2OverThreshold                    13757      // uint16_t
#define SAX_Ch2AlarmDelay                       13759      // uint8_t
#define SAX_Ch2AutoOn                           13747      // 1 Bit, Bit 3
#define     SAX_Ch2AutoOnMask 0x08
#define     SAX_Ch2AutoOnShift 3
#define SAX_Ch2RestartKo                        13747      // 1 Bit, Bit 2
#define     SAX_Ch2RestartKoMask 0x04
#define     SAX_Ch2RestartKoShift 2
#define SAX_Ch2RestartTime                      13760      // uint16_t
#define SAX_Ch2MeasureOnly                      13747      // 1 Bit, Bit 1
#define     SAX_Ch2MeasureOnlyMask 0x02
#define     SAX_Ch2MeasureOnlyShift 1
#define SAX_Ch2WinOn                            13769      // 1 Bit, Bit 2
#define     SAX_Ch2WinOnMask 0x04
#define     SAX_Ch2WinOnShift 2
#define SAX_Ch2WinTiltOn                        13769      // 1 Bit, Bit 1
#define     SAX_Ch2WinTiltOnMask 0x02
#define     SAX_Ch2WinTiltOnShift 1
#define SAX_Ch2WinOpenInvert                    13769      // 1 Bit, Bit 7
#define     SAX_Ch2WinOpenInvertMask 0x80
#define     SAX_Ch2WinOpenInvertShift 7
#define SAX_Ch2WinTiltInvert                    13769      // 1 Bit, Bit 6
#define     SAX_Ch2WinTiltInvertMask 0x40
#define     SAX_Ch2WinTiltInvertShift 6
#define SAX_Ch2WinOpenPosCtl                    13762      // 2 Bits, Bit 7-6
#define     SAX_Ch2WinOpenPosCtlMask 0xC0
#define     SAX_Ch2WinOpenPosCtlShift 6
#define SAX_Ch2WinOpenSlatCtl                   13762      // 2 Bits, Bit 5-4
#define     SAX_Ch2WinOpenSlatCtlMask 0x30
#define     SAX_Ch2WinOpenSlatCtlShift 4
#define SAX_Ch2WinTiltPosCtl                    13762      // 2 Bits, Bit 3-2
#define     SAX_Ch2WinTiltPosCtlMask 0x0C
#define     SAX_Ch2WinTiltPosCtlShift 2
#define SAX_Ch2WinTiltSlatCtl                   13762      // 2 Bits, Bit 1-0
#define     SAX_Ch2WinTiltSlatCtlMask 0x03
#define     SAX_Ch2WinTiltSlatCtlShift 0
#define SAX_Ch2WinOpenPos                       13763      // uint8_t
#define SAX_Ch2WinOpenSlat                      13764      // uint8_t
#define SAX_Ch2WinTiltPos                       13765      // uint8_t
#define SAX_Ch2WinTiltSlat                      13766      // uint8_t
#define SAX_Ch2WinLockOutOn                     13769      // 1 Bit, Bit 3
#define     SAX_Ch2WinLockOutOnMask 0x08
#define     SAX_Ch2WinLockOutOnShift 3
#define SAX_Ch2WinLockOut                       13767      // uint8_t
#define SAX_Ch2WinWait                          13768      // uint8_t
#define SAX_Ch2WinAfter                         13769      // 2 Bits, Bit 5-4
#define     SAX_Ch2WinAfterMask 0x30
#define     SAX_Ch2WinAfterShift 4
#define SAX_Ch2DsSend                           13772      // 1 Bit, Bit 7
#define     SAX_Ch2DsSendMask 0x80
#define     SAX_Ch2DsSendShift 7
#define SAX_Ch2DsChangePct                      13773      // uint8_t
#define SAX_Ch2DsCyclic                         13774      // uint16_t
#define SAX_Ch2TWinOn                           13770      // 1 Bit, Bit 7
#define     SAX_Ch2TWinOnMask 0x80
#define     SAX_Ch2TWinOnShift 7
#define SAX_Ch2TWinInvert                       13770      // 1 Bit, Bit 6
#define     SAX_Ch2TWinInvertMask 0x40
#define     SAX_Ch2TWinInvertShift 6
#define SAX_Ch2TWinAction                       13770      // 2 Bits, Bit 5-4
#define     SAX_Ch2TWinActionMask 0x30
#define     SAX_Ch2TWinActionShift 4
#define SAX_Ch2TWinDelay                        13771      // uint8_t
#define SAX_Ch3FunctionSel                      13778      // 3 Bits, Bit 7-5
#define     SAX_Ch3FunctionSelMask 0xE0
#define     SAX_Ch3FunctionSelShift 5
#define SAX_Ch3Phase                            13778      // 2 Bits, Bit 1-0
#define     SAX_Ch3PhaseMask 0x03
#define     SAX_Ch3PhaseShift 0
#define SAX_Ch3Function                         13779      // 4 Bits, Bit 7-4
#define     SAX_Ch3FunctionMask 0xF0
#define     SAX_Ch3FunctionShift 4
#define SAX_Ch3PhaseMonitor                     13779      // 1 Bit, Bit 3
#define     SAX_Ch3PhaseMonitorMask 0x08
#define     SAX_Ch3PhaseMonitorShift 3
#define SAX_Ch3RuntimeMode                      13780      // 1 Bit, Bit 7
#define     SAX_Ch3RuntimeModeMask 0x80
#define     SAX_Ch3RuntimeModeShift 7
#define SAX_Ch3AlarmWind                        13780      // 1 Bit, Bit 6
#define     SAX_Ch3AlarmWindMask 0x40
#define     SAX_Ch3AlarmWindShift 6
#define SAX_Ch3AlarmRain                        13780      // 1 Bit, Bit 5
#define     SAX_Ch3AlarmRainMask 0x20
#define     SAX_Ch3AlarmRainShift 5
#define SAX_Ch3AlarmFrost                       13780      // 1 Bit, Bit 4
#define     SAX_Ch3AlarmFrostMask 0x10
#define     SAX_Ch3AlarmFrostShift 4
#define SAX_Ch3AlarmAction                      13780      // 2 Bits, Bit 3-2
#define     SAX_Ch3AlarmActionMask 0x0C
#define     SAX_Ch3AlarmActionShift 2
#define SAX_Ch3LockAction                       13780      // 2 Bits, Bit 1-0
#define     SAX_Ch3LockActionMask 0x03
#define     SAX_Ch3LockActionShift 0
#define SAX_Ch3BusReturnAction                  13781      // 2 Bits, Bit 7-6
#define     SAX_Ch3BusReturnActionMask 0xC0
#define     SAX_Ch3BusReturnActionShift 6
#define SAX_Ch3TimeUp                           13782      // float (4 Byte)
#define SAX_Ch3TimeDown                         13786      // float (4 Byte)
#define SAX_Ch3SlatTime                         13790      // float (4 Byte)
#define SAX_Ch3SlatStep                         13794      // uint8_t
#define SAX_Ch3PauseReverse                     13795      // uint8_t
#define SAX_Ch3EndExtra                         13796      // uint8_t
#define SAX_Ch3CurrentThreshold                 13797      // uint8_t
#define SAX_Ch3TMode                            13781      // 1 Bit, Bit 5
#define     SAX_Ch3TModeMask 0x20
#define     SAX_Ch3TModeShift 5
#define SAX_Ch3TModeByKo                        13781      // 1 Bit, Bit 4
#define     SAX_Ch3TModeByKoMask 0x10
#define     SAX_Ch3TModeByKoShift 4
#define SAX_Ch3TEmergency                       13781      // 2 Bits, Bit 3-2
#define     SAX_Ch3TEmergencyMask 0x0C
#define     SAX_Ch3TEmergencyShift 2
#define SAX_Ch3TContact                         13781      // 1 Bit, Bit 1
#define     SAX_Ch3TContactMask 0x02
#define     SAX_Ch3TContactShift 1
#define SAX_Ch3TSetpoint                        13798      // float (4 Byte)
#define SAX_Ch3THysteresis                      13802      // float (4 Byte)
#define SAX_Ch3TMonitor                         13806      // uint8_t
#define SAX_Ch3TEmergencyPwm                    13807      // uint8_t
#define SAX_Ch3TPwmCycle                        13808      // uint8_t
#define SAX_Ch3TFrost                           13809      // uint8_t
#define SAX_Ch3ForceEnd                         13810      // 2 Bits, Bit 7-6
#define     SAX_Ch3ForceEndMask 0xC0
#define     SAX_Ch3ForceEndShift 6
#define SAX_Ch3LinkMode                         13810      // 3 Bits, Bit 5-3
#define     SAX_Ch3LinkModeMask 0x38
#define     SAX_Ch3LinkModeShift 3
#define SAX_Ch3LinkInit                         13810      // 1 Bit, Bit 2
#define     SAX_Ch3LinkInitMask 0x04
#define     SAX_Ch3LinkInitShift 2
#define SAX_Ch3CountersOn                       13810      // 1 Bit, Bit 1
#define     SAX_Ch3CountersOnMask 0x02
#define     SAX_Ch3CountersOnShift 1
#define SAX_Ch3LoadOn                           13810      // 1 Bit, Bit 0
#define     SAX_Ch3LoadOnMask 0x01
#define     SAX_Ch3LoadOnShift 0
#define SAX_Ch3ForceActive                      13811      // 1 Bit, Bit 7
#define     SAX_Ch3ForceActiveMask 0x80
#define     SAX_Ch3ForceActiveShift 7
#define SAX_Ch3UnderAlarm                       13811      // 1 Bit, Bit 6
#define     SAX_Ch3UnderAlarmMask 0x40
#define     SAX_Ch3UnderAlarmShift 6
#define SAX_Ch3OverAlarm                        13811      // 1 Bit, Bit 5
#define     SAX_Ch3OverAlarmMask 0x20
#define     SAX_Ch3OverAlarmShift 5
#define SAX_Ch3OverOff                          13811      // 1 Bit, Bit 4
#define     SAX_Ch3OverOffMask 0x10
#define     SAX_Ch3OverOffShift 4
#define SAX_Ch3HoursLimit                       13812      // uint16_t
#define SAX_Ch3CyclesLimit                      13814      // uint32_t
#define SAX_Ch3LoadThreshold                    13818      // uint8_t
#define SAX_Ch3UnderThreshold                   13819      // uint16_t
#define SAX_Ch3OverThreshold                    13821      // uint16_t
#define SAX_Ch3AlarmDelay                       13823      // uint8_t
#define SAX_Ch3AutoOn                           13811      // 1 Bit, Bit 3
#define     SAX_Ch3AutoOnMask 0x08
#define     SAX_Ch3AutoOnShift 3
#define SAX_Ch3RestartKo                        13811      // 1 Bit, Bit 2
#define     SAX_Ch3RestartKoMask 0x04
#define     SAX_Ch3RestartKoShift 2
#define SAX_Ch3RestartTime                      13824      // uint16_t
#define SAX_Ch3MeasureOnly                      13811      // 1 Bit, Bit 1
#define     SAX_Ch3MeasureOnlyMask 0x02
#define     SAX_Ch3MeasureOnlyShift 1
#define SAX_Ch3WinOn                            13833      // 1 Bit, Bit 2
#define     SAX_Ch3WinOnMask 0x04
#define     SAX_Ch3WinOnShift 2
#define SAX_Ch3WinTiltOn                        13833      // 1 Bit, Bit 1
#define     SAX_Ch3WinTiltOnMask 0x02
#define     SAX_Ch3WinTiltOnShift 1
#define SAX_Ch3WinOpenInvert                    13833      // 1 Bit, Bit 7
#define     SAX_Ch3WinOpenInvertMask 0x80
#define     SAX_Ch3WinOpenInvertShift 7
#define SAX_Ch3WinTiltInvert                    13833      // 1 Bit, Bit 6
#define     SAX_Ch3WinTiltInvertMask 0x40
#define     SAX_Ch3WinTiltInvertShift 6
#define SAX_Ch3WinOpenPosCtl                    13826      // 2 Bits, Bit 7-6
#define     SAX_Ch3WinOpenPosCtlMask 0xC0
#define     SAX_Ch3WinOpenPosCtlShift 6
#define SAX_Ch3WinOpenSlatCtl                   13826      // 2 Bits, Bit 5-4
#define     SAX_Ch3WinOpenSlatCtlMask 0x30
#define     SAX_Ch3WinOpenSlatCtlShift 4
#define SAX_Ch3WinTiltPosCtl                    13826      // 2 Bits, Bit 3-2
#define     SAX_Ch3WinTiltPosCtlMask 0x0C
#define     SAX_Ch3WinTiltPosCtlShift 2
#define SAX_Ch3WinTiltSlatCtl                   13826      // 2 Bits, Bit 1-0
#define     SAX_Ch3WinTiltSlatCtlMask 0x03
#define     SAX_Ch3WinTiltSlatCtlShift 0
#define SAX_Ch3WinOpenPos                       13827      // uint8_t
#define SAX_Ch3WinOpenSlat                      13828      // uint8_t
#define SAX_Ch3WinTiltPos                       13829      // uint8_t
#define SAX_Ch3WinTiltSlat                      13830      // uint8_t
#define SAX_Ch3WinLockOutOn                     13833      // 1 Bit, Bit 3
#define     SAX_Ch3WinLockOutOnMask 0x08
#define     SAX_Ch3WinLockOutOnShift 3
#define SAX_Ch3WinLockOut                       13831      // uint8_t
#define SAX_Ch3WinWait                          13832      // uint8_t
#define SAX_Ch3WinAfter                         13833      // 2 Bits, Bit 5-4
#define     SAX_Ch3WinAfterMask 0x30
#define     SAX_Ch3WinAfterShift 4
#define SAX_Ch3DsSend                           13836      // 1 Bit, Bit 7
#define     SAX_Ch3DsSendMask 0x80
#define     SAX_Ch3DsSendShift 7
#define SAX_Ch3DsChangePct                      13837      // uint8_t
#define SAX_Ch3DsCyclic                         13838      // uint16_t
#define SAX_Ch3TWinOn                           13834      // 1 Bit, Bit 7
#define     SAX_Ch3TWinOnMask 0x80
#define     SAX_Ch3TWinOnShift 7
#define SAX_Ch3TWinInvert                       13834      // 1 Bit, Bit 6
#define     SAX_Ch3TWinInvertMask 0x40
#define     SAX_Ch3TWinInvertShift 6
#define SAX_Ch3TWinAction                       13834      // 2 Bits, Bit 5-4
#define     SAX_Ch3TWinActionMask 0x30
#define     SAX_Ch3TWinActionShift 4
#define SAX_Ch3TWinDelay                        13835      // uint8_t
#define SAX_Ch4FunctionSel                      13842      // 3 Bits, Bit 7-5
#define     SAX_Ch4FunctionSelMask 0xE0
#define     SAX_Ch4FunctionSelShift 5
#define SAX_Ch4Phase                            13842      // 2 Bits, Bit 1-0
#define     SAX_Ch4PhaseMask 0x03
#define     SAX_Ch4PhaseShift 0
#define SAX_Ch4Function                         13843      // 4 Bits, Bit 7-4
#define     SAX_Ch4FunctionMask 0xF0
#define     SAX_Ch4FunctionShift 4
#define SAX_Ch4PhaseMonitor                     13843      // 1 Bit, Bit 3
#define     SAX_Ch4PhaseMonitorMask 0x08
#define     SAX_Ch4PhaseMonitorShift 3
#define SAX_Ch4RuntimeMode                      13844      // 1 Bit, Bit 7
#define     SAX_Ch4RuntimeModeMask 0x80
#define     SAX_Ch4RuntimeModeShift 7
#define SAX_Ch4AlarmWind                        13844      // 1 Bit, Bit 6
#define     SAX_Ch4AlarmWindMask 0x40
#define     SAX_Ch4AlarmWindShift 6
#define SAX_Ch4AlarmRain                        13844      // 1 Bit, Bit 5
#define     SAX_Ch4AlarmRainMask 0x20
#define     SAX_Ch4AlarmRainShift 5
#define SAX_Ch4AlarmFrost                       13844      // 1 Bit, Bit 4
#define     SAX_Ch4AlarmFrostMask 0x10
#define     SAX_Ch4AlarmFrostShift 4
#define SAX_Ch4AlarmAction                      13844      // 2 Bits, Bit 3-2
#define     SAX_Ch4AlarmActionMask 0x0C
#define     SAX_Ch4AlarmActionShift 2
#define SAX_Ch4LockAction                       13844      // 2 Bits, Bit 1-0
#define     SAX_Ch4LockActionMask 0x03
#define     SAX_Ch4LockActionShift 0
#define SAX_Ch4BusReturnAction                  13845      // 2 Bits, Bit 7-6
#define     SAX_Ch4BusReturnActionMask 0xC0
#define     SAX_Ch4BusReturnActionShift 6
#define SAX_Ch4TimeUp                           13846      // float (4 Byte)
#define SAX_Ch4TimeDown                         13850      // float (4 Byte)
#define SAX_Ch4SlatTime                         13854      // float (4 Byte)
#define SAX_Ch4SlatStep                         13858      // uint8_t
#define SAX_Ch4PauseReverse                     13859      // uint8_t
#define SAX_Ch4EndExtra                         13860      // uint8_t
#define SAX_Ch4CurrentThreshold                 13861      // uint8_t
#define SAX_Ch4TMode                            13845      // 1 Bit, Bit 5
#define     SAX_Ch4TModeMask 0x20
#define     SAX_Ch4TModeShift 5
#define SAX_Ch4TModeByKo                        13845      // 1 Bit, Bit 4
#define     SAX_Ch4TModeByKoMask 0x10
#define     SAX_Ch4TModeByKoShift 4
#define SAX_Ch4TEmergency                       13845      // 2 Bits, Bit 3-2
#define     SAX_Ch4TEmergencyMask 0x0C
#define     SAX_Ch4TEmergencyShift 2
#define SAX_Ch4TContact                         13845      // 1 Bit, Bit 1
#define     SAX_Ch4TContactMask 0x02
#define     SAX_Ch4TContactShift 1
#define SAX_Ch4TSetpoint                        13862      // float (4 Byte)
#define SAX_Ch4THysteresis                      13866      // float (4 Byte)
#define SAX_Ch4TMonitor                         13870      // uint8_t
#define SAX_Ch4TEmergencyPwm                    13871      // uint8_t
#define SAX_Ch4TPwmCycle                        13872      // uint8_t
#define SAX_Ch4TFrost                           13873      // uint8_t
#define SAX_Ch4ForceEnd                         13874      // 2 Bits, Bit 7-6
#define     SAX_Ch4ForceEndMask 0xC0
#define     SAX_Ch4ForceEndShift 6
#define SAX_Ch4LinkMode                         13874      // 3 Bits, Bit 5-3
#define     SAX_Ch4LinkModeMask 0x38
#define     SAX_Ch4LinkModeShift 3
#define SAX_Ch4LinkInit                         13874      // 1 Bit, Bit 2
#define     SAX_Ch4LinkInitMask 0x04
#define     SAX_Ch4LinkInitShift 2
#define SAX_Ch4CountersOn                       13874      // 1 Bit, Bit 1
#define     SAX_Ch4CountersOnMask 0x02
#define     SAX_Ch4CountersOnShift 1
#define SAX_Ch4LoadOn                           13874      // 1 Bit, Bit 0
#define     SAX_Ch4LoadOnMask 0x01
#define     SAX_Ch4LoadOnShift 0
#define SAX_Ch4ForceActive                      13875      // 1 Bit, Bit 7
#define     SAX_Ch4ForceActiveMask 0x80
#define     SAX_Ch4ForceActiveShift 7
#define SAX_Ch4UnderAlarm                       13875      // 1 Bit, Bit 6
#define     SAX_Ch4UnderAlarmMask 0x40
#define     SAX_Ch4UnderAlarmShift 6
#define SAX_Ch4OverAlarm                        13875      // 1 Bit, Bit 5
#define     SAX_Ch4OverAlarmMask 0x20
#define     SAX_Ch4OverAlarmShift 5
#define SAX_Ch4OverOff                          13875      // 1 Bit, Bit 4
#define     SAX_Ch4OverOffMask 0x10
#define     SAX_Ch4OverOffShift 4
#define SAX_Ch4HoursLimit                       13876      // uint16_t
#define SAX_Ch4CyclesLimit                      13878      // uint32_t
#define SAX_Ch4LoadThreshold                    13882      // uint8_t
#define SAX_Ch4UnderThreshold                   13883      // uint16_t
#define SAX_Ch4OverThreshold                    13885      // uint16_t
#define SAX_Ch4AlarmDelay                       13887      // uint8_t
#define SAX_Ch4AutoOn                           13875      // 1 Bit, Bit 3
#define     SAX_Ch4AutoOnMask 0x08
#define     SAX_Ch4AutoOnShift 3
#define SAX_Ch4RestartKo                        13875      // 1 Bit, Bit 2
#define     SAX_Ch4RestartKoMask 0x04
#define     SAX_Ch4RestartKoShift 2
#define SAX_Ch4RestartTime                      13888      // uint16_t
#define SAX_Ch4MeasureOnly                      13875      // 1 Bit, Bit 1
#define     SAX_Ch4MeasureOnlyMask 0x02
#define     SAX_Ch4MeasureOnlyShift 1
#define SAX_Ch4WinOn                            13897      // 1 Bit, Bit 2
#define     SAX_Ch4WinOnMask 0x04
#define     SAX_Ch4WinOnShift 2
#define SAX_Ch4WinTiltOn                        13897      // 1 Bit, Bit 1
#define     SAX_Ch4WinTiltOnMask 0x02
#define     SAX_Ch4WinTiltOnShift 1
#define SAX_Ch4WinOpenInvert                    13897      // 1 Bit, Bit 7
#define     SAX_Ch4WinOpenInvertMask 0x80
#define     SAX_Ch4WinOpenInvertShift 7
#define SAX_Ch4WinTiltInvert                    13897      // 1 Bit, Bit 6
#define     SAX_Ch4WinTiltInvertMask 0x40
#define     SAX_Ch4WinTiltInvertShift 6
#define SAX_Ch4WinOpenPosCtl                    13890      // 2 Bits, Bit 7-6
#define     SAX_Ch4WinOpenPosCtlMask 0xC0
#define     SAX_Ch4WinOpenPosCtlShift 6
#define SAX_Ch4WinOpenSlatCtl                   13890      // 2 Bits, Bit 5-4
#define     SAX_Ch4WinOpenSlatCtlMask 0x30
#define     SAX_Ch4WinOpenSlatCtlShift 4
#define SAX_Ch4WinTiltPosCtl                    13890      // 2 Bits, Bit 3-2
#define     SAX_Ch4WinTiltPosCtlMask 0x0C
#define     SAX_Ch4WinTiltPosCtlShift 2
#define SAX_Ch4WinTiltSlatCtl                   13890      // 2 Bits, Bit 1-0
#define     SAX_Ch4WinTiltSlatCtlMask 0x03
#define     SAX_Ch4WinTiltSlatCtlShift 0
#define SAX_Ch4WinOpenPos                       13891      // uint8_t
#define SAX_Ch4WinOpenSlat                      13892      // uint8_t
#define SAX_Ch4WinTiltPos                       13893      // uint8_t
#define SAX_Ch4WinTiltSlat                      13894      // uint8_t
#define SAX_Ch4WinLockOutOn                     13897      // 1 Bit, Bit 3
#define     SAX_Ch4WinLockOutOnMask 0x08
#define     SAX_Ch4WinLockOutOnShift 3
#define SAX_Ch4WinLockOut                       13895      // uint8_t
#define SAX_Ch4WinWait                          13896      // uint8_t
#define SAX_Ch4WinAfter                         13897      // 2 Bits, Bit 5-4
#define     SAX_Ch4WinAfterMask 0x30
#define     SAX_Ch4WinAfterShift 4
#define SAX_Ch4DsSend                           13900      // 1 Bit, Bit 7
#define     SAX_Ch4DsSendMask 0x80
#define     SAX_Ch4DsSendShift 7
#define SAX_Ch4DsChangePct                      13901      // uint8_t
#define SAX_Ch4DsCyclic                         13902      // uint16_t
#define SAX_Ch4TWinOn                           13898      // 1 Bit, Bit 7
#define     SAX_Ch4TWinOnMask 0x80
#define     SAX_Ch4TWinOnShift 7
#define SAX_Ch4TWinInvert                       13898      // 1 Bit, Bit 6
#define     SAX_Ch4TWinInvertMask 0x40
#define     SAX_Ch4TWinInvertShift 6
#define SAX_Ch4TWinAction                       13898      // 2 Bits, Bit 5-4
#define     SAX_Ch4TWinActionMask 0x30
#define     SAX_Ch4TWinActionShift 4
#define SAX_Ch4TWinDelay                        13899      // uint8_t
#define SAX_Ch5FunctionSel                      13906      // 3 Bits, Bit 7-5
#define     SAX_Ch5FunctionSelMask 0xE0
#define     SAX_Ch5FunctionSelShift 5
#define SAX_Ch5Phase                            13906      // 2 Bits, Bit 1-0
#define     SAX_Ch5PhaseMask 0x03
#define     SAX_Ch5PhaseShift 0
#define SAX_Ch5Function                         13907      // 4 Bits, Bit 7-4
#define     SAX_Ch5FunctionMask 0xF0
#define     SAX_Ch5FunctionShift 4
#define SAX_Ch5PhaseMonitor                     13907      // 1 Bit, Bit 3
#define     SAX_Ch5PhaseMonitorMask 0x08
#define     SAX_Ch5PhaseMonitorShift 3
#define SAX_Ch5RuntimeMode                      13908      // 1 Bit, Bit 7
#define     SAX_Ch5RuntimeModeMask 0x80
#define     SAX_Ch5RuntimeModeShift 7
#define SAX_Ch5AlarmWind                        13908      // 1 Bit, Bit 6
#define     SAX_Ch5AlarmWindMask 0x40
#define     SAX_Ch5AlarmWindShift 6
#define SAX_Ch5AlarmRain                        13908      // 1 Bit, Bit 5
#define     SAX_Ch5AlarmRainMask 0x20
#define     SAX_Ch5AlarmRainShift 5
#define SAX_Ch5AlarmFrost                       13908      // 1 Bit, Bit 4
#define     SAX_Ch5AlarmFrostMask 0x10
#define     SAX_Ch5AlarmFrostShift 4
#define SAX_Ch5AlarmAction                      13908      // 2 Bits, Bit 3-2
#define     SAX_Ch5AlarmActionMask 0x0C
#define     SAX_Ch5AlarmActionShift 2
#define SAX_Ch5LockAction                       13908      // 2 Bits, Bit 1-0
#define     SAX_Ch5LockActionMask 0x03
#define     SAX_Ch5LockActionShift 0
#define SAX_Ch5BusReturnAction                  13909      // 2 Bits, Bit 7-6
#define     SAX_Ch5BusReturnActionMask 0xC0
#define     SAX_Ch5BusReturnActionShift 6
#define SAX_Ch5TimeUp                           13910      // float (4 Byte)
#define SAX_Ch5TimeDown                         13914      // float (4 Byte)
#define SAX_Ch5SlatTime                         13918      // float (4 Byte)
#define SAX_Ch5SlatStep                         13922      // uint8_t
#define SAX_Ch5PauseReverse                     13923      // uint8_t
#define SAX_Ch5EndExtra                         13924      // uint8_t
#define SAX_Ch5CurrentThreshold                 13925      // uint8_t
#define SAX_Ch5TMode                            13909      // 1 Bit, Bit 5
#define     SAX_Ch5TModeMask 0x20
#define     SAX_Ch5TModeShift 5
#define SAX_Ch5TModeByKo                        13909      // 1 Bit, Bit 4
#define     SAX_Ch5TModeByKoMask 0x10
#define     SAX_Ch5TModeByKoShift 4
#define SAX_Ch5TEmergency                       13909      // 2 Bits, Bit 3-2
#define     SAX_Ch5TEmergencyMask 0x0C
#define     SAX_Ch5TEmergencyShift 2
#define SAX_Ch5TContact                         13909      // 1 Bit, Bit 1
#define     SAX_Ch5TContactMask 0x02
#define     SAX_Ch5TContactShift 1
#define SAX_Ch5TSetpoint                        13926      // float (4 Byte)
#define SAX_Ch5THysteresis                      13930      // float (4 Byte)
#define SAX_Ch5TMonitor                         13934      // uint8_t
#define SAX_Ch5TEmergencyPwm                    13935      // uint8_t
#define SAX_Ch5TPwmCycle                        13936      // uint8_t
#define SAX_Ch5TFrost                           13937      // uint8_t
#define SAX_Ch5ForceEnd                         13938      // 2 Bits, Bit 7-6
#define     SAX_Ch5ForceEndMask 0xC0
#define     SAX_Ch5ForceEndShift 6
#define SAX_Ch5LinkMode                         13938      // 3 Bits, Bit 5-3
#define     SAX_Ch5LinkModeMask 0x38
#define     SAX_Ch5LinkModeShift 3
#define SAX_Ch5LinkInit                         13938      // 1 Bit, Bit 2
#define     SAX_Ch5LinkInitMask 0x04
#define     SAX_Ch5LinkInitShift 2
#define SAX_Ch5CountersOn                       13938      // 1 Bit, Bit 1
#define     SAX_Ch5CountersOnMask 0x02
#define     SAX_Ch5CountersOnShift 1
#define SAX_Ch5LoadOn                           13938      // 1 Bit, Bit 0
#define     SAX_Ch5LoadOnMask 0x01
#define     SAX_Ch5LoadOnShift 0
#define SAX_Ch5ForceActive                      13939      // 1 Bit, Bit 7
#define     SAX_Ch5ForceActiveMask 0x80
#define     SAX_Ch5ForceActiveShift 7
#define SAX_Ch5UnderAlarm                       13939      // 1 Bit, Bit 6
#define     SAX_Ch5UnderAlarmMask 0x40
#define     SAX_Ch5UnderAlarmShift 6
#define SAX_Ch5OverAlarm                        13939      // 1 Bit, Bit 5
#define     SAX_Ch5OverAlarmMask 0x20
#define     SAX_Ch5OverAlarmShift 5
#define SAX_Ch5OverOff                          13939      // 1 Bit, Bit 4
#define     SAX_Ch5OverOffMask 0x10
#define     SAX_Ch5OverOffShift 4
#define SAX_Ch5HoursLimit                       13940      // uint16_t
#define SAX_Ch5CyclesLimit                      13942      // uint32_t
#define SAX_Ch5LoadThreshold                    13946      // uint8_t
#define SAX_Ch5UnderThreshold                   13947      // uint16_t
#define SAX_Ch5OverThreshold                    13949      // uint16_t
#define SAX_Ch5AlarmDelay                       13951      // uint8_t
#define SAX_Ch5AutoOn                           13939      // 1 Bit, Bit 3
#define     SAX_Ch5AutoOnMask 0x08
#define     SAX_Ch5AutoOnShift 3
#define SAX_Ch5RestartKo                        13939      // 1 Bit, Bit 2
#define     SAX_Ch5RestartKoMask 0x04
#define     SAX_Ch5RestartKoShift 2
#define SAX_Ch5RestartTime                      13952      // uint16_t
#define SAX_Ch5MeasureOnly                      13939      // 1 Bit, Bit 1
#define     SAX_Ch5MeasureOnlyMask 0x02
#define     SAX_Ch5MeasureOnlyShift 1
#define SAX_Ch5WinOn                            13961      // 1 Bit, Bit 2
#define     SAX_Ch5WinOnMask 0x04
#define     SAX_Ch5WinOnShift 2
#define SAX_Ch5WinTiltOn                        13961      // 1 Bit, Bit 1
#define     SAX_Ch5WinTiltOnMask 0x02
#define     SAX_Ch5WinTiltOnShift 1
#define SAX_Ch5WinOpenInvert                    13961      // 1 Bit, Bit 7
#define     SAX_Ch5WinOpenInvertMask 0x80
#define     SAX_Ch5WinOpenInvertShift 7
#define SAX_Ch5WinTiltInvert                    13961      // 1 Bit, Bit 6
#define     SAX_Ch5WinTiltInvertMask 0x40
#define     SAX_Ch5WinTiltInvertShift 6
#define SAX_Ch5WinOpenPosCtl                    13954      // 2 Bits, Bit 7-6
#define     SAX_Ch5WinOpenPosCtlMask 0xC0
#define     SAX_Ch5WinOpenPosCtlShift 6
#define SAX_Ch5WinOpenSlatCtl                   13954      // 2 Bits, Bit 5-4
#define     SAX_Ch5WinOpenSlatCtlMask 0x30
#define     SAX_Ch5WinOpenSlatCtlShift 4
#define SAX_Ch5WinTiltPosCtl                    13954      // 2 Bits, Bit 3-2
#define     SAX_Ch5WinTiltPosCtlMask 0x0C
#define     SAX_Ch5WinTiltPosCtlShift 2
#define SAX_Ch5WinTiltSlatCtl                   13954      // 2 Bits, Bit 1-0
#define     SAX_Ch5WinTiltSlatCtlMask 0x03
#define     SAX_Ch5WinTiltSlatCtlShift 0
#define SAX_Ch5WinOpenPos                       13955      // uint8_t
#define SAX_Ch5WinOpenSlat                      13956      // uint8_t
#define SAX_Ch5WinTiltPos                       13957      // uint8_t
#define SAX_Ch5WinTiltSlat                      13958      // uint8_t
#define SAX_Ch5WinLockOutOn                     13961      // 1 Bit, Bit 3
#define     SAX_Ch5WinLockOutOnMask 0x08
#define     SAX_Ch5WinLockOutOnShift 3
#define SAX_Ch5WinLockOut                       13959      // uint8_t
#define SAX_Ch5WinWait                          13960      // uint8_t
#define SAX_Ch5WinAfter                         13961      // 2 Bits, Bit 5-4
#define     SAX_Ch5WinAfterMask 0x30
#define     SAX_Ch5WinAfterShift 4
#define SAX_Ch5DsSend                           13964      // 1 Bit, Bit 7
#define     SAX_Ch5DsSendMask 0x80
#define     SAX_Ch5DsSendShift 7
#define SAX_Ch5DsChangePct                      13965      // uint8_t
#define SAX_Ch5DsCyclic                         13966      // uint16_t
#define SAX_Ch5TWinOn                           13962      // 1 Bit, Bit 7
#define     SAX_Ch5TWinOnMask 0x80
#define     SAX_Ch5TWinOnShift 7
#define SAX_Ch5TWinInvert                       13962      // 1 Bit, Bit 6
#define     SAX_Ch5TWinInvertMask 0x40
#define     SAX_Ch5TWinInvertShift 6
#define SAX_Ch5TWinAction                       13962      // 2 Bits, Bit 5-4
#define     SAX_Ch5TWinActionMask 0x30
#define     SAX_Ch5TWinActionShift 4
#define SAX_Ch5TWinDelay                        13963      // uint8_t
#define SAX_Ch6FunctionSel                      13970      // 3 Bits, Bit 7-5
#define     SAX_Ch6FunctionSelMask 0xE0
#define     SAX_Ch6FunctionSelShift 5
#define SAX_Ch6Phase                            13970      // 2 Bits, Bit 1-0
#define     SAX_Ch6PhaseMask 0x03
#define     SAX_Ch6PhaseShift 0
#define SAX_Ch6Function                         13971      // 4 Bits, Bit 7-4
#define     SAX_Ch6FunctionMask 0xF0
#define     SAX_Ch6FunctionShift 4
#define SAX_Ch6PhaseMonitor                     13971      // 1 Bit, Bit 3
#define     SAX_Ch6PhaseMonitorMask 0x08
#define     SAX_Ch6PhaseMonitorShift 3
#define SAX_Ch6RuntimeMode                      13972      // 1 Bit, Bit 7
#define     SAX_Ch6RuntimeModeMask 0x80
#define     SAX_Ch6RuntimeModeShift 7
#define SAX_Ch6AlarmWind                        13972      // 1 Bit, Bit 6
#define     SAX_Ch6AlarmWindMask 0x40
#define     SAX_Ch6AlarmWindShift 6
#define SAX_Ch6AlarmRain                        13972      // 1 Bit, Bit 5
#define     SAX_Ch6AlarmRainMask 0x20
#define     SAX_Ch6AlarmRainShift 5
#define SAX_Ch6AlarmFrost                       13972      // 1 Bit, Bit 4
#define     SAX_Ch6AlarmFrostMask 0x10
#define     SAX_Ch6AlarmFrostShift 4
#define SAX_Ch6AlarmAction                      13972      // 2 Bits, Bit 3-2
#define     SAX_Ch6AlarmActionMask 0x0C
#define     SAX_Ch6AlarmActionShift 2
#define SAX_Ch6LockAction                       13972      // 2 Bits, Bit 1-0
#define     SAX_Ch6LockActionMask 0x03
#define     SAX_Ch6LockActionShift 0
#define SAX_Ch6BusReturnAction                  13973      // 2 Bits, Bit 7-6
#define     SAX_Ch6BusReturnActionMask 0xC0
#define     SAX_Ch6BusReturnActionShift 6
#define SAX_Ch6TimeUp                           13974      // float (4 Byte)
#define SAX_Ch6TimeDown                         13978      // float (4 Byte)
#define SAX_Ch6SlatTime                         13982      // float (4 Byte)
#define SAX_Ch6SlatStep                         13986      // uint8_t
#define SAX_Ch6PauseReverse                     13987      // uint8_t
#define SAX_Ch6EndExtra                         13988      // uint8_t
#define SAX_Ch6CurrentThreshold                 13989      // uint8_t
#define SAX_Ch6TMode                            13973      // 1 Bit, Bit 5
#define     SAX_Ch6TModeMask 0x20
#define     SAX_Ch6TModeShift 5
#define SAX_Ch6TModeByKo                        13973      // 1 Bit, Bit 4
#define     SAX_Ch6TModeByKoMask 0x10
#define     SAX_Ch6TModeByKoShift 4
#define SAX_Ch6TEmergency                       13973      // 2 Bits, Bit 3-2
#define     SAX_Ch6TEmergencyMask 0x0C
#define     SAX_Ch6TEmergencyShift 2
#define SAX_Ch6TContact                         13973      // 1 Bit, Bit 1
#define     SAX_Ch6TContactMask 0x02
#define     SAX_Ch6TContactShift 1
#define SAX_Ch6TSetpoint                        13990      // float (4 Byte)
#define SAX_Ch6THysteresis                      13994      // float (4 Byte)
#define SAX_Ch6TMonitor                         13998      // uint8_t
#define SAX_Ch6TEmergencyPwm                    13999      // uint8_t
#define SAX_Ch6TPwmCycle                        14000      // uint8_t
#define SAX_Ch6TFrost                           14001      // uint8_t
#define SAX_Ch6ForceEnd                         14002      // 2 Bits, Bit 7-6
#define     SAX_Ch6ForceEndMask 0xC0
#define     SAX_Ch6ForceEndShift 6
#define SAX_Ch6LinkMode                         14002      // 3 Bits, Bit 5-3
#define     SAX_Ch6LinkModeMask 0x38
#define     SAX_Ch6LinkModeShift 3
#define SAX_Ch6LinkInit                         14002      // 1 Bit, Bit 2
#define     SAX_Ch6LinkInitMask 0x04
#define     SAX_Ch6LinkInitShift 2
#define SAX_Ch6CountersOn                       14002      // 1 Bit, Bit 1
#define     SAX_Ch6CountersOnMask 0x02
#define     SAX_Ch6CountersOnShift 1
#define SAX_Ch6LoadOn                           14002      // 1 Bit, Bit 0
#define     SAX_Ch6LoadOnMask 0x01
#define     SAX_Ch6LoadOnShift 0
#define SAX_Ch6ForceActive                      14003      // 1 Bit, Bit 7
#define     SAX_Ch6ForceActiveMask 0x80
#define     SAX_Ch6ForceActiveShift 7
#define SAX_Ch6UnderAlarm                       14003      // 1 Bit, Bit 6
#define     SAX_Ch6UnderAlarmMask 0x40
#define     SAX_Ch6UnderAlarmShift 6
#define SAX_Ch6OverAlarm                        14003      // 1 Bit, Bit 5
#define     SAX_Ch6OverAlarmMask 0x20
#define     SAX_Ch6OverAlarmShift 5
#define SAX_Ch6OverOff                          14003      // 1 Bit, Bit 4
#define     SAX_Ch6OverOffMask 0x10
#define     SAX_Ch6OverOffShift 4
#define SAX_Ch6HoursLimit                       14004      // uint16_t
#define SAX_Ch6CyclesLimit                      14006      // uint32_t
#define SAX_Ch6LoadThreshold                    14010      // uint8_t
#define SAX_Ch6UnderThreshold                   14011      // uint16_t
#define SAX_Ch6OverThreshold                    14013      // uint16_t
#define SAX_Ch6AlarmDelay                       14015      // uint8_t
#define SAX_Ch6AutoOn                           14003      // 1 Bit, Bit 3
#define     SAX_Ch6AutoOnMask 0x08
#define     SAX_Ch6AutoOnShift 3
#define SAX_Ch6RestartKo                        14003      // 1 Bit, Bit 2
#define     SAX_Ch6RestartKoMask 0x04
#define     SAX_Ch6RestartKoShift 2
#define SAX_Ch6RestartTime                      14016      // uint16_t
#define SAX_Ch6MeasureOnly                      14003      // 1 Bit, Bit 1
#define     SAX_Ch6MeasureOnlyMask 0x02
#define     SAX_Ch6MeasureOnlyShift 1
#define SAX_Ch6WinOn                            14025      // 1 Bit, Bit 2
#define     SAX_Ch6WinOnMask 0x04
#define     SAX_Ch6WinOnShift 2
#define SAX_Ch6WinTiltOn                        14025      // 1 Bit, Bit 1
#define     SAX_Ch6WinTiltOnMask 0x02
#define     SAX_Ch6WinTiltOnShift 1
#define SAX_Ch6WinOpenInvert                    14025      // 1 Bit, Bit 7
#define     SAX_Ch6WinOpenInvertMask 0x80
#define     SAX_Ch6WinOpenInvertShift 7
#define SAX_Ch6WinTiltInvert                    14025      // 1 Bit, Bit 6
#define     SAX_Ch6WinTiltInvertMask 0x40
#define     SAX_Ch6WinTiltInvertShift 6
#define SAX_Ch6WinOpenPosCtl                    14018      // 2 Bits, Bit 7-6
#define     SAX_Ch6WinOpenPosCtlMask 0xC0
#define     SAX_Ch6WinOpenPosCtlShift 6
#define SAX_Ch6WinOpenSlatCtl                   14018      // 2 Bits, Bit 5-4
#define     SAX_Ch6WinOpenSlatCtlMask 0x30
#define     SAX_Ch6WinOpenSlatCtlShift 4
#define SAX_Ch6WinTiltPosCtl                    14018      // 2 Bits, Bit 3-2
#define     SAX_Ch6WinTiltPosCtlMask 0x0C
#define     SAX_Ch6WinTiltPosCtlShift 2
#define SAX_Ch6WinTiltSlatCtl                   14018      // 2 Bits, Bit 1-0
#define     SAX_Ch6WinTiltSlatCtlMask 0x03
#define     SAX_Ch6WinTiltSlatCtlShift 0
#define SAX_Ch6WinOpenPos                       14019      // uint8_t
#define SAX_Ch6WinOpenSlat                      14020      // uint8_t
#define SAX_Ch6WinTiltPos                       14021      // uint8_t
#define SAX_Ch6WinTiltSlat                      14022      // uint8_t
#define SAX_Ch6WinLockOutOn                     14025      // 1 Bit, Bit 3
#define     SAX_Ch6WinLockOutOnMask 0x08
#define     SAX_Ch6WinLockOutOnShift 3
#define SAX_Ch6WinLockOut                       14023      // uint8_t
#define SAX_Ch6WinWait                          14024      // uint8_t
#define SAX_Ch6WinAfter                         14025      // 2 Bits, Bit 5-4
#define     SAX_Ch6WinAfterMask 0x30
#define     SAX_Ch6WinAfterShift 4
#define SAX_Ch6DsSend                           14028      // 1 Bit, Bit 7
#define     SAX_Ch6DsSendMask 0x80
#define     SAX_Ch6DsSendShift 7
#define SAX_Ch6DsChangePct                      14029      // uint8_t
#define SAX_Ch6DsCyclic                         14030      // uint16_t
#define SAX_Ch6TWinOn                           14026      // 1 Bit, Bit 7
#define     SAX_Ch6TWinOnMask 0x80
#define     SAX_Ch6TWinOnShift 7
#define SAX_Ch6TWinInvert                       14026      // 1 Bit, Bit 6
#define     SAX_Ch6TWinInvertMask 0x40
#define     SAX_Ch6TWinInvertShift 6
#define SAX_Ch6TWinAction                       14026      // 2 Bits, Bit 5-4
#define     SAX_Ch6TWinActionMask 0x30
#define     SAX_Ch6TWinActionShift 4
#define SAX_Ch6TWinDelay                        14027      // uint8_t
#define SAX_Ch7FunctionSel                      14034      // 3 Bits, Bit 7-5
#define     SAX_Ch7FunctionSelMask 0xE0
#define     SAX_Ch7FunctionSelShift 5
#define SAX_Ch7Phase                            14034      // 2 Bits, Bit 1-0
#define     SAX_Ch7PhaseMask 0x03
#define     SAX_Ch7PhaseShift 0
#define SAX_Ch7Function                         14035      // 4 Bits, Bit 7-4
#define     SAX_Ch7FunctionMask 0xF0
#define     SAX_Ch7FunctionShift 4
#define SAX_Ch7PhaseMonitor                     14035      // 1 Bit, Bit 3
#define     SAX_Ch7PhaseMonitorMask 0x08
#define     SAX_Ch7PhaseMonitorShift 3
#define SAX_Ch7RuntimeMode                      14036      // 1 Bit, Bit 7
#define     SAX_Ch7RuntimeModeMask 0x80
#define     SAX_Ch7RuntimeModeShift 7
#define SAX_Ch7AlarmWind                        14036      // 1 Bit, Bit 6
#define     SAX_Ch7AlarmWindMask 0x40
#define     SAX_Ch7AlarmWindShift 6
#define SAX_Ch7AlarmRain                        14036      // 1 Bit, Bit 5
#define     SAX_Ch7AlarmRainMask 0x20
#define     SAX_Ch7AlarmRainShift 5
#define SAX_Ch7AlarmFrost                       14036      // 1 Bit, Bit 4
#define     SAX_Ch7AlarmFrostMask 0x10
#define     SAX_Ch7AlarmFrostShift 4
#define SAX_Ch7AlarmAction                      14036      // 2 Bits, Bit 3-2
#define     SAX_Ch7AlarmActionMask 0x0C
#define     SAX_Ch7AlarmActionShift 2
#define SAX_Ch7LockAction                       14036      // 2 Bits, Bit 1-0
#define     SAX_Ch7LockActionMask 0x03
#define     SAX_Ch7LockActionShift 0
#define SAX_Ch7BusReturnAction                  14037      // 2 Bits, Bit 7-6
#define     SAX_Ch7BusReturnActionMask 0xC0
#define     SAX_Ch7BusReturnActionShift 6
#define SAX_Ch7TimeUp                           14038      // float (4 Byte)
#define SAX_Ch7TimeDown                         14042      // float (4 Byte)
#define SAX_Ch7SlatTime                         14046      // float (4 Byte)
#define SAX_Ch7SlatStep                         14050      // uint8_t
#define SAX_Ch7PauseReverse                     14051      // uint8_t
#define SAX_Ch7EndExtra                         14052      // uint8_t
#define SAX_Ch7CurrentThreshold                 14053      // uint8_t
#define SAX_Ch7TMode                            14037      // 1 Bit, Bit 5
#define     SAX_Ch7TModeMask 0x20
#define     SAX_Ch7TModeShift 5
#define SAX_Ch7TModeByKo                        14037      // 1 Bit, Bit 4
#define     SAX_Ch7TModeByKoMask 0x10
#define     SAX_Ch7TModeByKoShift 4
#define SAX_Ch7TEmergency                       14037      // 2 Bits, Bit 3-2
#define     SAX_Ch7TEmergencyMask 0x0C
#define     SAX_Ch7TEmergencyShift 2
#define SAX_Ch7TContact                         14037      // 1 Bit, Bit 1
#define     SAX_Ch7TContactMask 0x02
#define     SAX_Ch7TContactShift 1
#define SAX_Ch7TSetpoint                        14054      // float (4 Byte)
#define SAX_Ch7THysteresis                      14058      // float (4 Byte)
#define SAX_Ch7TMonitor                         14062      // uint8_t
#define SAX_Ch7TEmergencyPwm                    14063      // uint8_t
#define SAX_Ch7TPwmCycle                        14064      // uint8_t
#define SAX_Ch7TFrost                           14065      // uint8_t
#define SAX_Ch7ForceEnd                         14066      // 2 Bits, Bit 7-6
#define     SAX_Ch7ForceEndMask 0xC0
#define     SAX_Ch7ForceEndShift 6
#define SAX_Ch7LinkMode                         14066      // 3 Bits, Bit 5-3
#define     SAX_Ch7LinkModeMask 0x38
#define     SAX_Ch7LinkModeShift 3
#define SAX_Ch7LinkInit                         14066      // 1 Bit, Bit 2
#define     SAX_Ch7LinkInitMask 0x04
#define     SAX_Ch7LinkInitShift 2
#define SAX_Ch7CountersOn                       14066      // 1 Bit, Bit 1
#define     SAX_Ch7CountersOnMask 0x02
#define     SAX_Ch7CountersOnShift 1
#define SAX_Ch7LoadOn                           14066      // 1 Bit, Bit 0
#define     SAX_Ch7LoadOnMask 0x01
#define     SAX_Ch7LoadOnShift 0
#define SAX_Ch7ForceActive                      14067      // 1 Bit, Bit 7
#define     SAX_Ch7ForceActiveMask 0x80
#define     SAX_Ch7ForceActiveShift 7
#define SAX_Ch7UnderAlarm                       14067      // 1 Bit, Bit 6
#define     SAX_Ch7UnderAlarmMask 0x40
#define     SAX_Ch7UnderAlarmShift 6
#define SAX_Ch7OverAlarm                        14067      // 1 Bit, Bit 5
#define     SAX_Ch7OverAlarmMask 0x20
#define     SAX_Ch7OverAlarmShift 5
#define SAX_Ch7OverOff                          14067      // 1 Bit, Bit 4
#define     SAX_Ch7OverOffMask 0x10
#define     SAX_Ch7OverOffShift 4
#define SAX_Ch7HoursLimit                       14068      // uint16_t
#define SAX_Ch7CyclesLimit                      14070      // uint32_t
#define SAX_Ch7LoadThreshold                    14074      // uint8_t
#define SAX_Ch7UnderThreshold                   14075      // uint16_t
#define SAX_Ch7OverThreshold                    14077      // uint16_t
#define SAX_Ch7AlarmDelay                       14079      // uint8_t
#define SAX_Ch7AutoOn                           14067      // 1 Bit, Bit 3
#define     SAX_Ch7AutoOnMask 0x08
#define     SAX_Ch7AutoOnShift 3
#define SAX_Ch7RestartKo                        14067      // 1 Bit, Bit 2
#define     SAX_Ch7RestartKoMask 0x04
#define     SAX_Ch7RestartKoShift 2
#define SAX_Ch7RestartTime                      14080      // uint16_t
#define SAX_Ch7MeasureOnly                      14067      // 1 Bit, Bit 1
#define     SAX_Ch7MeasureOnlyMask 0x02
#define     SAX_Ch7MeasureOnlyShift 1
#define SAX_Ch7WinOn                            14089      // 1 Bit, Bit 2
#define     SAX_Ch7WinOnMask 0x04
#define     SAX_Ch7WinOnShift 2
#define SAX_Ch7WinTiltOn                        14089      // 1 Bit, Bit 1
#define     SAX_Ch7WinTiltOnMask 0x02
#define     SAX_Ch7WinTiltOnShift 1
#define SAX_Ch7WinOpenInvert                    14089      // 1 Bit, Bit 7
#define     SAX_Ch7WinOpenInvertMask 0x80
#define     SAX_Ch7WinOpenInvertShift 7
#define SAX_Ch7WinTiltInvert                    14089      // 1 Bit, Bit 6
#define     SAX_Ch7WinTiltInvertMask 0x40
#define     SAX_Ch7WinTiltInvertShift 6
#define SAX_Ch7WinOpenPosCtl                    14082      // 2 Bits, Bit 7-6
#define     SAX_Ch7WinOpenPosCtlMask 0xC0
#define     SAX_Ch7WinOpenPosCtlShift 6
#define SAX_Ch7WinOpenSlatCtl                   14082      // 2 Bits, Bit 5-4
#define     SAX_Ch7WinOpenSlatCtlMask 0x30
#define     SAX_Ch7WinOpenSlatCtlShift 4
#define SAX_Ch7WinTiltPosCtl                    14082      // 2 Bits, Bit 3-2
#define     SAX_Ch7WinTiltPosCtlMask 0x0C
#define     SAX_Ch7WinTiltPosCtlShift 2
#define SAX_Ch7WinTiltSlatCtl                   14082      // 2 Bits, Bit 1-0
#define     SAX_Ch7WinTiltSlatCtlMask 0x03
#define     SAX_Ch7WinTiltSlatCtlShift 0
#define SAX_Ch7WinOpenPos                       14083      // uint8_t
#define SAX_Ch7WinOpenSlat                      14084      // uint8_t
#define SAX_Ch7WinTiltPos                       14085      // uint8_t
#define SAX_Ch7WinTiltSlat                      14086      // uint8_t
#define SAX_Ch7WinLockOutOn                     14089      // 1 Bit, Bit 3
#define     SAX_Ch7WinLockOutOnMask 0x08
#define     SAX_Ch7WinLockOutOnShift 3
#define SAX_Ch7WinLockOut                       14087      // uint8_t
#define SAX_Ch7WinWait                          14088      // uint8_t
#define SAX_Ch7WinAfter                         14089      // 2 Bits, Bit 5-4
#define     SAX_Ch7WinAfterMask 0x30
#define     SAX_Ch7WinAfterShift 4
#define SAX_Ch7DsSend                           14092      // 1 Bit, Bit 7
#define     SAX_Ch7DsSendMask 0x80
#define     SAX_Ch7DsSendShift 7
#define SAX_Ch7DsChangePct                      14093      // uint8_t
#define SAX_Ch7DsCyclic                         14094      // uint16_t
#define SAX_Ch7TWinOn                           14090      // 1 Bit, Bit 7
#define     SAX_Ch7TWinOnMask 0x80
#define     SAX_Ch7TWinOnShift 7
#define SAX_Ch7TWinInvert                       14090      // 1 Bit, Bit 6
#define     SAX_Ch7TWinInvertMask 0x40
#define     SAX_Ch7TWinInvertShift 6
#define SAX_Ch7TWinAction                       14090      // 2 Bits, Bit 5-4
#define     SAX_Ch7TWinActionMask 0x30
#define     SAX_Ch7TWinActionShift 4
#define SAX_Ch7TWinDelay                        14091      // uint8_t
#define SAX_Ch8FunctionSel                      14098      // 3 Bits, Bit 7-5
#define     SAX_Ch8FunctionSelMask 0xE0
#define     SAX_Ch8FunctionSelShift 5
#define SAX_Ch8Phase                            14098      // 2 Bits, Bit 1-0
#define     SAX_Ch8PhaseMask 0x03
#define     SAX_Ch8PhaseShift 0
#define SAX_Ch8Function                         14099      // 4 Bits, Bit 7-4
#define     SAX_Ch8FunctionMask 0xF0
#define     SAX_Ch8FunctionShift 4
#define SAX_Ch8PhaseMonitor                     14099      // 1 Bit, Bit 3
#define     SAX_Ch8PhaseMonitorMask 0x08
#define     SAX_Ch8PhaseMonitorShift 3
#define SAX_Ch8RuntimeMode                      14100      // 1 Bit, Bit 7
#define     SAX_Ch8RuntimeModeMask 0x80
#define     SAX_Ch8RuntimeModeShift 7
#define SAX_Ch8AlarmWind                        14100      // 1 Bit, Bit 6
#define     SAX_Ch8AlarmWindMask 0x40
#define     SAX_Ch8AlarmWindShift 6
#define SAX_Ch8AlarmRain                        14100      // 1 Bit, Bit 5
#define     SAX_Ch8AlarmRainMask 0x20
#define     SAX_Ch8AlarmRainShift 5
#define SAX_Ch8AlarmFrost                       14100      // 1 Bit, Bit 4
#define     SAX_Ch8AlarmFrostMask 0x10
#define     SAX_Ch8AlarmFrostShift 4
#define SAX_Ch8AlarmAction                      14100      // 2 Bits, Bit 3-2
#define     SAX_Ch8AlarmActionMask 0x0C
#define     SAX_Ch8AlarmActionShift 2
#define SAX_Ch8LockAction                       14100      // 2 Bits, Bit 1-0
#define     SAX_Ch8LockActionMask 0x03
#define     SAX_Ch8LockActionShift 0
#define SAX_Ch8BusReturnAction                  14101      // 2 Bits, Bit 7-6
#define     SAX_Ch8BusReturnActionMask 0xC0
#define     SAX_Ch8BusReturnActionShift 6
#define SAX_Ch8TimeUp                           14102      // float (4 Byte)
#define SAX_Ch8TimeDown                         14106      // float (4 Byte)
#define SAX_Ch8SlatTime                         14110      // float (4 Byte)
#define SAX_Ch8SlatStep                         14114      // uint8_t
#define SAX_Ch8PauseReverse                     14115      // uint8_t
#define SAX_Ch8EndExtra                         14116      // uint8_t
#define SAX_Ch8CurrentThreshold                 14117      // uint8_t
#define SAX_Ch8TMode                            14101      // 1 Bit, Bit 5
#define     SAX_Ch8TModeMask 0x20
#define     SAX_Ch8TModeShift 5
#define SAX_Ch8TModeByKo                        14101      // 1 Bit, Bit 4
#define     SAX_Ch8TModeByKoMask 0x10
#define     SAX_Ch8TModeByKoShift 4
#define SAX_Ch8TEmergency                       14101      // 2 Bits, Bit 3-2
#define     SAX_Ch8TEmergencyMask 0x0C
#define     SAX_Ch8TEmergencyShift 2
#define SAX_Ch8TContact                         14101      // 1 Bit, Bit 1
#define     SAX_Ch8TContactMask 0x02
#define     SAX_Ch8TContactShift 1
#define SAX_Ch8TSetpoint                        14118      // float (4 Byte)
#define SAX_Ch8THysteresis                      14122      // float (4 Byte)
#define SAX_Ch8TMonitor                         14126      // uint8_t
#define SAX_Ch8TEmergencyPwm                    14127      // uint8_t
#define SAX_Ch8TPwmCycle                        14128      // uint8_t
#define SAX_Ch8TFrost                           14129      // uint8_t
#define SAX_Ch8ForceEnd                         14130      // 2 Bits, Bit 7-6
#define     SAX_Ch8ForceEndMask 0xC0
#define     SAX_Ch8ForceEndShift 6
#define SAX_Ch8LinkMode                         14130      // 3 Bits, Bit 5-3
#define     SAX_Ch8LinkModeMask 0x38
#define     SAX_Ch8LinkModeShift 3
#define SAX_Ch8LinkInit                         14130      // 1 Bit, Bit 2
#define     SAX_Ch8LinkInitMask 0x04
#define     SAX_Ch8LinkInitShift 2
#define SAX_Ch8CountersOn                       14130      // 1 Bit, Bit 1
#define     SAX_Ch8CountersOnMask 0x02
#define     SAX_Ch8CountersOnShift 1
#define SAX_Ch8LoadOn                           14130      // 1 Bit, Bit 0
#define     SAX_Ch8LoadOnMask 0x01
#define     SAX_Ch8LoadOnShift 0
#define SAX_Ch8ForceActive                      14131      // 1 Bit, Bit 7
#define     SAX_Ch8ForceActiveMask 0x80
#define     SAX_Ch8ForceActiveShift 7
#define SAX_Ch8UnderAlarm                       14131      // 1 Bit, Bit 6
#define     SAX_Ch8UnderAlarmMask 0x40
#define     SAX_Ch8UnderAlarmShift 6
#define SAX_Ch8OverAlarm                        14131      // 1 Bit, Bit 5
#define     SAX_Ch8OverAlarmMask 0x20
#define     SAX_Ch8OverAlarmShift 5
#define SAX_Ch8OverOff                          14131      // 1 Bit, Bit 4
#define     SAX_Ch8OverOffMask 0x10
#define     SAX_Ch8OverOffShift 4
#define SAX_Ch8HoursLimit                       14132      // uint16_t
#define SAX_Ch8CyclesLimit                      14134      // uint32_t
#define SAX_Ch8LoadThreshold                    14138      // uint8_t
#define SAX_Ch8UnderThreshold                   14139      // uint16_t
#define SAX_Ch8OverThreshold                    14141      // uint16_t
#define SAX_Ch8AlarmDelay                       14143      // uint8_t
#define SAX_Ch8AutoOn                           14131      // 1 Bit, Bit 3
#define     SAX_Ch8AutoOnMask 0x08
#define     SAX_Ch8AutoOnShift 3
#define SAX_Ch8RestartKo                        14131      // 1 Bit, Bit 2
#define     SAX_Ch8RestartKoMask 0x04
#define     SAX_Ch8RestartKoShift 2
#define SAX_Ch8RestartTime                      14144      // uint16_t
#define SAX_Ch8MeasureOnly                      14131      // 1 Bit, Bit 1
#define     SAX_Ch8MeasureOnlyMask 0x02
#define     SAX_Ch8MeasureOnlyShift 1
#define SAX_Ch8WinOn                            14153      // 1 Bit, Bit 2
#define     SAX_Ch8WinOnMask 0x04
#define     SAX_Ch8WinOnShift 2
#define SAX_Ch8WinTiltOn                        14153      // 1 Bit, Bit 1
#define     SAX_Ch8WinTiltOnMask 0x02
#define     SAX_Ch8WinTiltOnShift 1
#define SAX_Ch8WinOpenInvert                    14153      // 1 Bit, Bit 7
#define     SAX_Ch8WinOpenInvertMask 0x80
#define     SAX_Ch8WinOpenInvertShift 7
#define SAX_Ch8WinTiltInvert                    14153      // 1 Bit, Bit 6
#define     SAX_Ch8WinTiltInvertMask 0x40
#define     SAX_Ch8WinTiltInvertShift 6
#define SAX_Ch8WinOpenPosCtl                    14146      // 2 Bits, Bit 7-6
#define     SAX_Ch8WinOpenPosCtlMask 0xC0
#define     SAX_Ch8WinOpenPosCtlShift 6
#define SAX_Ch8WinOpenSlatCtl                   14146      // 2 Bits, Bit 5-4
#define     SAX_Ch8WinOpenSlatCtlMask 0x30
#define     SAX_Ch8WinOpenSlatCtlShift 4
#define SAX_Ch8WinTiltPosCtl                    14146      // 2 Bits, Bit 3-2
#define     SAX_Ch8WinTiltPosCtlMask 0x0C
#define     SAX_Ch8WinTiltPosCtlShift 2
#define SAX_Ch8WinTiltSlatCtl                   14146      // 2 Bits, Bit 1-0
#define     SAX_Ch8WinTiltSlatCtlMask 0x03
#define     SAX_Ch8WinTiltSlatCtlShift 0
#define SAX_Ch8WinOpenPos                       14147      // uint8_t
#define SAX_Ch8WinOpenSlat                      14148      // uint8_t
#define SAX_Ch8WinTiltPos                       14149      // uint8_t
#define SAX_Ch8WinTiltSlat                      14150      // uint8_t
#define SAX_Ch8WinLockOutOn                     14153      // 1 Bit, Bit 3
#define     SAX_Ch8WinLockOutOnMask 0x08
#define     SAX_Ch8WinLockOutOnShift 3
#define SAX_Ch8WinLockOut                       14151      // uint8_t
#define SAX_Ch8WinWait                          14152      // uint8_t
#define SAX_Ch8WinAfter                         14153      // 2 Bits, Bit 5-4
#define     SAX_Ch8WinAfterMask 0x30
#define     SAX_Ch8WinAfterShift 4
#define SAX_Ch8DsSend                           14156      // 1 Bit, Bit 7
#define     SAX_Ch8DsSendMask 0x80
#define     SAX_Ch8DsSendShift 7
#define SAX_Ch8DsChangePct                      14157      // uint8_t
#define SAX_Ch8DsCyclic                         14158      // uint16_t
#define SAX_Ch8TWinOn                           14154      // 1 Bit, Bit 7
#define     SAX_Ch8TWinOnMask 0x80
#define     SAX_Ch8TWinOnShift 7
#define SAX_Ch8TWinInvert                       14154      // 1 Bit, Bit 6
#define     SAX_Ch8TWinInvertMask 0x40
#define     SAX_Ch8TWinInvertShift 6
#define SAX_Ch8TWinAction                       14154      // 2 Bits, Bit 5-4
#define     SAX_Ch8TWinActionMask 0x30
#define     SAX_Ch8TWinActionShift 4
#define SAX_Ch8TWinDelay                        14155      // uint8_t
#define SAX_Ch9FunctionSel                      14162      // 3 Bits, Bit 7-5
#define     SAX_Ch9FunctionSelMask 0xE0
#define     SAX_Ch9FunctionSelShift 5
#define SAX_Ch9Phase                            14162      // 2 Bits, Bit 1-0
#define     SAX_Ch9PhaseMask 0x03
#define     SAX_Ch9PhaseShift 0
#define SAX_Ch9Function                         14163      // 4 Bits, Bit 7-4
#define     SAX_Ch9FunctionMask 0xF0
#define     SAX_Ch9FunctionShift 4
#define SAX_Ch9PhaseMonitor                     14163      // 1 Bit, Bit 3
#define     SAX_Ch9PhaseMonitorMask 0x08
#define     SAX_Ch9PhaseMonitorShift 3
#define SAX_Ch9RuntimeMode                      14164      // 1 Bit, Bit 7
#define     SAX_Ch9RuntimeModeMask 0x80
#define     SAX_Ch9RuntimeModeShift 7
#define SAX_Ch9AlarmWind                        14164      // 1 Bit, Bit 6
#define     SAX_Ch9AlarmWindMask 0x40
#define     SAX_Ch9AlarmWindShift 6
#define SAX_Ch9AlarmRain                        14164      // 1 Bit, Bit 5
#define     SAX_Ch9AlarmRainMask 0x20
#define     SAX_Ch9AlarmRainShift 5
#define SAX_Ch9AlarmFrost                       14164      // 1 Bit, Bit 4
#define     SAX_Ch9AlarmFrostMask 0x10
#define     SAX_Ch9AlarmFrostShift 4
#define SAX_Ch9AlarmAction                      14164      // 2 Bits, Bit 3-2
#define     SAX_Ch9AlarmActionMask 0x0C
#define     SAX_Ch9AlarmActionShift 2
#define SAX_Ch9LockAction                       14164      // 2 Bits, Bit 1-0
#define     SAX_Ch9LockActionMask 0x03
#define     SAX_Ch9LockActionShift 0
#define SAX_Ch9BusReturnAction                  14165      // 2 Bits, Bit 7-6
#define     SAX_Ch9BusReturnActionMask 0xC0
#define     SAX_Ch9BusReturnActionShift 6
#define SAX_Ch9TimeUp                           14166      // float (4 Byte)
#define SAX_Ch9TimeDown                         14170      // float (4 Byte)
#define SAX_Ch9SlatTime                         14174      // float (4 Byte)
#define SAX_Ch9SlatStep                         14178      // uint8_t
#define SAX_Ch9PauseReverse                     14179      // uint8_t
#define SAX_Ch9EndExtra                         14180      // uint8_t
#define SAX_Ch9CurrentThreshold                 14181      // uint8_t
#define SAX_Ch9TMode                            14165      // 1 Bit, Bit 5
#define     SAX_Ch9TModeMask 0x20
#define     SAX_Ch9TModeShift 5
#define SAX_Ch9TModeByKo                        14165      // 1 Bit, Bit 4
#define     SAX_Ch9TModeByKoMask 0x10
#define     SAX_Ch9TModeByKoShift 4
#define SAX_Ch9TEmergency                       14165      // 2 Bits, Bit 3-2
#define     SAX_Ch9TEmergencyMask 0x0C
#define     SAX_Ch9TEmergencyShift 2
#define SAX_Ch9TContact                         14165      // 1 Bit, Bit 1
#define     SAX_Ch9TContactMask 0x02
#define     SAX_Ch9TContactShift 1
#define SAX_Ch9TSetpoint                        14182      // float (4 Byte)
#define SAX_Ch9THysteresis                      14186      // float (4 Byte)
#define SAX_Ch9TMonitor                         14190      // uint8_t
#define SAX_Ch9TEmergencyPwm                    14191      // uint8_t
#define SAX_Ch9TPwmCycle                        14192      // uint8_t
#define SAX_Ch9TFrost                           14193      // uint8_t
#define SAX_Ch9ForceEnd                         14194      // 2 Bits, Bit 7-6
#define     SAX_Ch9ForceEndMask 0xC0
#define     SAX_Ch9ForceEndShift 6
#define SAX_Ch9LinkMode                         14194      // 3 Bits, Bit 5-3
#define     SAX_Ch9LinkModeMask 0x38
#define     SAX_Ch9LinkModeShift 3
#define SAX_Ch9LinkInit                         14194      // 1 Bit, Bit 2
#define     SAX_Ch9LinkInitMask 0x04
#define     SAX_Ch9LinkInitShift 2
#define SAX_Ch9CountersOn                       14194      // 1 Bit, Bit 1
#define     SAX_Ch9CountersOnMask 0x02
#define     SAX_Ch9CountersOnShift 1
#define SAX_Ch9LoadOn                           14194      // 1 Bit, Bit 0
#define     SAX_Ch9LoadOnMask 0x01
#define     SAX_Ch9LoadOnShift 0
#define SAX_Ch9ForceActive                      14195      // 1 Bit, Bit 7
#define     SAX_Ch9ForceActiveMask 0x80
#define     SAX_Ch9ForceActiveShift 7
#define SAX_Ch9UnderAlarm                       14195      // 1 Bit, Bit 6
#define     SAX_Ch9UnderAlarmMask 0x40
#define     SAX_Ch9UnderAlarmShift 6
#define SAX_Ch9OverAlarm                        14195      // 1 Bit, Bit 5
#define     SAX_Ch9OverAlarmMask 0x20
#define     SAX_Ch9OverAlarmShift 5
#define SAX_Ch9OverOff                          14195      // 1 Bit, Bit 4
#define     SAX_Ch9OverOffMask 0x10
#define     SAX_Ch9OverOffShift 4
#define SAX_Ch9HoursLimit                       14196      // uint16_t
#define SAX_Ch9CyclesLimit                      14198      // uint32_t
#define SAX_Ch9LoadThreshold                    14202      // uint8_t
#define SAX_Ch9UnderThreshold                   14203      // uint16_t
#define SAX_Ch9OverThreshold                    14205      // uint16_t
#define SAX_Ch9AlarmDelay                       14207      // uint8_t
#define SAX_Ch9AutoOn                           14195      // 1 Bit, Bit 3
#define     SAX_Ch9AutoOnMask 0x08
#define     SAX_Ch9AutoOnShift 3
#define SAX_Ch9RestartKo                        14195      // 1 Bit, Bit 2
#define     SAX_Ch9RestartKoMask 0x04
#define     SAX_Ch9RestartKoShift 2
#define SAX_Ch9RestartTime                      14208      // uint16_t
#define SAX_Ch9MeasureOnly                      14195      // 1 Bit, Bit 1
#define     SAX_Ch9MeasureOnlyMask 0x02
#define     SAX_Ch9MeasureOnlyShift 1
#define SAX_Ch9WinOn                            14217      // 1 Bit, Bit 2
#define     SAX_Ch9WinOnMask 0x04
#define     SAX_Ch9WinOnShift 2
#define SAX_Ch9WinTiltOn                        14217      // 1 Bit, Bit 1
#define     SAX_Ch9WinTiltOnMask 0x02
#define     SAX_Ch9WinTiltOnShift 1
#define SAX_Ch9WinOpenInvert                    14217      // 1 Bit, Bit 7
#define     SAX_Ch9WinOpenInvertMask 0x80
#define     SAX_Ch9WinOpenInvertShift 7
#define SAX_Ch9WinTiltInvert                    14217      // 1 Bit, Bit 6
#define     SAX_Ch9WinTiltInvertMask 0x40
#define     SAX_Ch9WinTiltInvertShift 6
#define SAX_Ch9WinOpenPosCtl                    14210      // 2 Bits, Bit 7-6
#define     SAX_Ch9WinOpenPosCtlMask 0xC0
#define     SAX_Ch9WinOpenPosCtlShift 6
#define SAX_Ch9WinOpenSlatCtl                   14210      // 2 Bits, Bit 5-4
#define     SAX_Ch9WinOpenSlatCtlMask 0x30
#define     SAX_Ch9WinOpenSlatCtlShift 4
#define SAX_Ch9WinTiltPosCtl                    14210      // 2 Bits, Bit 3-2
#define     SAX_Ch9WinTiltPosCtlMask 0x0C
#define     SAX_Ch9WinTiltPosCtlShift 2
#define SAX_Ch9WinTiltSlatCtl                   14210      // 2 Bits, Bit 1-0
#define     SAX_Ch9WinTiltSlatCtlMask 0x03
#define     SAX_Ch9WinTiltSlatCtlShift 0
#define SAX_Ch9WinOpenPos                       14211      // uint8_t
#define SAX_Ch9WinOpenSlat                      14212      // uint8_t
#define SAX_Ch9WinTiltPos                       14213      // uint8_t
#define SAX_Ch9WinTiltSlat                      14214      // uint8_t
#define SAX_Ch9WinLockOutOn                     14217      // 1 Bit, Bit 3
#define     SAX_Ch9WinLockOutOnMask 0x08
#define     SAX_Ch9WinLockOutOnShift 3
#define SAX_Ch9WinLockOut                       14215      // uint8_t
#define SAX_Ch9WinWait                          14216      // uint8_t
#define SAX_Ch9WinAfter                         14217      // 2 Bits, Bit 5-4
#define     SAX_Ch9WinAfterMask 0x30
#define     SAX_Ch9WinAfterShift 4
#define SAX_Ch9DsSend                           14220      // 1 Bit, Bit 7
#define     SAX_Ch9DsSendMask 0x80
#define     SAX_Ch9DsSendShift 7
#define SAX_Ch9DsChangePct                      14221      // uint8_t
#define SAX_Ch9DsCyclic                         14222      // uint16_t
#define SAX_Ch9TWinOn                           14218      // 1 Bit, Bit 7
#define     SAX_Ch9TWinOnMask 0x80
#define     SAX_Ch9TWinOnShift 7
#define SAX_Ch9TWinInvert                       14218      // 1 Bit, Bit 6
#define     SAX_Ch9TWinInvertMask 0x40
#define     SAX_Ch9TWinInvertShift 6
#define SAX_Ch9TWinAction                       14218      // 2 Bits, Bit 5-4
#define     SAX_Ch9TWinActionMask 0x30
#define     SAX_Ch9TWinActionShift 4
#define SAX_Ch9TWinDelay                        14219      // uint8_t
#define SAX_Ch10FunctionSel                     14226      // 3 Bits, Bit 7-5
#define     SAX_Ch10FunctionSelMask 0xE0
#define     SAX_Ch10FunctionSelShift 5
#define SAX_Ch10Phase                           14226      // 2 Bits, Bit 1-0
#define     SAX_Ch10PhaseMask 0x03
#define     SAX_Ch10PhaseShift 0
#define SAX_Ch10Function                        14227      // 4 Bits, Bit 7-4
#define     SAX_Ch10FunctionMask 0xF0
#define     SAX_Ch10FunctionShift 4
#define SAX_Ch10PhaseMonitor                    14227      // 1 Bit, Bit 3
#define     SAX_Ch10PhaseMonitorMask 0x08
#define     SAX_Ch10PhaseMonitorShift 3
#define SAX_Ch10RuntimeMode                     14228      // 1 Bit, Bit 7
#define     SAX_Ch10RuntimeModeMask 0x80
#define     SAX_Ch10RuntimeModeShift 7
#define SAX_Ch10AlarmWind                       14228      // 1 Bit, Bit 6
#define     SAX_Ch10AlarmWindMask 0x40
#define     SAX_Ch10AlarmWindShift 6
#define SAX_Ch10AlarmRain                       14228      // 1 Bit, Bit 5
#define     SAX_Ch10AlarmRainMask 0x20
#define     SAX_Ch10AlarmRainShift 5
#define SAX_Ch10AlarmFrost                      14228      // 1 Bit, Bit 4
#define     SAX_Ch10AlarmFrostMask 0x10
#define     SAX_Ch10AlarmFrostShift 4
#define SAX_Ch10AlarmAction                     14228      // 2 Bits, Bit 3-2
#define     SAX_Ch10AlarmActionMask 0x0C
#define     SAX_Ch10AlarmActionShift 2
#define SAX_Ch10LockAction                      14228      // 2 Bits, Bit 1-0
#define     SAX_Ch10LockActionMask 0x03
#define     SAX_Ch10LockActionShift 0
#define SAX_Ch10BusReturnAction                 14229      // 2 Bits, Bit 7-6
#define     SAX_Ch10BusReturnActionMask 0xC0
#define     SAX_Ch10BusReturnActionShift 6
#define SAX_Ch10TimeUp                          14230      // float (4 Byte)
#define SAX_Ch10TimeDown                        14234      // float (4 Byte)
#define SAX_Ch10SlatTime                        14238      // float (4 Byte)
#define SAX_Ch10SlatStep                        14242      // uint8_t
#define SAX_Ch10PauseReverse                    14243      // uint8_t
#define SAX_Ch10EndExtra                        14244      // uint8_t
#define SAX_Ch10CurrentThreshold                14245      // uint8_t
#define SAX_Ch10TMode                           14229      // 1 Bit, Bit 5
#define     SAX_Ch10TModeMask 0x20
#define     SAX_Ch10TModeShift 5
#define SAX_Ch10TModeByKo                       14229      // 1 Bit, Bit 4
#define     SAX_Ch10TModeByKoMask 0x10
#define     SAX_Ch10TModeByKoShift 4
#define SAX_Ch10TEmergency                      14229      // 2 Bits, Bit 3-2
#define     SAX_Ch10TEmergencyMask 0x0C
#define     SAX_Ch10TEmergencyShift 2
#define SAX_Ch10TContact                        14229      // 1 Bit, Bit 1
#define     SAX_Ch10TContactMask 0x02
#define     SAX_Ch10TContactShift 1
#define SAX_Ch10TSetpoint                       14246      // float (4 Byte)
#define SAX_Ch10THysteresis                     14250      // float (4 Byte)
#define SAX_Ch10TMonitor                        14254      // uint8_t
#define SAX_Ch10TEmergencyPwm                   14255      // uint8_t
#define SAX_Ch10TPwmCycle                       14256      // uint8_t
#define SAX_Ch10TFrost                          14257      // uint8_t
#define SAX_Ch10ForceEnd                        14258      // 2 Bits, Bit 7-6
#define     SAX_Ch10ForceEndMask 0xC0
#define     SAX_Ch10ForceEndShift 6
#define SAX_Ch10LinkMode                        14258      // 3 Bits, Bit 5-3
#define     SAX_Ch10LinkModeMask 0x38
#define     SAX_Ch10LinkModeShift 3
#define SAX_Ch10LinkInit                        14258      // 1 Bit, Bit 2
#define     SAX_Ch10LinkInitMask 0x04
#define     SAX_Ch10LinkInitShift 2
#define SAX_Ch10CountersOn                      14258      // 1 Bit, Bit 1
#define     SAX_Ch10CountersOnMask 0x02
#define     SAX_Ch10CountersOnShift 1
#define SAX_Ch10LoadOn                          14258      // 1 Bit, Bit 0
#define     SAX_Ch10LoadOnMask 0x01
#define     SAX_Ch10LoadOnShift 0
#define SAX_Ch10ForceActive                     14259      // 1 Bit, Bit 7
#define     SAX_Ch10ForceActiveMask 0x80
#define     SAX_Ch10ForceActiveShift 7
#define SAX_Ch10UnderAlarm                      14259      // 1 Bit, Bit 6
#define     SAX_Ch10UnderAlarmMask 0x40
#define     SAX_Ch10UnderAlarmShift 6
#define SAX_Ch10OverAlarm                       14259      // 1 Bit, Bit 5
#define     SAX_Ch10OverAlarmMask 0x20
#define     SAX_Ch10OverAlarmShift 5
#define SAX_Ch10OverOff                         14259      // 1 Bit, Bit 4
#define     SAX_Ch10OverOffMask 0x10
#define     SAX_Ch10OverOffShift 4
#define SAX_Ch10HoursLimit                      14260      // uint16_t
#define SAX_Ch10CyclesLimit                     14262      // uint32_t
#define SAX_Ch10LoadThreshold                   14266      // uint8_t
#define SAX_Ch10UnderThreshold                  14267      // uint16_t
#define SAX_Ch10OverThreshold                   14269      // uint16_t
#define SAX_Ch10AlarmDelay                      14271      // uint8_t
#define SAX_Ch10AutoOn                          14259      // 1 Bit, Bit 3
#define     SAX_Ch10AutoOnMask 0x08
#define     SAX_Ch10AutoOnShift 3
#define SAX_Ch10RestartKo                       14259      // 1 Bit, Bit 2
#define     SAX_Ch10RestartKoMask 0x04
#define     SAX_Ch10RestartKoShift 2
#define SAX_Ch10RestartTime                     14272      // uint16_t
#define SAX_Ch10MeasureOnly                     14259      // 1 Bit, Bit 1
#define     SAX_Ch10MeasureOnlyMask 0x02
#define     SAX_Ch10MeasureOnlyShift 1
#define SAX_Ch10WinOn                           14281      // 1 Bit, Bit 2
#define     SAX_Ch10WinOnMask 0x04
#define     SAX_Ch10WinOnShift 2
#define SAX_Ch10WinTiltOn                       14281      // 1 Bit, Bit 1
#define     SAX_Ch10WinTiltOnMask 0x02
#define     SAX_Ch10WinTiltOnShift 1
#define SAX_Ch10WinOpenInvert                   14281      // 1 Bit, Bit 7
#define     SAX_Ch10WinOpenInvertMask 0x80
#define     SAX_Ch10WinOpenInvertShift 7
#define SAX_Ch10WinTiltInvert                   14281      // 1 Bit, Bit 6
#define     SAX_Ch10WinTiltInvertMask 0x40
#define     SAX_Ch10WinTiltInvertShift 6
#define SAX_Ch10WinOpenPosCtl                   14274      // 2 Bits, Bit 7-6
#define     SAX_Ch10WinOpenPosCtlMask 0xC0
#define     SAX_Ch10WinOpenPosCtlShift 6
#define SAX_Ch10WinOpenSlatCtl                  14274      // 2 Bits, Bit 5-4
#define     SAX_Ch10WinOpenSlatCtlMask 0x30
#define     SAX_Ch10WinOpenSlatCtlShift 4
#define SAX_Ch10WinTiltPosCtl                   14274      // 2 Bits, Bit 3-2
#define     SAX_Ch10WinTiltPosCtlMask 0x0C
#define     SAX_Ch10WinTiltPosCtlShift 2
#define SAX_Ch10WinTiltSlatCtl                  14274      // 2 Bits, Bit 1-0
#define     SAX_Ch10WinTiltSlatCtlMask 0x03
#define     SAX_Ch10WinTiltSlatCtlShift 0
#define SAX_Ch10WinOpenPos                      14275      // uint8_t
#define SAX_Ch10WinOpenSlat                     14276      // uint8_t
#define SAX_Ch10WinTiltPos                      14277      // uint8_t
#define SAX_Ch10WinTiltSlat                     14278      // uint8_t
#define SAX_Ch10WinLockOutOn                    14281      // 1 Bit, Bit 3
#define     SAX_Ch10WinLockOutOnMask 0x08
#define     SAX_Ch10WinLockOutOnShift 3
#define SAX_Ch10WinLockOut                      14279      // uint8_t
#define SAX_Ch10WinWait                         14280      // uint8_t
#define SAX_Ch10WinAfter                        14281      // 2 Bits, Bit 5-4
#define     SAX_Ch10WinAfterMask 0x30
#define     SAX_Ch10WinAfterShift 4
#define SAX_Ch10DsSend                          14284      // 1 Bit, Bit 7
#define     SAX_Ch10DsSendMask 0x80
#define     SAX_Ch10DsSendShift 7
#define SAX_Ch10DsChangePct                     14285      // uint8_t
#define SAX_Ch10DsCyclic                        14286      // uint16_t
#define SAX_Ch10TWinOn                          14282      // 1 Bit, Bit 7
#define     SAX_Ch10TWinOnMask 0x80
#define     SAX_Ch10TWinOnShift 7
#define SAX_Ch10TWinInvert                      14282      // 1 Bit, Bit 6
#define     SAX_Ch10TWinInvertMask 0x40
#define     SAX_Ch10TWinInvertShift 6
#define SAX_Ch10TWinAction                      14282      // 2 Bits, Bit 5-4
#define     SAX_Ch10TWinActionMask 0x30
#define     SAX_Ch10TWinActionShift 4
#define SAX_Ch10TWinDelay                       14283      // uint8_t
#define SAX_Ch11FunctionSel                     14290      // 3 Bits, Bit 7-5
#define     SAX_Ch11FunctionSelMask 0xE0
#define     SAX_Ch11FunctionSelShift 5
#define SAX_Ch11Phase                           14290      // 2 Bits, Bit 1-0
#define     SAX_Ch11PhaseMask 0x03
#define     SAX_Ch11PhaseShift 0
#define SAX_Ch11Function                        14291      // 4 Bits, Bit 7-4
#define     SAX_Ch11FunctionMask 0xF0
#define     SAX_Ch11FunctionShift 4
#define SAX_Ch11PhaseMonitor                    14291      // 1 Bit, Bit 3
#define     SAX_Ch11PhaseMonitorMask 0x08
#define     SAX_Ch11PhaseMonitorShift 3
#define SAX_Ch11RuntimeMode                     14292      // 1 Bit, Bit 7
#define     SAX_Ch11RuntimeModeMask 0x80
#define     SAX_Ch11RuntimeModeShift 7
#define SAX_Ch11AlarmWind                       14292      // 1 Bit, Bit 6
#define     SAX_Ch11AlarmWindMask 0x40
#define     SAX_Ch11AlarmWindShift 6
#define SAX_Ch11AlarmRain                       14292      // 1 Bit, Bit 5
#define     SAX_Ch11AlarmRainMask 0x20
#define     SAX_Ch11AlarmRainShift 5
#define SAX_Ch11AlarmFrost                      14292      // 1 Bit, Bit 4
#define     SAX_Ch11AlarmFrostMask 0x10
#define     SAX_Ch11AlarmFrostShift 4
#define SAX_Ch11AlarmAction                     14292      // 2 Bits, Bit 3-2
#define     SAX_Ch11AlarmActionMask 0x0C
#define     SAX_Ch11AlarmActionShift 2
#define SAX_Ch11LockAction                      14292      // 2 Bits, Bit 1-0
#define     SAX_Ch11LockActionMask 0x03
#define     SAX_Ch11LockActionShift 0
#define SAX_Ch11BusReturnAction                 14293      // 2 Bits, Bit 7-6
#define     SAX_Ch11BusReturnActionMask 0xC0
#define     SAX_Ch11BusReturnActionShift 6
#define SAX_Ch11TimeUp                          14294      // float (4 Byte)
#define SAX_Ch11TimeDown                        14298      // float (4 Byte)
#define SAX_Ch11SlatTime                        14302      // float (4 Byte)
#define SAX_Ch11SlatStep                        14306      // uint8_t
#define SAX_Ch11PauseReverse                    14307      // uint8_t
#define SAX_Ch11EndExtra                        14308      // uint8_t
#define SAX_Ch11CurrentThreshold                14309      // uint8_t
#define SAX_Ch11TMode                           14293      // 1 Bit, Bit 5
#define     SAX_Ch11TModeMask 0x20
#define     SAX_Ch11TModeShift 5
#define SAX_Ch11TModeByKo                       14293      // 1 Bit, Bit 4
#define     SAX_Ch11TModeByKoMask 0x10
#define     SAX_Ch11TModeByKoShift 4
#define SAX_Ch11TEmergency                      14293      // 2 Bits, Bit 3-2
#define     SAX_Ch11TEmergencyMask 0x0C
#define     SAX_Ch11TEmergencyShift 2
#define SAX_Ch11TContact                        14293      // 1 Bit, Bit 1
#define     SAX_Ch11TContactMask 0x02
#define     SAX_Ch11TContactShift 1
#define SAX_Ch11TSetpoint                       14310      // float (4 Byte)
#define SAX_Ch11THysteresis                     14314      // float (4 Byte)
#define SAX_Ch11TMonitor                        14318      // uint8_t
#define SAX_Ch11TEmergencyPwm                   14319      // uint8_t
#define SAX_Ch11TPwmCycle                       14320      // uint8_t
#define SAX_Ch11TFrost                          14321      // uint8_t
#define SAX_Ch11ForceEnd                        14322      // 2 Bits, Bit 7-6
#define     SAX_Ch11ForceEndMask 0xC0
#define     SAX_Ch11ForceEndShift 6
#define SAX_Ch11LinkMode                        14322      // 3 Bits, Bit 5-3
#define     SAX_Ch11LinkModeMask 0x38
#define     SAX_Ch11LinkModeShift 3
#define SAX_Ch11LinkInit                        14322      // 1 Bit, Bit 2
#define     SAX_Ch11LinkInitMask 0x04
#define     SAX_Ch11LinkInitShift 2
#define SAX_Ch11CountersOn                      14322      // 1 Bit, Bit 1
#define     SAX_Ch11CountersOnMask 0x02
#define     SAX_Ch11CountersOnShift 1
#define SAX_Ch11LoadOn                          14322      // 1 Bit, Bit 0
#define     SAX_Ch11LoadOnMask 0x01
#define     SAX_Ch11LoadOnShift 0
#define SAX_Ch11ForceActive                     14323      // 1 Bit, Bit 7
#define     SAX_Ch11ForceActiveMask 0x80
#define     SAX_Ch11ForceActiveShift 7
#define SAX_Ch11UnderAlarm                      14323      // 1 Bit, Bit 6
#define     SAX_Ch11UnderAlarmMask 0x40
#define     SAX_Ch11UnderAlarmShift 6
#define SAX_Ch11OverAlarm                       14323      // 1 Bit, Bit 5
#define     SAX_Ch11OverAlarmMask 0x20
#define     SAX_Ch11OverAlarmShift 5
#define SAX_Ch11OverOff                         14323      // 1 Bit, Bit 4
#define     SAX_Ch11OverOffMask 0x10
#define     SAX_Ch11OverOffShift 4
#define SAX_Ch11HoursLimit                      14324      // uint16_t
#define SAX_Ch11CyclesLimit                     14326      // uint32_t
#define SAX_Ch11LoadThreshold                   14330      // uint8_t
#define SAX_Ch11UnderThreshold                  14331      // uint16_t
#define SAX_Ch11OverThreshold                   14333      // uint16_t
#define SAX_Ch11AlarmDelay                      14335      // uint8_t
#define SAX_Ch11AutoOn                          14323      // 1 Bit, Bit 3
#define     SAX_Ch11AutoOnMask 0x08
#define     SAX_Ch11AutoOnShift 3
#define SAX_Ch11RestartKo                       14323      // 1 Bit, Bit 2
#define     SAX_Ch11RestartKoMask 0x04
#define     SAX_Ch11RestartKoShift 2
#define SAX_Ch11RestartTime                     14336      // uint16_t
#define SAX_Ch11MeasureOnly                     14323      // 1 Bit, Bit 1
#define     SAX_Ch11MeasureOnlyMask 0x02
#define     SAX_Ch11MeasureOnlyShift 1
#define SAX_Ch11WinOn                           14345      // 1 Bit, Bit 2
#define     SAX_Ch11WinOnMask 0x04
#define     SAX_Ch11WinOnShift 2
#define SAX_Ch11WinTiltOn                       14345      // 1 Bit, Bit 1
#define     SAX_Ch11WinTiltOnMask 0x02
#define     SAX_Ch11WinTiltOnShift 1
#define SAX_Ch11WinOpenInvert                   14345      // 1 Bit, Bit 7
#define     SAX_Ch11WinOpenInvertMask 0x80
#define     SAX_Ch11WinOpenInvertShift 7
#define SAX_Ch11WinTiltInvert                   14345      // 1 Bit, Bit 6
#define     SAX_Ch11WinTiltInvertMask 0x40
#define     SAX_Ch11WinTiltInvertShift 6
#define SAX_Ch11WinOpenPosCtl                   14338      // 2 Bits, Bit 7-6
#define     SAX_Ch11WinOpenPosCtlMask 0xC0
#define     SAX_Ch11WinOpenPosCtlShift 6
#define SAX_Ch11WinOpenSlatCtl                  14338      // 2 Bits, Bit 5-4
#define     SAX_Ch11WinOpenSlatCtlMask 0x30
#define     SAX_Ch11WinOpenSlatCtlShift 4
#define SAX_Ch11WinTiltPosCtl                   14338      // 2 Bits, Bit 3-2
#define     SAX_Ch11WinTiltPosCtlMask 0x0C
#define     SAX_Ch11WinTiltPosCtlShift 2
#define SAX_Ch11WinTiltSlatCtl                  14338      // 2 Bits, Bit 1-0
#define     SAX_Ch11WinTiltSlatCtlMask 0x03
#define     SAX_Ch11WinTiltSlatCtlShift 0
#define SAX_Ch11WinOpenPos                      14339      // uint8_t
#define SAX_Ch11WinOpenSlat                     14340      // uint8_t
#define SAX_Ch11WinTiltPos                      14341      // uint8_t
#define SAX_Ch11WinTiltSlat                     14342      // uint8_t
#define SAX_Ch11WinLockOutOn                    14345      // 1 Bit, Bit 3
#define     SAX_Ch11WinLockOutOnMask 0x08
#define     SAX_Ch11WinLockOutOnShift 3
#define SAX_Ch11WinLockOut                      14343      // uint8_t
#define SAX_Ch11WinWait                         14344      // uint8_t
#define SAX_Ch11WinAfter                        14345      // 2 Bits, Bit 5-4
#define     SAX_Ch11WinAfterMask 0x30
#define     SAX_Ch11WinAfterShift 4
#define SAX_Ch11DsSend                          14348      // 1 Bit, Bit 7
#define     SAX_Ch11DsSendMask 0x80
#define     SAX_Ch11DsSendShift 7
#define SAX_Ch11DsChangePct                     14349      // uint8_t
#define SAX_Ch11DsCyclic                        14350      // uint16_t
#define SAX_Ch11TWinOn                          14346      // 1 Bit, Bit 7
#define     SAX_Ch11TWinOnMask 0x80
#define     SAX_Ch11TWinOnShift 7
#define SAX_Ch11TWinInvert                      14346      // 1 Bit, Bit 6
#define     SAX_Ch11TWinInvertMask 0x40
#define     SAX_Ch11TWinInvertShift 6
#define SAX_Ch11TWinAction                      14346      // 2 Bits, Bit 5-4
#define     SAX_Ch11TWinActionMask 0x30
#define     SAX_Ch11TWinActionShift 4
#define SAX_Ch11TWinDelay                       14347      // uint8_t
#define SAX_Ch12FunctionSel                     14354      // 3 Bits, Bit 7-5
#define     SAX_Ch12FunctionSelMask 0xE0
#define     SAX_Ch12FunctionSelShift 5
#define SAX_Ch12Phase                           14354      // 2 Bits, Bit 1-0
#define     SAX_Ch12PhaseMask 0x03
#define     SAX_Ch12PhaseShift 0
#define SAX_Ch12Function                        14355      // 4 Bits, Bit 7-4
#define     SAX_Ch12FunctionMask 0xF0
#define     SAX_Ch12FunctionShift 4
#define SAX_Ch12PhaseMonitor                    14355      // 1 Bit, Bit 3
#define     SAX_Ch12PhaseMonitorMask 0x08
#define     SAX_Ch12PhaseMonitorShift 3
#define SAX_Ch12RuntimeMode                     14356      // 1 Bit, Bit 7
#define     SAX_Ch12RuntimeModeMask 0x80
#define     SAX_Ch12RuntimeModeShift 7
#define SAX_Ch12AlarmWind                       14356      // 1 Bit, Bit 6
#define     SAX_Ch12AlarmWindMask 0x40
#define     SAX_Ch12AlarmWindShift 6
#define SAX_Ch12AlarmRain                       14356      // 1 Bit, Bit 5
#define     SAX_Ch12AlarmRainMask 0x20
#define     SAX_Ch12AlarmRainShift 5
#define SAX_Ch12AlarmFrost                      14356      // 1 Bit, Bit 4
#define     SAX_Ch12AlarmFrostMask 0x10
#define     SAX_Ch12AlarmFrostShift 4
#define SAX_Ch12AlarmAction                     14356      // 2 Bits, Bit 3-2
#define     SAX_Ch12AlarmActionMask 0x0C
#define     SAX_Ch12AlarmActionShift 2
#define SAX_Ch12LockAction                      14356      // 2 Bits, Bit 1-0
#define     SAX_Ch12LockActionMask 0x03
#define     SAX_Ch12LockActionShift 0
#define SAX_Ch12BusReturnAction                 14357      // 2 Bits, Bit 7-6
#define     SAX_Ch12BusReturnActionMask 0xC0
#define     SAX_Ch12BusReturnActionShift 6
#define SAX_Ch12TimeUp                          14358      // float (4 Byte)
#define SAX_Ch12TimeDown                        14362      // float (4 Byte)
#define SAX_Ch12SlatTime                        14366      // float (4 Byte)
#define SAX_Ch12SlatStep                        14370      // uint8_t
#define SAX_Ch12PauseReverse                    14371      // uint8_t
#define SAX_Ch12EndExtra                        14372      // uint8_t
#define SAX_Ch12CurrentThreshold                14373      // uint8_t
#define SAX_Ch12TMode                           14357      // 1 Bit, Bit 5
#define     SAX_Ch12TModeMask 0x20
#define     SAX_Ch12TModeShift 5
#define SAX_Ch12TModeByKo                       14357      // 1 Bit, Bit 4
#define     SAX_Ch12TModeByKoMask 0x10
#define     SAX_Ch12TModeByKoShift 4
#define SAX_Ch12TEmergency                      14357      // 2 Bits, Bit 3-2
#define     SAX_Ch12TEmergencyMask 0x0C
#define     SAX_Ch12TEmergencyShift 2
#define SAX_Ch12TContact                        14357      // 1 Bit, Bit 1
#define     SAX_Ch12TContactMask 0x02
#define     SAX_Ch12TContactShift 1
#define SAX_Ch12TSetpoint                       14374      // float (4 Byte)
#define SAX_Ch12THysteresis                     14378      // float (4 Byte)
#define SAX_Ch12TMonitor                        14382      // uint8_t
#define SAX_Ch12TEmergencyPwm                   14383      // uint8_t
#define SAX_Ch12TPwmCycle                       14384      // uint8_t
#define SAX_Ch12TFrost                          14385      // uint8_t
#define SAX_Ch12ForceEnd                        14386      // 2 Bits, Bit 7-6
#define     SAX_Ch12ForceEndMask 0xC0
#define     SAX_Ch12ForceEndShift 6
#define SAX_Ch12LinkMode                        14386      // 3 Bits, Bit 5-3
#define     SAX_Ch12LinkModeMask 0x38
#define     SAX_Ch12LinkModeShift 3
#define SAX_Ch12LinkInit                        14386      // 1 Bit, Bit 2
#define     SAX_Ch12LinkInitMask 0x04
#define     SAX_Ch12LinkInitShift 2
#define SAX_Ch12CountersOn                      14386      // 1 Bit, Bit 1
#define     SAX_Ch12CountersOnMask 0x02
#define     SAX_Ch12CountersOnShift 1
#define SAX_Ch12LoadOn                          14386      // 1 Bit, Bit 0
#define     SAX_Ch12LoadOnMask 0x01
#define     SAX_Ch12LoadOnShift 0
#define SAX_Ch12ForceActive                     14387      // 1 Bit, Bit 7
#define     SAX_Ch12ForceActiveMask 0x80
#define     SAX_Ch12ForceActiveShift 7
#define SAX_Ch12UnderAlarm                      14387      // 1 Bit, Bit 6
#define     SAX_Ch12UnderAlarmMask 0x40
#define     SAX_Ch12UnderAlarmShift 6
#define SAX_Ch12OverAlarm                       14387      // 1 Bit, Bit 5
#define     SAX_Ch12OverAlarmMask 0x20
#define     SAX_Ch12OverAlarmShift 5
#define SAX_Ch12OverOff                         14387      // 1 Bit, Bit 4
#define     SAX_Ch12OverOffMask 0x10
#define     SAX_Ch12OverOffShift 4
#define SAX_Ch12HoursLimit                      14388      // uint16_t
#define SAX_Ch12CyclesLimit                     14390      // uint32_t
#define SAX_Ch12LoadThreshold                   14394      // uint8_t
#define SAX_Ch12UnderThreshold                  14395      // uint16_t
#define SAX_Ch12OverThreshold                   14397      // uint16_t
#define SAX_Ch12AlarmDelay                      14399      // uint8_t
#define SAX_Ch12AutoOn                          14387      // 1 Bit, Bit 3
#define     SAX_Ch12AutoOnMask 0x08
#define     SAX_Ch12AutoOnShift 3
#define SAX_Ch12RestartKo                       14387      // 1 Bit, Bit 2
#define     SAX_Ch12RestartKoMask 0x04
#define     SAX_Ch12RestartKoShift 2
#define SAX_Ch12RestartTime                     14400      // uint16_t
#define SAX_Ch12MeasureOnly                     14387      // 1 Bit, Bit 1
#define     SAX_Ch12MeasureOnlyMask 0x02
#define     SAX_Ch12MeasureOnlyShift 1
#define SAX_Ch12WinOn                           14409      // 1 Bit, Bit 2
#define     SAX_Ch12WinOnMask 0x04
#define     SAX_Ch12WinOnShift 2
#define SAX_Ch12WinTiltOn                       14409      // 1 Bit, Bit 1
#define     SAX_Ch12WinTiltOnMask 0x02
#define     SAX_Ch12WinTiltOnShift 1
#define SAX_Ch12WinOpenInvert                   14409      // 1 Bit, Bit 7
#define     SAX_Ch12WinOpenInvertMask 0x80
#define     SAX_Ch12WinOpenInvertShift 7
#define SAX_Ch12WinTiltInvert                   14409      // 1 Bit, Bit 6
#define     SAX_Ch12WinTiltInvertMask 0x40
#define     SAX_Ch12WinTiltInvertShift 6
#define SAX_Ch12WinOpenPosCtl                   14402      // 2 Bits, Bit 7-6
#define     SAX_Ch12WinOpenPosCtlMask 0xC0
#define     SAX_Ch12WinOpenPosCtlShift 6
#define SAX_Ch12WinOpenSlatCtl                  14402      // 2 Bits, Bit 5-4
#define     SAX_Ch12WinOpenSlatCtlMask 0x30
#define     SAX_Ch12WinOpenSlatCtlShift 4
#define SAX_Ch12WinTiltPosCtl                   14402      // 2 Bits, Bit 3-2
#define     SAX_Ch12WinTiltPosCtlMask 0x0C
#define     SAX_Ch12WinTiltPosCtlShift 2
#define SAX_Ch12WinTiltSlatCtl                  14402      // 2 Bits, Bit 1-0
#define     SAX_Ch12WinTiltSlatCtlMask 0x03
#define     SAX_Ch12WinTiltSlatCtlShift 0
#define SAX_Ch12WinOpenPos                      14403      // uint8_t
#define SAX_Ch12WinOpenSlat                     14404      // uint8_t
#define SAX_Ch12WinTiltPos                      14405      // uint8_t
#define SAX_Ch12WinTiltSlat                     14406      // uint8_t
#define SAX_Ch12WinLockOutOn                    14409      // 1 Bit, Bit 3
#define     SAX_Ch12WinLockOutOnMask 0x08
#define     SAX_Ch12WinLockOutOnShift 3
#define SAX_Ch12WinLockOut                      14407      // uint8_t
#define SAX_Ch12WinWait                         14408      // uint8_t
#define SAX_Ch12WinAfter                        14409      // 2 Bits, Bit 5-4
#define     SAX_Ch12WinAfterMask 0x30
#define     SAX_Ch12WinAfterShift 4
#define SAX_Ch12DsSend                          14412      // 1 Bit, Bit 7
#define     SAX_Ch12DsSendMask 0x80
#define     SAX_Ch12DsSendShift 7
#define SAX_Ch12DsChangePct                     14413      // uint8_t
#define SAX_Ch12DsCyclic                        14414      // uint16_t
#define SAX_Ch12TWinOn                          14410      // 1 Bit, Bit 7
#define     SAX_Ch12TWinOnMask 0x80
#define     SAX_Ch12TWinOnShift 7
#define SAX_Ch12TWinInvert                      14410      // 1 Bit, Bit 6
#define     SAX_Ch12TWinInvertMask 0x40
#define     SAX_Ch12TWinInvertShift 6
#define SAX_Ch12TWinAction                      14410      // 2 Bits, Bit 5-4
#define     SAX_Ch12TWinActionMask 0x30
#define     SAX_Ch12TWinActionShift 4
#define SAX_Ch12TWinDelay                       14411      // uint8_t
#define SAX_PhasePowerSend                      14418      // 1 Bit, Bit 7
#define     SAX_PhasePowerSendMask 0x80
#define     SAX_PhasePowerSendShift 7
#define SAX_PhaseAuto                           14418      // 1 Bit, Bit 6
#define     SAX_PhaseAutoMask 0x40
#define     SAX_PhaseAutoShift 6

// Funktion
#define ParamSAX_Ch1FunctionSel                      ((knx.paramByte(SAX_Ch1FunctionSel) & SAX_Ch1FunctionSelMask) >> SAX_Ch1FunctionSelShift)
// Phase
#define ParamSAX_Ch1Phase                            (knx.paramByte(SAX_Ch1Phase) & SAX_Ch1PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch1Function                         ((knx.paramByte(SAX_Ch1Function) & SAX_Ch1FunctionMask) >> SAX_Ch1FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch1PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch1PhaseMonitor) & SAX_Ch1PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch1RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch1RuntimeMode) & SAX_Ch1RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch1AlarmWind                        ((bool)(knx.paramByte(SAX_Ch1AlarmWind) & SAX_Ch1AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch1AlarmRain                        ((bool)(knx.paramByte(SAX_Ch1AlarmRain) & SAX_Ch1AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch1AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch1AlarmFrost) & SAX_Ch1AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch1AlarmAction                      ((knx.paramByte(SAX_Ch1AlarmAction) & SAX_Ch1AlarmActionMask) >> SAX_Ch1AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch1LockAction                       (knx.paramByte(SAX_Ch1LockAction) & SAX_Ch1LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch1BusReturnAction                  ((knx.paramByte(SAX_Ch1BusReturnAction) & SAX_Ch1BusReturnActionMask) >> SAX_Ch1BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch1TimeUp                           (knx.paramFloat(SAX_Ch1TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch1TimeDown                         (knx.paramFloat(SAX_Ch1TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch1SlatTime                         (knx.paramFloat(SAX_Ch1SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch1SlatStep                         (knx.paramByte(SAX_Ch1SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch1PauseReverse                     (knx.paramByte(SAX_Ch1PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch1EndExtra                         (knx.paramByte(SAX_Ch1EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch1CurrentThreshold                 (knx.paramByte(SAX_Ch1CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch1TMode                            ((bool)(knx.paramByte(SAX_Ch1TMode) & SAX_Ch1TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch1TModeByKo                        ((bool)(knx.paramByte(SAX_Ch1TModeByKo) & SAX_Ch1TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch1TEmergency                       ((knx.paramByte(SAX_Ch1TEmergency) & SAX_Ch1TEmergencyMask) >> SAX_Ch1TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch1TContact                         ((bool)(knx.paramByte(SAX_Ch1TContact) & SAX_Ch1TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch1TSetpoint                        (knx.paramFloat(SAX_Ch1TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch1THysteresis                      (knx.paramFloat(SAX_Ch1THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch1TMonitor                         (knx.paramByte(SAX_Ch1TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch1TEmergencyPwm                    (knx.paramByte(SAX_Ch1TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch1TPwmCycle                        (knx.paramByte(SAX_Ch1TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch1TFrost                           (knx.paramByte(SAX_Ch1TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch1ForceEnd                         ((knx.paramByte(SAX_Ch1ForceEnd) & SAX_Ch1ForceEndMask) >> SAX_Ch1ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch1LinkMode                         ((knx.paramByte(SAX_Ch1LinkMode) & SAX_Ch1LinkModeMask) >> SAX_Ch1LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch1LinkInit                         ((bool)(knx.paramByte(SAX_Ch1LinkInit) & SAX_Ch1LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch1CountersOn                       ((bool)(knx.paramByte(SAX_Ch1CountersOn) & SAX_Ch1CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch1LoadOn                           ((bool)(knx.paramByte(SAX_Ch1LoadOn) & SAX_Ch1LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch1ForceActive                      ((bool)(knx.paramByte(SAX_Ch1ForceActive) & SAX_Ch1ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch1UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch1UnderAlarm) & SAX_Ch1UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch1OverAlarm                        ((bool)(knx.paramByte(SAX_Ch1OverAlarm) & SAX_Ch1OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch1OverOff                          ((bool)(knx.paramByte(SAX_Ch1OverOff) & SAX_Ch1OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch1HoursLimit                       (knx.paramWord(SAX_Ch1HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch1CyclesLimit                      (knx.paramInt(SAX_Ch1CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch1LoadThreshold                    (knx.paramByte(SAX_Ch1LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch1UnderThreshold                   (knx.paramWord(SAX_Ch1UnderThreshold))
// Überstrom über
#define ParamSAX_Ch1OverThreshold                    (knx.paramWord(SAX_Ch1OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch1AlarmDelay                       (knx.paramByte(SAX_Ch1AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch1AutoOn                           ((bool)(knx.paramByte(SAX_Ch1AutoOn) & SAX_Ch1AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch1RestartKo                        ((bool)(knx.paramByte(SAX_Ch1RestartKo) & SAX_Ch1RestartKoMask))
// Auszeit
#define ParamSAX_Ch1RestartTime                      (knx.paramWord(SAX_Ch1RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch1MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch1MeasureOnly) & SAX_Ch1MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch1WinOn                            ((bool)(knx.paramByte(SAX_Ch1WinOn) & SAX_Ch1WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch1WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch1WinTiltOn) & SAX_Ch1WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch1WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch1WinOpenInvert) & SAX_Ch1WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch1WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch1WinTiltInvert) & SAX_Ch1WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch1WinOpenPosCtl                    ((knx.paramByte(SAX_Ch1WinOpenPosCtl) & SAX_Ch1WinOpenPosCtlMask) >> SAX_Ch1WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch1WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch1WinOpenSlatCtl) & SAX_Ch1WinOpenSlatCtlMask) >> SAX_Ch1WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch1WinTiltPosCtl                    ((knx.paramByte(SAX_Ch1WinTiltPosCtl) & SAX_Ch1WinTiltPosCtlMask) >> SAX_Ch1WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch1WinTiltSlatCtl                   (knx.paramByte(SAX_Ch1WinTiltSlatCtl) & SAX_Ch1WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch1WinOpenPos                       (knx.paramByte(SAX_Ch1WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch1WinOpenSlat                      (knx.paramByte(SAX_Ch1WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch1WinTiltPos                       (knx.paramByte(SAX_Ch1WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch1WinTiltSlat                      (knx.paramByte(SAX_Ch1WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch1WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch1WinLockOutOn) & SAX_Ch1WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch1WinLockOut                       (knx.paramByte(SAX_Ch1WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch1WinWait                          (knx.paramByte(SAX_Ch1WinWait))
// Nach dem Schließen
#define ParamSAX_Ch1WinAfter                         ((knx.paramByte(SAX_Ch1WinAfter) & SAX_Ch1WinAfterMask) >> SAX_Ch1WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch1DsSend                           ((bool)(knx.paramByte(SAX_Ch1DsSend) & SAX_Ch1DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch1DsChangePct                      (knx.paramByte(SAX_Ch1DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch1DsCyclic                         (knx.paramWord(SAX_Ch1DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch1TWinOn                           ((bool)(knx.paramByte(SAX_Ch1TWinOn) & SAX_Ch1TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch1TWinInvert                       ((bool)(knx.paramByte(SAX_Ch1TWinInvert) & SAX_Ch1TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch1TWinAction                       ((knx.paramByte(SAX_Ch1TWinAction) & SAX_Ch1TWinActionMask) >> SAX_Ch1TWinActionShift)
// Verzögerung
#define ParamSAX_Ch1TWinDelay                        (knx.paramByte(SAX_Ch1TWinDelay))
// Funktion
#define ParamSAX_Ch2FunctionSel                      ((knx.paramByte(SAX_Ch2FunctionSel) & SAX_Ch2FunctionSelMask) >> SAX_Ch2FunctionSelShift)
// Phase
#define ParamSAX_Ch2Phase                            (knx.paramByte(SAX_Ch2Phase) & SAX_Ch2PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch2Function                         ((knx.paramByte(SAX_Ch2Function) & SAX_Ch2FunctionMask) >> SAX_Ch2FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch2PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch2PhaseMonitor) & SAX_Ch2PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch2RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch2RuntimeMode) & SAX_Ch2RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch2AlarmWind                        ((bool)(knx.paramByte(SAX_Ch2AlarmWind) & SAX_Ch2AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch2AlarmRain                        ((bool)(knx.paramByte(SAX_Ch2AlarmRain) & SAX_Ch2AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch2AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch2AlarmFrost) & SAX_Ch2AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch2AlarmAction                      ((knx.paramByte(SAX_Ch2AlarmAction) & SAX_Ch2AlarmActionMask) >> SAX_Ch2AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch2LockAction                       (knx.paramByte(SAX_Ch2LockAction) & SAX_Ch2LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch2BusReturnAction                  ((knx.paramByte(SAX_Ch2BusReturnAction) & SAX_Ch2BusReturnActionMask) >> SAX_Ch2BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch2TimeUp                           (knx.paramFloat(SAX_Ch2TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch2TimeDown                         (knx.paramFloat(SAX_Ch2TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch2SlatTime                         (knx.paramFloat(SAX_Ch2SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch2SlatStep                         (knx.paramByte(SAX_Ch2SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch2PauseReverse                     (knx.paramByte(SAX_Ch2PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch2EndExtra                         (knx.paramByte(SAX_Ch2EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch2CurrentThreshold                 (knx.paramByte(SAX_Ch2CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch2TMode                            ((bool)(knx.paramByte(SAX_Ch2TMode) & SAX_Ch2TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch2TModeByKo                        ((bool)(knx.paramByte(SAX_Ch2TModeByKo) & SAX_Ch2TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch2TEmergency                       ((knx.paramByte(SAX_Ch2TEmergency) & SAX_Ch2TEmergencyMask) >> SAX_Ch2TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch2TContact                         ((bool)(knx.paramByte(SAX_Ch2TContact) & SAX_Ch2TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch2TSetpoint                        (knx.paramFloat(SAX_Ch2TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch2THysteresis                      (knx.paramFloat(SAX_Ch2THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch2TMonitor                         (knx.paramByte(SAX_Ch2TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch2TEmergencyPwm                    (knx.paramByte(SAX_Ch2TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch2TPwmCycle                        (knx.paramByte(SAX_Ch2TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch2TFrost                           (knx.paramByte(SAX_Ch2TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch2ForceEnd                         ((knx.paramByte(SAX_Ch2ForceEnd) & SAX_Ch2ForceEndMask) >> SAX_Ch2ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch2LinkMode                         ((knx.paramByte(SAX_Ch2LinkMode) & SAX_Ch2LinkModeMask) >> SAX_Ch2LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch2LinkInit                         ((bool)(knx.paramByte(SAX_Ch2LinkInit) & SAX_Ch2LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch2CountersOn                       ((bool)(knx.paramByte(SAX_Ch2CountersOn) & SAX_Ch2CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch2LoadOn                           ((bool)(knx.paramByte(SAX_Ch2LoadOn) & SAX_Ch2LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch2ForceActive                      ((bool)(knx.paramByte(SAX_Ch2ForceActive) & SAX_Ch2ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch2UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch2UnderAlarm) & SAX_Ch2UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch2OverAlarm                        ((bool)(knx.paramByte(SAX_Ch2OverAlarm) & SAX_Ch2OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch2OverOff                          ((bool)(knx.paramByte(SAX_Ch2OverOff) & SAX_Ch2OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch2HoursLimit                       (knx.paramWord(SAX_Ch2HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch2CyclesLimit                      (knx.paramInt(SAX_Ch2CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch2LoadThreshold                    (knx.paramByte(SAX_Ch2LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch2UnderThreshold                   (knx.paramWord(SAX_Ch2UnderThreshold))
// Überstrom über
#define ParamSAX_Ch2OverThreshold                    (knx.paramWord(SAX_Ch2OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch2AlarmDelay                       (knx.paramByte(SAX_Ch2AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch2AutoOn                           ((bool)(knx.paramByte(SAX_Ch2AutoOn) & SAX_Ch2AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch2RestartKo                        ((bool)(knx.paramByte(SAX_Ch2RestartKo) & SAX_Ch2RestartKoMask))
// Auszeit
#define ParamSAX_Ch2RestartTime                      (knx.paramWord(SAX_Ch2RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch2MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch2MeasureOnly) & SAX_Ch2MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch2WinOn                            ((bool)(knx.paramByte(SAX_Ch2WinOn) & SAX_Ch2WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch2WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch2WinTiltOn) & SAX_Ch2WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch2WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch2WinOpenInvert) & SAX_Ch2WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch2WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch2WinTiltInvert) & SAX_Ch2WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch2WinOpenPosCtl                    ((knx.paramByte(SAX_Ch2WinOpenPosCtl) & SAX_Ch2WinOpenPosCtlMask) >> SAX_Ch2WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch2WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch2WinOpenSlatCtl) & SAX_Ch2WinOpenSlatCtlMask) >> SAX_Ch2WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch2WinTiltPosCtl                    ((knx.paramByte(SAX_Ch2WinTiltPosCtl) & SAX_Ch2WinTiltPosCtlMask) >> SAX_Ch2WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch2WinTiltSlatCtl                   (knx.paramByte(SAX_Ch2WinTiltSlatCtl) & SAX_Ch2WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch2WinOpenPos                       (knx.paramByte(SAX_Ch2WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch2WinOpenSlat                      (knx.paramByte(SAX_Ch2WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch2WinTiltPos                       (knx.paramByte(SAX_Ch2WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch2WinTiltSlat                      (knx.paramByte(SAX_Ch2WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch2WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch2WinLockOutOn) & SAX_Ch2WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch2WinLockOut                       (knx.paramByte(SAX_Ch2WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch2WinWait                          (knx.paramByte(SAX_Ch2WinWait))
// Nach dem Schließen
#define ParamSAX_Ch2WinAfter                         ((knx.paramByte(SAX_Ch2WinAfter) & SAX_Ch2WinAfterMask) >> SAX_Ch2WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch2DsSend                           ((bool)(knx.paramByte(SAX_Ch2DsSend) & SAX_Ch2DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch2DsChangePct                      (knx.paramByte(SAX_Ch2DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch2DsCyclic                         (knx.paramWord(SAX_Ch2DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch2TWinOn                           ((bool)(knx.paramByte(SAX_Ch2TWinOn) & SAX_Ch2TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch2TWinInvert                       ((bool)(knx.paramByte(SAX_Ch2TWinInvert) & SAX_Ch2TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch2TWinAction                       ((knx.paramByte(SAX_Ch2TWinAction) & SAX_Ch2TWinActionMask) >> SAX_Ch2TWinActionShift)
// Verzögerung
#define ParamSAX_Ch2TWinDelay                        (knx.paramByte(SAX_Ch2TWinDelay))
// Funktion
#define ParamSAX_Ch3FunctionSel                      ((knx.paramByte(SAX_Ch3FunctionSel) & SAX_Ch3FunctionSelMask) >> SAX_Ch3FunctionSelShift)
// Phase
#define ParamSAX_Ch3Phase                            (knx.paramByte(SAX_Ch3Phase) & SAX_Ch3PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch3Function                         ((knx.paramByte(SAX_Ch3Function) & SAX_Ch3FunctionMask) >> SAX_Ch3FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch3PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch3PhaseMonitor) & SAX_Ch3PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch3RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch3RuntimeMode) & SAX_Ch3RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch3AlarmWind                        ((bool)(knx.paramByte(SAX_Ch3AlarmWind) & SAX_Ch3AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch3AlarmRain                        ((bool)(knx.paramByte(SAX_Ch3AlarmRain) & SAX_Ch3AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch3AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch3AlarmFrost) & SAX_Ch3AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch3AlarmAction                      ((knx.paramByte(SAX_Ch3AlarmAction) & SAX_Ch3AlarmActionMask) >> SAX_Ch3AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch3LockAction                       (knx.paramByte(SAX_Ch3LockAction) & SAX_Ch3LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch3BusReturnAction                  ((knx.paramByte(SAX_Ch3BusReturnAction) & SAX_Ch3BusReturnActionMask) >> SAX_Ch3BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch3TimeUp                           (knx.paramFloat(SAX_Ch3TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch3TimeDown                         (knx.paramFloat(SAX_Ch3TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch3SlatTime                         (knx.paramFloat(SAX_Ch3SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch3SlatStep                         (knx.paramByte(SAX_Ch3SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch3PauseReverse                     (knx.paramByte(SAX_Ch3PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch3EndExtra                         (knx.paramByte(SAX_Ch3EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch3CurrentThreshold                 (knx.paramByte(SAX_Ch3CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch3TMode                            ((bool)(knx.paramByte(SAX_Ch3TMode) & SAX_Ch3TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch3TModeByKo                        ((bool)(knx.paramByte(SAX_Ch3TModeByKo) & SAX_Ch3TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch3TEmergency                       ((knx.paramByte(SAX_Ch3TEmergency) & SAX_Ch3TEmergencyMask) >> SAX_Ch3TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch3TContact                         ((bool)(knx.paramByte(SAX_Ch3TContact) & SAX_Ch3TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch3TSetpoint                        (knx.paramFloat(SAX_Ch3TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch3THysteresis                      (knx.paramFloat(SAX_Ch3THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch3TMonitor                         (knx.paramByte(SAX_Ch3TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch3TEmergencyPwm                    (knx.paramByte(SAX_Ch3TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch3TPwmCycle                        (knx.paramByte(SAX_Ch3TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch3TFrost                           (knx.paramByte(SAX_Ch3TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch3ForceEnd                         ((knx.paramByte(SAX_Ch3ForceEnd) & SAX_Ch3ForceEndMask) >> SAX_Ch3ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch3LinkMode                         ((knx.paramByte(SAX_Ch3LinkMode) & SAX_Ch3LinkModeMask) >> SAX_Ch3LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch3LinkInit                         ((bool)(knx.paramByte(SAX_Ch3LinkInit) & SAX_Ch3LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch3CountersOn                       ((bool)(knx.paramByte(SAX_Ch3CountersOn) & SAX_Ch3CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch3LoadOn                           ((bool)(knx.paramByte(SAX_Ch3LoadOn) & SAX_Ch3LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch3ForceActive                      ((bool)(knx.paramByte(SAX_Ch3ForceActive) & SAX_Ch3ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch3UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch3UnderAlarm) & SAX_Ch3UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch3OverAlarm                        ((bool)(knx.paramByte(SAX_Ch3OverAlarm) & SAX_Ch3OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch3OverOff                          ((bool)(knx.paramByte(SAX_Ch3OverOff) & SAX_Ch3OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch3HoursLimit                       (knx.paramWord(SAX_Ch3HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch3CyclesLimit                      (knx.paramInt(SAX_Ch3CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch3LoadThreshold                    (knx.paramByte(SAX_Ch3LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch3UnderThreshold                   (knx.paramWord(SAX_Ch3UnderThreshold))
// Überstrom über
#define ParamSAX_Ch3OverThreshold                    (knx.paramWord(SAX_Ch3OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch3AlarmDelay                       (knx.paramByte(SAX_Ch3AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch3AutoOn                           ((bool)(knx.paramByte(SAX_Ch3AutoOn) & SAX_Ch3AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch3RestartKo                        ((bool)(knx.paramByte(SAX_Ch3RestartKo) & SAX_Ch3RestartKoMask))
// Auszeit
#define ParamSAX_Ch3RestartTime                      (knx.paramWord(SAX_Ch3RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch3MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch3MeasureOnly) & SAX_Ch3MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch3WinOn                            ((bool)(knx.paramByte(SAX_Ch3WinOn) & SAX_Ch3WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch3WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch3WinTiltOn) & SAX_Ch3WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch3WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch3WinOpenInvert) & SAX_Ch3WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch3WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch3WinTiltInvert) & SAX_Ch3WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch3WinOpenPosCtl                    ((knx.paramByte(SAX_Ch3WinOpenPosCtl) & SAX_Ch3WinOpenPosCtlMask) >> SAX_Ch3WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch3WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch3WinOpenSlatCtl) & SAX_Ch3WinOpenSlatCtlMask) >> SAX_Ch3WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch3WinTiltPosCtl                    ((knx.paramByte(SAX_Ch3WinTiltPosCtl) & SAX_Ch3WinTiltPosCtlMask) >> SAX_Ch3WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch3WinTiltSlatCtl                   (knx.paramByte(SAX_Ch3WinTiltSlatCtl) & SAX_Ch3WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch3WinOpenPos                       (knx.paramByte(SAX_Ch3WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch3WinOpenSlat                      (knx.paramByte(SAX_Ch3WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch3WinTiltPos                       (knx.paramByte(SAX_Ch3WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch3WinTiltSlat                      (knx.paramByte(SAX_Ch3WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch3WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch3WinLockOutOn) & SAX_Ch3WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch3WinLockOut                       (knx.paramByte(SAX_Ch3WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch3WinWait                          (knx.paramByte(SAX_Ch3WinWait))
// Nach dem Schließen
#define ParamSAX_Ch3WinAfter                         ((knx.paramByte(SAX_Ch3WinAfter) & SAX_Ch3WinAfterMask) >> SAX_Ch3WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch3DsSend                           ((bool)(knx.paramByte(SAX_Ch3DsSend) & SAX_Ch3DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch3DsChangePct                      (knx.paramByte(SAX_Ch3DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch3DsCyclic                         (knx.paramWord(SAX_Ch3DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch3TWinOn                           ((bool)(knx.paramByte(SAX_Ch3TWinOn) & SAX_Ch3TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch3TWinInvert                       ((bool)(knx.paramByte(SAX_Ch3TWinInvert) & SAX_Ch3TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch3TWinAction                       ((knx.paramByte(SAX_Ch3TWinAction) & SAX_Ch3TWinActionMask) >> SAX_Ch3TWinActionShift)
// Verzögerung
#define ParamSAX_Ch3TWinDelay                        (knx.paramByte(SAX_Ch3TWinDelay))
// Funktion
#define ParamSAX_Ch4FunctionSel                      ((knx.paramByte(SAX_Ch4FunctionSel) & SAX_Ch4FunctionSelMask) >> SAX_Ch4FunctionSelShift)
// Phase
#define ParamSAX_Ch4Phase                            (knx.paramByte(SAX_Ch4Phase) & SAX_Ch4PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch4Function                         ((knx.paramByte(SAX_Ch4Function) & SAX_Ch4FunctionMask) >> SAX_Ch4FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch4PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch4PhaseMonitor) & SAX_Ch4PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch4RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch4RuntimeMode) & SAX_Ch4RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch4AlarmWind                        ((bool)(knx.paramByte(SAX_Ch4AlarmWind) & SAX_Ch4AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch4AlarmRain                        ((bool)(knx.paramByte(SAX_Ch4AlarmRain) & SAX_Ch4AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch4AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch4AlarmFrost) & SAX_Ch4AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch4AlarmAction                      ((knx.paramByte(SAX_Ch4AlarmAction) & SAX_Ch4AlarmActionMask) >> SAX_Ch4AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch4LockAction                       (knx.paramByte(SAX_Ch4LockAction) & SAX_Ch4LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch4BusReturnAction                  ((knx.paramByte(SAX_Ch4BusReturnAction) & SAX_Ch4BusReturnActionMask) >> SAX_Ch4BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch4TimeUp                           (knx.paramFloat(SAX_Ch4TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch4TimeDown                         (knx.paramFloat(SAX_Ch4TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch4SlatTime                         (knx.paramFloat(SAX_Ch4SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch4SlatStep                         (knx.paramByte(SAX_Ch4SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch4PauseReverse                     (knx.paramByte(SAX_Ch4PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch4EndExtra                         (knx.paramByte(SAX_Ch4EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch4CurrentThreshold                 (knx.paramByte(SAX_Ch4CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch4TMode                            ((bool)(knx.paramByte(SAX_Ch4TMode) & SAX_Ch4TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch4TModeByKo                        ((bool)(knx.paramByte(SAX_Ch4TModeByKo) & SAX_Ch4TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch4TEmergency                       ((knx.paramByte(SAX_Ch4TEmergency) & SAX_Ch4TEmergencyMask) >> SAX_Ch4TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch4TContact                         ((bool)(knx.paramByte(SAX_Ch4TContact) & SAX_Ch4TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch4TSetpoint                        (knx.paramFloat(SAX_Ch4TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch4THysteresis                      (knx.paramFloat(SAX_Ch4THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch4TMonitor                         (knx.paramByte(SAX_Ch4TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch4TEmergencyPwm                    (knx.paramByte(SAX_Ch4TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch4TPwmCycle                        (knx.paramByte(SAX_Ch4TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch4TFrost                           (knx.paramByte(SAX_Ch4TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch4ForceEnd                         ((knx.paramByte(SAX_Ch4ForceEnd) & SAX_Ch4ForceEndMask) >> SAX_Ch4ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch4LinkMode                         ((knx.paramByte(SAX_Ch4LinkMode) & SAX_Ch4LinkModeMask) >> SAX_Ch4LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch4LinkInit                         ((bool)(knx.paramByte(SAX_Ch4LinkInit) & SAX_Ch4LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch4CountersOn                       ((bool)(knx.paramByte(SAX_Ch4CountersOn) & SAX_Ch4CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch4LoadOn                           ((bool)(knx.paramByte(SAX_Ch4LoadOn) & SAX_Ch4LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch4ForceActive                      ((bool)(knx.paramByte(SAX_Ch4ForceActive) & SAX_Ch4ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch4UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch4UnderAlarm) & SAX_Ch4UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch4OverAlarm                        ((bool)(knx.paramByte(SAX_Ch4OverAlarm) & SAX_Ch4OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch4OverOff                          ((bool)(knx.paramByte(SAX_Ch4OverOff) & SAX_Ch4OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch4HoursLimit                       (knx.paramWord(SAX_Ch4HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch4CyclesLimit                      (knx.paramInt(SAX_Ch4CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch4LoadThreshold                    (knx.paramByte(SAX_Ch4LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch4UnderThreshold                   (knx.paramWord(SAX_Ch4UnderThreshold))
// Überstrom über
#define ParamSAX_Ch4OverThreshold                    (knx.paramWord(SAX_Ch4OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch4AlarmDelay                       (knx.paramByte(SAX_Ch4AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch4AutoOn                           ((bool)(knx.paramByte(SAX_Ch4AutoOn) & SAX_Ch4AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch4RestartKo                        ((bool)(knx.paramByte(SAX_Ch4RestartKo) & SAX_Ch4RestartKoMask))
// Auszeit
#define ParamSAX_Ch4RestartTime                      (knx.paramWord(SAX_Ch4RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch4MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch4MeasureOnly) & SAX_Ch4MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch4WinOn                            ((bool)(knx.paramByte(SAX_Ch4WinOn) & SAX_Ch4WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch4WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch4WinTiltOn) & SAX_Ch4WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch4WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch4WinOpenInvert) & SAX_Ch4WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch4WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch4WinTiltInvert) & SAX_Ch4WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch4WinOpenPosCtl                    ((knx.paramByte(SAX_Ch4WinOpenPosCtl) & SAX_Ch4WinOpenPosCtlMask) >> SAX_Ch4WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch4WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch4WinOpenSlatCtl) & SAX_Ch4WinOpenSlatCtlMask) >> SAX_Ch4WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch4WinTiltPosCtl                    ((knx.paramByte(SAX_Ch4WinTiltPosCtl) & SAX_Ch4WinTiltPosCtlMask) >> SAX_Ch4WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch4WinTiltSlatCtl                   (knx.paramByte(SAX_Ch4WinTiltSlatCtl) & SAX_Ch4WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch4WinOpenPos                       (knx.paramByte(SAX_Ch4WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch4WinOpenSlat                      (knx.paramByte(SAX_Ch4WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch4WinTiltPos                       (knx.paramByte(SAX_Ch4WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch4WinTiltSlat                      (knx.paramByte(SAX_Ch4WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch4WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch4WinLockOutOn) & SAX_Ch4WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch4WinLockOut                       (knx.paramByte(SAX_Ch4WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch4WinWait                          (knx.paramByte(SAX_Ch4WinWait))
// Nach dem Schließen
#define ParamSAX_Ch4WinAfter                         ((knx.paramByte(SAX_Ch4WinAfter) & SAX_Ch4WinAfterMask) >> SAX_Ch4WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch4DsSend                           ((bool)(knx.paramByte(SAX_Ch4DsSend) & SAX_Ch4DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch4DsChangePct                      (knx.paramByte(SAX_Ch4DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch4DsCyclic                         (knx.paramWord(SAX_Ch4DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch4TWinOn                           ((bool)(knx.paramByte(SAX_Ch4TWinOn) & SAX_Ch4TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch4TWinInvert                       ((bool)(knx.paramByte(SAX_Ch4TWinInvert) & SAX_Ch4TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch4TWinAction                       ((knx.paramByte(SAX_Ch4TWinAction) & SAX_Ch4TWinActionMask) >> SAX_Ch4TWinActionShift)
// Verzögerung
#define ParamSAX_Ch4TWinDelay                        (knx.paramByte(SAX_Ch4TWinDelay))
// Funktion
#define ParamSAX_Ch5FunctionSel                      ((knx.paramByte(SAX_Ch5FunctionSel) & SAX_Ch5FunctionSelMask) >> SAX_Ch5FunctionSelShift)
// Phase
#define ParamSAX_Ch5Phase                            (knx.paramByte(SAX_Ch5Phase) & SAX_Ch5PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch5Function                         ((knx.paramByte(SAX_Ch5Function) & SAX_Ch5FunctionMask) >> SAX_Ch5FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch5PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch5PhaseMonitor) & SAX_Ch5PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch5RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch5RuntimeMode) & SAX_Ch5RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch5AlarmWind                        ((bool)(knx.paramByte(SAX_Ch5AlarmWind) & SAX_Ch5AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch5AlarmRain                        ((bool)(knx.paramByte(SAX_Ch5AlarmRain) & SAX_Ch5AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch5AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch5AlarmFrost) & SAX_Ch5AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch5AlarmAction                      ((knx.paramByte(SAX_Ch5AlarmAction) & SAX_Ch5AlarmActionMask) >> SAX_Ch5AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch5LockAction                       (knx.paramByte(SAX_Ch5LockAction) & SAX_Ch5LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch5BusReturnAction                  ((knx.paramByte(SAX_Ch5BusReturnAction) & SAX_Ch5BusReturnActionMask) >> SAX_Ch5BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch5TimeUp                           (knx.paramFloat(SAX_Ch5TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch5TimeDown                         (knx.paramFloat(SAX_Ch5TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch5SlatTime                         (knx.paramFloat(SAX_Ch5SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch5SlatStep                         (knx.paramByte(SAX_Ch5SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch5PauseReverse                     (knx.paramByte(SAX_Ch5PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch5EndExtra                         (knx.paramByte(SAX_Ch5EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch5CurrentThreshold                 (knx.paramByte(SAX_Ch5CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch5TMode                            ((bool)(knx.paramByte(SAX_Ch5TMode) & SAX_Ch5TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch5TModeByKo                        ((bool)(knx.paramByte(SAX_Ch5TModeByKo) & SAX_Ch5TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch5TEmergency                       ((knx.paramByte(SAX_Ch5TEmergency) & SAX_Ch5TEmergencyMask) >> SAX_Ch5TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch5TContact                         ((bool)(knx.paramByte(SAX_Ch5TContact) & SAX_Ch5TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch5TSetpoint                        (knx.paramFloat(SAX_Ch5TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch5THysteresis                      (knx.paramFloat(SAX_Ch5THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch5TMonitor                         (knx.paramByte(SAX_Ch5TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch5TEmergencyPwm                    (knx.paramByte(SAX_Ch5TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch5TPwmCycle                        (knx.paramByte(SAX_Ch5TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch5TFrost                           (knx.paramByte(SAX_Ch5TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch5ForceEnd                         ((knx.paramByte(SAX_Ch5ForceEnd) & SAX_Ch5ForceEndMask) >> SAX_Ch5ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch5LinkMode                         ((knx.paramByte(SAX_Ch5LinkMode) & SAX_Ch5LinkModeMask) >> SAX_Ch5LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch5LinkInit                         ((bool)(knx.paramByte(SAX_Ch5LinkInit) & SAX_Ch5LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch5CountersOn                       ((bool)(knx.paramByte(SAX_Ch5CountersOn) & SAX_Ch5CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch5LoadOn                           ((bool)(knx.paramByte(SAX_Ch5LoadOn) & SAX_Ch5LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch5ForceActive                      ((bool)(knx.paramByte(SAX_Ch5ForceActive) & SAX_Ch5ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch5UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch5UnderAlarm) & SAX_Ch5UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch5OverAlarm                        ((bool)(knx.paramByte(SAX_Ch5OverAlarm) & SAX_Ch5OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch5OverOff                          ((bool)(knx.paramByte(SAX_Ch5OverOff) & SAX_Ch5OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch5HoursLimit                       (knx.paramWord(SAX_Ch5HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch5CyclesLimit                      (knx.paramInt(SAX_Ch5CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch5LoadThreshold                    (knx.paramByte(SAX_Ch5LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch5UnderThreshold                   (knx.paramWord(SAX_Ch5UnderThreshold))
// Überstrom über
#define ParamSAX_Ch5OverThreshold                    (knx.paramWord(SAX_Ch5OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch5AlarmDelay                       (knx.paramByte(SAX_Ch5AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch5AutoOn                           ((bool)(knx.paramByte(SAX_Ch5AutoOn) & SAX_Ch5AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch5RestartKo                        ((bool)(knx.paramByte(SAX_Ch5RestartKo) & SAX_Ch5RestartKoMask))
// Auszeit
#define ParamSAX_Ch5RestartTime                      (knx.paramWord(SAX_Ch5RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch5MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch5MeasureOnly) & SAX_Ch5MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch5WinOn                            ((bool)(knx.paramByte(SAX_Ch5WinOn) & SAX_Ch5WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch5WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch5WinTiltOn) & SAX_Ch5WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch5WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch5WinOpenInvert) & SAX_Ch5WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch5WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch5WinTiltInvert) & SAX_Ch5WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch5WinOpenPosCtl                    ((knx.paramByte(SAX_Ch5WinOpenPosCtl) & SAX_Ch5WinOpenPosCtlMask) >> SAX_Ch5WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch5WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch5WinOpenSlatCtl) & SAX_Ch5WinOpenSlatCtlMask) >> SAX_Ch5WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch5WinTiltPosCtl                    ((knx.paramByte(SAX_Ch5WinTiltPosCtl) & SAX_Ch5WinTiltPosCtlMask) >> SAX_Ch5WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch5WinTiltSlatCtl                   (knx.paramByte(SAX_Ch5WinTiltSlatCtl) & SAX_Ch5WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch5WinOpenPos                       (knx.paramByte(SAX_Ch5WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch5WinOpenSlat                      (knx.paramByte(SAX_Ch5WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch5WinTiltPos                       (knx.paramByte(SAX_Ch5WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch5WinTiltSlat                      (knx.paramByte(SAX_Ch5WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch5WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch5WinLockOutOn) & SAX_Ch5WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch5WinLockOut                       (knx.paramByte(SAX_Ch5WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch5WinWait                          (knx.paramByte(SAX_Ch5WinWait))
// Nach dem Schließen
#define ParamSAX_Ch5WinAfter                         ((knx.paramByte(SAX_Ch5WinAfter) & SAX_Ch5WinAfterMask) >> SAX_Ch5WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch5DsSend                           ((bool)(knx.paramByte(SAX_Ch5DsSend) & SAX_Ch5DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch5DsChangePct                      (knx.paramByte(SAX_Ch5DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch5DsCyclic                         (knx.paramWord(SAX_Ch5DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch5TWinOn                           ((bool)(knx.paramByte(SAX_Ch5TWinOn) & SAX_Ch5TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch5TWinInvert                       ((bool)(knx.paramByte(SAX_Ch5TWinInvert) & SAX_Ch5TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch5TWinAction                       ((knx.paramByte(SAX_Ch5TWinAction) & SAX_Ch5TWinActionMask) >> SAX_Ch5TWinActionShift)
// Verzögerung
#define ParamSAX_Ch5TWinDelay                        (knx.paramByte(SAX_Ch5TWinDelay))
// Funktion
#define ParamSAX_Ch6FunctionSel                      ((knx.paramByte(SAX_Ch6FunctionSel) & SAX_Ch6FunctionSelMask) >> SAX_Ch6FunctionSelShift)
// Phase
#define ParamSAX_Ch6Phase                            (knx.paramByte(SAX_Ch6Phase) & SAX_Ch6PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch6Function                         ((knx.paramByte(SAX_Ch6Function) & SAX_Ch6FunctionMask) >> SAX_Ch6FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch6PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch6PhaseMonitor) & SAX_Ch6PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch6RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch6RuntimeMode) & SAX_Ch6RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch6AlarmWind                        ((bool)(knx.paramByte(SAX_Ch6AlarmWind) & SAX_Ch6AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch6AlarmRain                        ((bool)(knx.paramByte(SAX_Ch6AlarmRain) & SAX_Ch6AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch6AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch6AlarmFrost) & SAX_Ch6AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch6AlarmAction                      ((knx.paramByte(SAX_Ch6AlarmAction) & SAX_Ch6AlarmActionMask) >> SAX_Ch6AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch6LockAction                       (knx.paramByte(SAX_Ch6LockAction) & SAX_Ch6LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch6BusReturnAction                  ((knx.paramByte(SAX_Ch6BusReturnAction) & SAX_Ch6BusReturnActionMask) >> SAX_Ch6BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch6TimeUp                           (knx.paramFloat(SAX_Ch6TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch6TimeDown                         (knx.paramFloat(SAX_Ch6TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch6SlatTime                         (knx.paramFloat(SAX_Ch6SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch6SlatStep                         (knx.paramByte(SAX_Ch6SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch6PauseReverse                     (knx.paramByte(SAX_Ch6PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch6EndExtra                         (knx.paramByte(SAX_Ch6EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch6CurrentThreshold                 (knx.paramByte(SAX_Ch6CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch6TMode                            ((bool)(knx.paramByte(SAX_Ch6TMode) & SAX_Ch6TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch6TModeByKo                        ((bool)(knx.paramByte(SAX_Ch6TModeByKo) & SAX_Ch6TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch6TEmergency                       ((knx.paramByte(SAX_Ch6TEmergency) & SAX_Ch6TEmergencyMask) >> SAX_Ch6TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch6TContact                         ((bool)(knx.paramByte(SAX_Ch6TContact) & SAX_Ch6TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch6TSetpoint                        (knx.paramFloat(SAX_Ch6TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch6THysteresis                      (knx.paramFloat(SAX_Ch6THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch6TMonitor                         (knx.paramByte(SAX_Ch6TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch6TEmergencyPwm                    (knx.paramByte(SAX_Ch6TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch6TPwmCycle                        (knx.paramByte(SAX_Ch6TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch6TFrost                           (knx.paramByte(SAX_Ch6TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch6ForceEnd                         ((knx.paramByte(SAX_Ch6ForceEnd) & SAX_Ch6ForceEndMask) >> SAX_Ch6ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch6LinkMode                         ((knx.paramByte(SAX_Ch6LinkMode) & SAX_Ch6LinkModeMask) >> SAX_Ch6LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch6LinkInit                         ((bool)(knx.paramByte(SAX_Ch6LinkInit) & SAX_Ch6LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch6CountersOn                       ((bool)(knx.paramByte(SAX_Ch6CountersOn) & SAX_Ch6CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch6LoadOn                           ((bool)(knx.paramByte(SAX_Ch6LoadOn) & SAX_Ch6LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch6ForceActive                      ((bool)(knx.paramByte(SAX_Ch6ForceActive) & SAX_Ch6ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch6UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch6UnderAlarm) & SAX_Ch6UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch6OverAlarm                        ((bool)(knx.paramByte(SAX_Ch6OverAlarm) & SAX_Ch6OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch6OverOff                          ((bool)(knx.paramByte(SAX_Ch6OverOff) & SAX_Ch6OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch6HoursLimit                       (knx.paramWord(SAX_Ch6HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch6CyclesLimit                      (knx.paramInt(SAX_Ch6CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch6LoadThreshold                    (knx.paramByte(SAX_Ch6LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch6UnderThreshold                   (knx.paramWord(SAX_Ch6UnderThreshold))
// Überstrom über
#define ParamSAX_Ch6OverThreshold                    (knx.paramWord(SAX_Ch6OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch6AlarmDelay                       (knx.paramByte(SAX_Ch6AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch6AutoOn                           ((bool)(knx.paramByte(SAX_Ch6AutoOn) & SAX_Ch6AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch6RestartKo                        ((bool)(knx.paramByte(SAX_Ch6RestartKo) & SAX_Ch6RestartKoMask))
// Auszeit
#define ParamSAX_Ch6RestartTime                      (knx.paramWord(SAX_Ch6RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch6MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch6MeasureOnly) & SAX_Ch6MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch6WinOn                            ((bool)(knx.paramByte(SAX_Ch6WinOn) & SAX_Ch6WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch6WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch6WinTiltOn) & SAX_Ch6WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch6WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch6WinOpenInvert) & SAX_Ch6WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch6WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch6WinTiltInvert) & SAX_Ch6WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch6WinOpenPosCtl                    ((knx.paramByte(SAX_Ch6WinOpenPosCtl) & SAX_Ch6WinOpenPosCtlMask) >> SAX_Ch6WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch6WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch6WinOpenSlatCtl) & SAX_Ch6WinOpenSlatCtlMask) >> SAX_Ch6WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch6WinTiltPosCtl                    ((knx.paramByte(SAX_Ch6WinTiltPosCtl) & SAX_Ch6WinTiltPosCtlMask) >> SAX_Ch6WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch6WinTiltSlatCtl                   (knx.paramByte(SAX_Ch6WinTiltSlatCtl) & SAX_Ch6WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch6WinOpenPos                       (knx.paramByte(SAX_Ch6WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch6WinOpenSlat                      (knx.paramByte(SAX_Ch6WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch6WinTiltPos                       (knx.paramByte(SAX_Ch6WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch6WinTiltSlat                      (knx.paramByte(SAX_Ch6WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch6WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch6WinLockOutOn) & SAX_Ch6WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch6WinLockOut                       (knx.paramByte(SAX_Ch6WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch6WinWait                          (knx.paramByte(SAX_Ch6WinWait))
// Nach dem Schließen
#define ParamSAX_Ch6WinAfter                         ((knx.paramByte(SAX_Ch6WinAfter) & SAX_Ch6WinAfterMask) >> SAX_Ch6WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch6DsSend                           ((bool)(knx.paramByte(SAX_Ch6DsSend) & SAX_Ch6DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch6DsChangePct                      (knx.paramByte(SAX_Ch6DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch6DsCyclic                         (knx.paramWord(SAX_Ch6DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch6TWinOn                           ((bool)(knx.paramByte(SAX_Ch6TWinOn) & SAX_Ch6TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch6TWinInvert                       ((bool)(knx.paramByte(SAX_Ch6TWinInvert) & SAX_Ch6TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch6TWinAction                       ((knx.paramByte(SAX_Ch6TWinAction) & SAX_Ch6TWinActionMask) >> SAX_Ch6TWinActionShift)
// Verzögerung
#define ParamSAX_Ch6TWinDelay                        (knx.paramByte(SAX_Ch6TWinDelay))
// Funktion
#define ParamSAX_Ch7FunctionSel                      ((knx.paramByte(SAX_Ch7FunctionSel) & SAX_Ch7FunctionSelMask) >> SAX_Ch7FunctionSelShift)
// Phase
#define ParamSAX_Ch7Phase                            (knx.paramByte(SAX_Ch7Phase) & SAX_Ch7PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch7Function                         ((knx.paramByte(SAX_Ch7Function) & SAX_Ch7FunctionMask) >> SAX_Ch7FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch7PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch7PhaseMonitor) & SAX_Ch7PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch7RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch7RuntimeMode) & SAX_Ch7RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch7AlarmWind                        ((bool)(knx.paramByte(SAX_Ch7AlarmWind) & SAX_Ch7AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch7AlarmRain                        ((bool)(knx.paramByte(SAX_Ch7AlarmRain) & SAX_Ch7AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch7AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch7AlarmFrost) & SAX_Ch7AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch7AlarmAction                      ((knx.paramByte(SAX_Ch7AlarmAction) & SAX_Ch7AlarmActionMask) >> SAX_Ch7AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch7LockAction                       (knx.paramByte(SAX_Ch7LockAction) & SAX_Ch7LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch7BusReturnAction                  ((knx.paramByte(SAX_Ch7BusReturnAction) & SAX_Ch7BusReturnActionMask) >> SAX_Ch7BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch7TimeUp                           (knx.paramFloat(SAX_Ch7TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch7TimeDown                         (knx.paramFloat(SAX_Ch7TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch7SlatTime                         (knx.paramFloat(SAX_Ch7SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch7SlatStep                         (knx.paramByte(SAX_Ch7SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch7PauseReverse                     (knx.paramByte(SAX_Ch7PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch7EndExtra                         (knx.paramByte(SAX_Ch7EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch7CurrentThreshold                 (knx.paramByte(SAX_Ch7CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch7TMode                            ((bool)(knx.paramByte(SAX_Ch7TMode) & SAX_Ch7TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch7TModeByKo                        ((bool)(knx.paramByte(SAX_Ch7TModeByKo) & SAX_Ch7TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch7TEmergency                       ((knx.paramByte(SAX_Ch7TEmergency) & SAX_Ch7TEmergencyMask) >> SAX_Ch7TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch7TContact                         ((bool)(knx.paramByte(SAX_Ch7TContact) & SAX_Ch7TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch7TSetpoint                        (knx.paramFloat(SAX_Ch7TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch7THysteresis                      (knx.paramFloat(SAX_Ch7THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch7TMonitor                         (knx.paramByte(SAX_Ch7TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch7TEmergencyPwm                    (knx.paramByte(SAX_Ch7TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch7TPwmCycle                        (knx.paramByte(SAX_Ch7TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch7TFrost                           (knx.paramByte(SAX_Ch7TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch7ForceEnd                         ((knx.paramByte(SAX_Ch7ForceEnd) & SAX_Ch7ForceEndMask) >> SAX_Ch7ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch7LinkMode                         ((knx.paramByte(SAX_Ch7LinkMode) & SAX_Ch7LinkModeMask) >> SAX_Ch7LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch7LinkInit                         ((bool)(knx.paramByte(SAX_Ch7LinkInit) & SAX_Ch7LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch7CountersOn                       ((bool)(knx.paramByte(SAX_Ch7CountersOn) & SAX_Ch7CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch7LoadOn                           ((bool)(knx.paramByte(SAX_Ch7LoadOn) & SAX_Ch7LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch7ForceActive                      ((bool)(knx.paramByte(SAX_Ch7ForceActive) & SAX_Ch7ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch7UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch7UnderAlarm) & SAX_Ch7UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch7OverAlarm                        ((bool)(knx.paramByte(SAX_Ch7OverAlarm) & SAX_Ch7OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch7OverOff                          ((bool)(knx.paramByte(SAX_Ch7OverOff) & SAX_Ch7OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch7HoursLimit                       (knx.paramWord(SAX_Ch7HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch7CyclesLimit                      (knx.paramInt(SAX_Ch7CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch7LoadThreshold                    (knx.paramByte(SAX_Ch7LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch7UnderThreshold                   (knx.paramWord(SAX_Ch7UnderThreshold))
// Überstrom über
#define ParamSAX_Ch7OverThreshold                    (knx.paramWord(SAX_Ch7OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch7AlarmDelay                       (knx.paramByte(SAX_Ch7AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch7AutoOn                           ((bool)(knx.paramByte(SAX_Ch7AutoOn) & SAX_Ch7AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch7RestartKo                        ((bool)(knx.paramByte(SAX_Ch7RestartKo) & SAX_Ch7RestartKoMask))
// Auszeit
#define ParamSAX_Ch7RestartTime                      (knx.paramWord(SAX_Ch7RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch7MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch7MeasureOnly) & SAX_Ch7MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch7WinOn                            ((bool)(knx.paramByte(SAX_Ch7WinOn) & SAX_Ch7WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch7WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch7WinTiltOn) & SAX_Ch7WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch7WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch7WinOpenInvert) & SAX_Ch7WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch7WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch7WinTiltInvert) & SAX_Ch7WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch7WinOpenPosCtl                    ((knx.paramByte(SAX_Ch7WinOpenPosCtl) & SAX_Ch7WinOpenPosCtlMask) >> SAX_Ch7WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch7WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch7WinOpenSlatCtl) & SAX_Ch7WinOpenSlatCtlMask) >> SAX_Ch7WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch7WinTiltPosCtl                    ((knx.paramByte(SAX_Ch7WinTiltPosCtl) & SAX_Ch7WinTiltPosCtlMask) >> SAX_Ch7WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch7WinTiltSlatCtl                   (knx.paramByte(SAX_Ch7WinTiltSlatCtl) & SAX_Ch7WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch7WinOpenPos                       (knx.paramByte(SAX_Ch7WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch7WinOpenSlat                      (knx.paramByte(SAX_Ch7WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch7WinTiltPos                       (knx.paramByte(SAX_Ch7WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch7WinTiltSlat                      (knx.paramByte(SAX_Ch7WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch7WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch7WinLockOutOn) & SAX_Ch7WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch7WinLockOut                       (knx.paramByte(SAX_Ch7WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch7WinWait                          (knx.paramByte(SAX_Ch7WinWait))
// Nach dem Schließen
#define ParamSAX_Ch7WinAfter                         ((knx.paramByte(SAX_Ch7WinAfter) & SAX_Ch7WinAfterMask) >> SAX_Ch7WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch7DsSend                           ((bool)(knx.paramByte(SAX_Ch7DsSend) & SAX_Ch7DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch7DsChangePct                      (knx.paramByte(SAX_Ch7DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch7DsCyclic                         (knx.paramWord(SAX_Ch7DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch7TWinOn                           ((bool)(knx.paramByte(SAX_Ch7TWinOn) & SAX_Ch7TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch7TWinInvert                       ((bool)(knx.paramByte(SAX_Ch7TWinInvert) & SAX_Ch7TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch7TWinAction                       ((knx.paramByte(SAX_Ch7TWinAction) & SAX_Ch7TWinActionMask) >> SAX_Ch7TWinActionShift)
// Verzögerung
#define ParamSAX_Ch7TWinDelay                        (knx.paramByte(SAX_Ch7TWinDelay))
// Funktion
#define ParamSAX_Ch8FunctionSel                      ((knx.paramByte(SAX_Ch8FunctionSel) & SAX_Ch8FunctionSelMask) >> SAX_Ch8FunctionSelShift)
// Phase
#define ParamSAX_Ch8Phase                            (knx.paramByte(SAX_Ch8Phase) & SAX_Ch8PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch8Function                         ((knx.paramByte(SAX_Ch8Function) & SAX_Ch8FunctionMask) >> SAX_Ch8FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch8PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch8PhaseMonitor) & SAX_Ch8PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch8RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch8RuntimeMode) & SAX_Ch8RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch8AlarmWind                        ((bool)(knx.paramByte(SAX_Ch8AlarmWind) & SAX_Ch8AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch8AlarmRain                        ((bool)(knx.paramByte(SAX_Ch8AlarmRain) & SAX_Ch8AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch8AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch8AlarmFrost) & SAX_Ch8AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch8AlarmAction                      ((knx.paramByte(SAX_Ch8AlarmAction) & SAX_Ch8AlarmActionMask) >> SAX_Ch8AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch8LockAction                       (knx.paramByte(SAX_Ch8LockAction) & SAX_Ch8LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch8BusReturnAction                  ((knx.paramByte(SAX_Ch8BusReturnAction) & SAX_Ch8BusReturnActionMask) >> SAX_Ch8BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch8TimeUp                           (knx.paramFloat(SAX_Ch8TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch8TimeDown                         (knx.paramFloat(SAX_Ch8TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch8SlatTime                         (knx.paramFloat(SAX_Ch8SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch8SlatStep                         (knx.paramByte(SAX_Ch8SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch8PauseReverse                     (knx.paramByte(SAX_Ch8PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch8EndExtra                         (knx.paramByte(SAX_Ch8EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch8CurrentThreshold                 (knx.paramByte(SAX_Ch8CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch8TMode                            ((bool)(knx.paramByte(SAX_Ch8TMode) & SAX_Ch8TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch8TModeByKo                        ((bool)(knx.paramByte(SAX_Ch8TModeByKo) & SAX_Ch8TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch8TEmergency                       ((knx.paramByte(SAX_Ch8TEmergency) & SAX_Ch8TEmergencyMask) >> SAX_Ch8TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch8TContact                         ((bool)(knx.paramByte(SAX_Ch8TContact) & SAX_Ch8TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch8TSetpoint                        (knx.paramFloat(SAX_Ch8TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch8THysteresis                      (knx.paramFloat(SAX_Ch8THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch8TMonitor                         (knx.paramByte(SAX_Ch8TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch8TEmergencyPwm                    (knx.paramByte(SAX_Ch8TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch8TPwmCycle                        (knx.paramByte(SAX_Ch8TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch8TFrost                           (knx.paramByte(SAX_Ch8TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch8ForceEnd                         ((knx.paramByte(SAX_Ch8ForceEnd) & SAX_Ch8ForceEndMask) >> SAX_Ch8ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch8LinkMode                         ((knx.paramByte(SAX_Ch8LinkMode) & SAX_Ch8LinkModeMask) >> SAX_Ch8LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch8LinkInit                         ((bool)(knx.paramByte(SAX_Ch8LinkInit) & SAX_Ch8LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch8CountersOn                       ((bool)(knx.paramByte(SAX_Ch8CountersOn) & SAX_Ch8CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch8LoadOn                           ((bool)(knx.paramByte(SAX_Ch8LoadOn) & SAX_Ch8LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch8ForceActive                      ((bool)(knx.paramByte(SAX_Ch8ForceActive) & SAX_Ch8ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch8UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch8UnderAlarm) & SAX_Ch8UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch8OverAlarm                        ((bool)(knx.paramByte(SAX_Ch8OverAlarm) & SAX_Ch8OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch8OverOff                          ((bool)(knx.paramByte(SAX_Ch8OverOff) & SAX_Ch8OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch8HoursLimit                       (knx.paramWord(SAX_Ch8HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch8CyclesLimit                      (knx.paramInt(SAX_Ch8CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch8LoadThreshold                    (knx.paramByte(SAX_Ch8LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch8UnderThreshold                   (knx.paramWord(SAX_Ch8UnderThreshold))
// Überstrom über
#define ParamSAX_Ch8OverThreshold                    (knx.paramWord(SAX_Ch8OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch8AlarmDelay                       (knx.paramByte(SAX_Ch8AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch8AutoOn                           ((bool)(knx.paramByte(SAX_Ch8AutoOn) & SAX_Ch8AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch8RestartKo                        ((bool)(knx.paramByte(SAX_Ch8RestartKo) & SAX_Ch8RestartKoMask))
// Auszeit
#define ParamSAX_Ch8RestartTime                      (knx.paramWord(SAX_Ch8RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch8MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch8MeasureOnly) & SAX_Ch8MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch8WinOn                            ((bool)(knx.paramByte(SAX_Ch8WinOn) & SAX_Ch8WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch8WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch8WinTiltOn) & SAX_Ch8WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch8WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch8WinOpenInvert) & SAX_Ch8WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch8WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch8WinTiltInvert) & SAX_Ch8WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch8WinOpenPosCtl                    ((knx.paramByte(SAX_Ch8WinOpenPosCtl) & SAX_Ch8WinOpenPosCtlMask) >> SAX_Ch8WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch8WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch8WinOpenSlatCtl) & SAX_Ch8WinOpenSlatCtlMask) >> SAX_Ch8WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch8WinTiltPosCtl                    ((knx.paramByte(SAX_Ch8WinTiltPosCtl) & SAX_Ch8WinTiltPosCtlMask) >> SAX_Ch8WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch8WinTiltSlatCtl                   (knx.paramByte(SAX_Ch8WinTiltSlatCtl) & SAX_Ch8WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch8WinOpenPos                       (knx.paramByte(SAX_Ch8WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch8WinOpenSlat                      (knx.paramByte(SAX_Ch8WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch8WinTiltPos                       (knx.paramByte(SAX_Ch8WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch8WinTiltSlat                      (knx.paramByte(SAX_Ch8WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch8WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch8WinLockOutOn) & SAX_Ch8WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch8WinLockOut                       (knx.paramByte(SAX_Ch8WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch8WinWait                          (knx.paramByte(SAX_Ch8WinWait))
// Nach dem Schließen
#define ParamSAX_Ch8WinAfter                         ((knx.paramByte(SAX_Ch8WinAfter) & SAX_Ch8WinAfterMask) >> SAX_Ch8WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch8DsSend                           ((bool)(knx.paramByte(SAX_Ch8DsSend) & SAX_Ch8DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch8DsChangePct                      (knx.paramByte(SAX_Ch8DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch8DsCyclic                         (knx.paramWord(SAX_Ch8DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch8TWinOn                           ((bool)(knx.paramByte(SAX_Ch8TWinOn) & SAX_Ch8TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch8TWinInvert                       ((bool)(knx.paramByte(SAX_Ch8TWinInvert) & SAX_Ch8TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch8TWinAction                       ((knx.paramByte(SAX_Ch8TWinAction) & SAX_Ch8TWinActionMask) >> SAX_Ch8TWinActionShift)
// Verzögerung
#define ParamSAX_Ch8TWinDelay                        (knx.paramByte(SAX_Ch8TWinDelay))
// Funktion
#define ParamSAX_Ch9FunctionSel                      ((knx.paramByte(SAX_Ch9FunctionSel) & SAX_Ch9FunctionSelMask) >> SAX_Ch9FunctionSelShift)
// Phase
#define ParamSAX_Ch9Phase                            (knx.paramByte(SAX_Ch9Phase) & SAX_Ch9PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch9Function                         ((knx.paramByte(SAX_Ch9Function) & SAX_Ch9FunctionMask) >> SAX_Ch9FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch9PhaseMonitor                     ((bool)(knx.paramByte(SAX_Ch9PhaseMonitor) & SAX_Ch9PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch9RuntimeMode                      ((bool)(knx.paramByte(SAX_Ch9RuntimeMode) & SAX_Ch9RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch9AlarmWind                        ((bool)(knx.paramByte(SAX_Ch9AlarmWind) & SAX_Ch9AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch9AlarmRain                        ((bool)(knx.paramByte(SAX_Ch9AlarmRain) & SAX_Ch9AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch9AlarmFrost                       ((bool)(knx.paramByte(SAX_Ch9AlarmFrost) & SAX_Ch9AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch9AlarmAction                      ((knx.paramByte(SAX_Ch9AlarmAction) & SAX_Ch9AlarmActionMask) >> SAX_Ch9AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch9LockAction                       (knx.paramByte(SAX_Ch9LockAction) & SAX_Ch9LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch9BusReturnAction                  ((knx.paramByte(SAX_Ch9BusReturnAction) & SAX_Ch9BusReturnActionMask) >> SAX_Ch9BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch9TimeUp                           (knx.paramFloat(SAX_Ch9TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch9TimeDown                         (knx.paramFloat(SAX_Ch9TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch9SlatTime                         (knx.paramFloat(SAX_Ch9SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch9SlatStep                         (knx.paramByte(SAX_Ch9SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch9PauseReverse                     (knx.paramByte(SAX_Ch9PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch9EndExtra                         (knx.paramByte(SAX_Ch9EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch9CurrentThreshold                 (knx.paramByte(SAX_Ch9CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch9TMode                            ((bool)(knx.paramByte(SAX_Ch9TMode) & SAX_Ch9TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch9TModeByKo                        ((bool)(knx.paramByte(SAX_Ch9TModeByKo) & SAX_Ch9TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch9TEmergency                       ((knx.paramByte(SAX_Ch9TEmergency) & SAX_Ch9TEmergencyMask) >> SAX_Ch9TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch9TContact                         ((bool)(knx.paramByte(SAX_Ch9TContact) & SAX_Ch9TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch9TSetpoint                        (knx.paramFloat(SAX_Ch9TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch9THysteresis                      (knx.paramFloat(SAX_Ch9THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch9TMonitor                         (knx.paramByte(SAX_Ch9TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch9TEmergencyPwm                    (knx.paramByte(SAX_Ch9TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch9TPwmCycle                        (knx.paramByte(SAX_Ch9TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch9TFrost                           (knx.paramByte(SAX_Ch9TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch9ForceEnd                         ((knx.paramByte(SAX_Ch9ForceEnd) & SAX_Ch9ForceEndMask) >> SAX_Ch9ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch9LinkMode                         ((knx.paramByte(SAX_Ch9LinkMode) & SAX_Ch9LinkModeMask) >> SAX_Ch9LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch9LinkInit                         ((bool)(knx.paramByte(SAX_Ch9LinkInit) & SAX_Ch9LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch9CountersOn                       ((bool)(knx.paramByte(SAX_Ch9CountersOn) & SAX_Ch9CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch9LoadOn                           ((bool)(knx.paramByte(SAX_Ch9LoadOn) & SAX_Ch9LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch9ForceActive                      ((bool)(knx.paramByte(SAX_Ch9ForceActive) & SAX_Ch9ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch9UnderAlarm                       ((bool)(knx.paramByte(SAX_Ch9UnderAlarm) & SAX_Ch9UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch9OverAlarm                        ((bool)(knx.paramByte(SAX_Ch9OverAlarm) & SAX_Ch9OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch9OverOff                          ((bool)(knx.paramByte(SAX_Ch9OverOff) & SAX_Ch9OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch9HoursLimit                       (knx.paramWord(SAX_Ch9HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch9CyclesLimit                      (knx.paramInt(SAX_Ch9CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch9LoadThreshold                    (knx.paramByte(SAX_Ch9LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch9UnderThreshold                   (knx.paramWord(SAX_Ch9UnderThreshold))
// Überstrom über
#define ParamSAX_Ch9OverThreshold                    (knx.paramWord(SAX_Ch9OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch9AlarmDelay                       (knx.paramByte(SAX_Ch9AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch9AutoOn                           ((bool)(knx.paramByte(SAX_Ch9AutoOn) & SAX_Ch9AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch9RestartKo                        ((bool)(knx.paramByte(SAX_Ch9RestartKo) & SAX_Ch9RestartKoMask))
// Auszeit
#define ParamSAX_Ch9RestartTime                      (knx.paramWord(SAX_Ch9RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch9MeasureOnly                      ((bool)(knx.paramByte(SAX_Ch9MeasureOnly) & SAX_Ch9MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch9WinOn                            ((bool)(knx.paramByte(SAX_Ch9WinOn) & SAX_Ch9WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch9WinTiltOn                        ((bool)(knx.paramByte(SAX_Ch9WinTiltOn) & SAX_Ch9WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch9WinOpenInvert                    ((bool)(knx.paramByte(SAX_Ch9WinOpenInvert) & SAX_Ch9WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch9WinTiltInvert                    ((bool)(knx.paramByte(SAX_Ch9WinTiltInvert) & SAX_Ch9WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch9WinOpenPosCtl                    ((knx.paramByte(SAX_Ch9WinOpenPosCtl) & SAX_Ch9WinOpenPosCtlMask) >> SAX_Ch9WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch9WinOpenSlatCtl                   ((knx.paramByte(SAX_Ch9WinOpenSlatCtl) & SAX_Ch9WinOpenSlatCtlMask) >> SAX_Ch9WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch9WinTiltPosCtl                    ((knx.paramByte(SAX_Ch9WinTiltPosCtl) & SAX_Ch9WinTiltPosCtlMask) >> SAX_Ch9WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch9WinTiltSlatCtl                   (knx.paramByte(SAX_Ch9WinTiltSlatCtl) & SAX_Ch9WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch9WinOpenPos                       (knx.paramByte(SAX_Ch9WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch9WinOpenSlat                      (knx.paramByte(SAX_Ch9WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch9WinTiltPos                       (knx.paramByte(SAX_Ch9WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch9WinTiltSlat                      (knx.paramByte(SAX_Ch9WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch9WinLockOutOn                     ((bool)(knx.paramByte(SAX_Ch9WinLockOutOn) & SAX_Ch9WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch9WinLockOut                       (knx.paramByte(SAX_Ch9WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch9WinWait                          (knx.paramByte(SAX_Ch9WinWait))
// Nach dem Schließen
#define ParamSAX_Ch9WinAfter                         ((knx.paramByte(SAX_Ch9WinAfter) & SAX_Ch9WinAfterMask) >> SAX_Ch9WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch9DsSend                           ((bool)(knx.paramByte(SAX_Ch9DsSend) & SAX_Ch9DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch9DsChangePct                      (knx.paramByte(SAX_Ch9DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch9DsCyclic                         (knx.paramWord(SAX_Ch9DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch9TWinOn                           ((bool)(knx.paramByte(SAX_Ch9TWinOn) & SAX_Ch9TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch9TWinInvert                       ((bool)(knx.paramByte(SAX_Ch9TWinInvert) & SAX_Ch9TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch9TWinAction                       ((knx.paramByte(SAX_Ch9TWinAction) & SAX_Ch9TWinActionMask) >> SAX_Ch9TWinActionShift)
// Verzögerung
#define ParamSAX_Ch9TWinDelay                        (knx.paramByte(SAX_Ch9TWinDelay))
// Funktion
#define ParamSAX_Ch10FunctionSel                     ((knx.paramByte(SAX_Ch10FunctionSel) & SAX_Ch10FunctionSelMask) >> SAX_Ch10FunctionSelShift)
// Phase
#define ParamSAX_Ch10Phase                           (knx.paramByte(SAX_Ch10Phase) & SAX_Ch10PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch10Function                        ((knx.paramByte(SAX_Ch10Function) & SAX_Ch10FunctionMask) >> SAX_Ch10FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch10PhaseMonitor                    ((bool)(knx.paramByte(SAX_Ch10PhaseMonitor) & SAX_Ch10PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch10RuntimeMode                     ((bool)(knx.paramByte(SAX_Ch10RuntimeMode) & SAX_Ch10RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch10AlarmWind                       ((bool)(knx.paramByte(SAX_Ch10AlarmWind) & SAX_Ch10AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch10AlarmRain                       ((bool)(knx.paramByte(SAX_Ch10AlarmRain) & SAX_Ch10AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch10AlarmFrost                      ((bool)(knx.paramByte(SAX_Ch10AlarmFrost) & SAX_Ch10AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch10AlarmAction                     ((knx.paramByte(SAX_Ch10AlarmAction) & SAX_Ch10AlarmActionMask) >> SAX_Ch10AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch10LockAction                      (knx.paramByte(SAX_Ch10LockAction) & SAX_Ch10LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch10BusReturnAction                 ((knx.paramByte(SAX_Ch10BusReturnAction) & SAX_Ch10BusReturnActionMask) >> SAX_Ch10BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch10TimeUp                          (knx.paramFloat(SAX_Ch10TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch10TimeDown                        (knx.paramFloat(SAX_Ch10TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch10SlatTime                        (knx.paramFloat(SAX_Ch10SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch10SlatStep                        (knx.paramByte(SAX_Ch10SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch10PauseReverse                    (knx.paramByte(SAX_Ch10PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch10EndExtra                        (knx.paramByte(SAX_Ch10EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch10CurrentThreshold                (knx.paramByte(SAX_Ch10CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch10TMode                           ((bool)(knx.paramByte(SAX_Ch10TMode) & SAX_Ch10TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch10TModeByKo                       ((bool)(knx.paramByte(SAX_Ch10TModeByKo) & SAX_Ch10TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch10TEmergency                      ((knx.paramByte(SAX_Ch10TEmergency) & SAX_Ch10TEmergencyMask) >> SAX_Ch10TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch10TContact                        ((bool)(knx.paramByte(SAX_Ch10TContact) & SAX_Ch10TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch10TSetpoint                       (knx.paramFloat(SAX_Ch10TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch10THysteresis                     (knx.paramFloat(SAX_Ch10THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch10TMonitor                        (knx.paramByte(SAX_Ch10TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch10TEmergencyPwm                   (knx.paramByte(SAX_Ch10TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch10TPwmCycle                       (knx.paramByte(SAX_Ch10TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch10TFrost                          (knx.paramByte(SAX_Ch10TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch10ForceEnd                        ((knx.paramByte(SAX_Ch10ForceEnd) & SAX_Ch10ForceEndMask) >> SAX_Ch10ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch10LinkMode                        ((knx.paramByte(SAX_Ch10LinkMode) & SAX_Ch10LinkModeMask) >> SAX_Ch10LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch10LinkInit                        ((bool)(knx.paramByte(SAX_Ch10LinkInit) & SAX_Ch10LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch10CountersOn                      ((bool)(knx.paramByte(SAX_Ch10CountersOn) & SAX_Ch10CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch10LoadOn                          ((bool)(knx.paramByte(SAX_Ch10LoadOn) & SAX_Ch10LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch10ForceActive                     ((bool)(knx.paramByte(SAX_Ch10ForceActive) & SAX_Ch10ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch10UnderAlarm                      ((bool)(knx.paramByte(SAX_Ch10UnderAlarm) & SAX_Ch10UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch10OverAlarm                       ((bool)(knx.paramByte(SAX_Ch10OverAlarm) & SAX_Ch10OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch10OverOff                         ((bool)(knx.paramByte(SAX_Ch10OverOff) & SAX_Ch10OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch10HoursLimit                      (knx.paramWord(SAX_Ch10HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch10CyclesLimit                     (knx.paramInt(SAX_Ch10CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch10LoadThreshold                   (knx.paramByte(SAX_Ch10LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch10UnderThreshold                  (knx.paramWord(SAX_Ch10UnderThreshold))
// Überstrom über
#define ParamSAX_Ch10OverThreshold                   (knx.paramWord(SAX_Ch10OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch10AlarmDelay                      (knx.paramByte(SAX_Ch10AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch10AutoOn                          ((bool)(knx.paramByte(SAX_Ch10AutoOn) & SAX_Ch10AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch10RestartKo                       ((bool)(knx.paramByte(SAX_Ch10RestartKo) & SAX_Ch10RestartKoMask))
// Auszeit
#define ParamSAX_Ch10RestartTime                     (knx.paramWord(SAX_Ch10RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch10MeasureOnly                     ((bool)(knx.paramByte(SAX_Ch10MeasureOnly) & SAX_Ch10MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch10WinOn                           ((bool)(knx.paramByte(SAX_Ch10WinOn) & SAX_Ch10WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch10WinTiltOn                       ((bool)(knx.paramByte(SAX_Ch10WinTiltOn) & SAX_Ch10WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch10WinOpenInvert                   ((bool)(knx.paramByte(SAX_Ch10WinOpenInvert) & SAX_Ch10WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch10WinTiltInvert                   ((bool)(knx.paramByte(SAX_Ch10WinTiltInvert) & SAX_Ch10WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch10WinOpenPosCtl                   ((knx.paramByte(SAX_Ch10WinOpenPosCtl) & SAX_Ch10WinOpenPosCtlMask) >> SAX_Ch10WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch10WinOpenSlatCtl                  ((knx.paramByte(SAX_Ch10WinOpenSlatCtl) & SAX_Ch10WinOpenSlatCtlMask) >> SAX_Ch10WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch10WinTiltPosCtl                   ((knx.paramByte(SAX_Ch10WinTiltPosCtl) & SAX_Ch10WinTiltPosCtlMask) >> SAX_Ch10WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch10WinTiltSlatCtl                  (knx.paramByte(SAX_Ch10WinTiltSlatCtl) & SAX_Ch10WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch10WinOpenPos                      (knx.paramByte(SAX_Ch10WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch10WinOpenSlat                     (knx.paramByte(SAX_Ch10WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch10WinTiltPos                      (knx.paramByte(SAX_Ch10WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch10WinTiltSlat                     (knx.paramByte(SAX_Ch10WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch10WinLockOutOn                    ((bool)(knx.paramByte(SAX_Ch10WinLockOutOn) & SAX_Ch10WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch10WinLockOut                      (knx.paramByte(SAX_Ch10WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch10WinWait                         (knx.paramByte(SAX_Ch10WinWait))
// Nach dem Schließen
#define ParamSAX_Ch10WinAfter                        ((knx.paramByte(SAX_Ch10WinAfter) & SAX_Ch10WinAfterMask) >> SAX_Ch10WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch10DsSend                          ((bool)(knx.paramByte(SAX_Ch10DsSend) & SAX_Ch10DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch10DsChangePct                     (knx.paramByte(SAX_Ch10DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch10DsCyclic                        (knx.paramWord(SAX_Ch10DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch10TWinOn                          ((bool)(knx.paramByte(SAX_Ch10TWinOn) & SAX_Ch10TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch10TWinInvert                      ((bool)(knx.paramByte(SAX_Ch10TWinInvert) & SAX_Ch10TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch10TWinAction                      ((knx.paramByte(SAX_Ch10TWinAction) & SAX_Ch10TWinActionMask) >> SAX_Ch10TWinActionShift)
// Verzögerung
#define ParamSAX_Ch10TWinDelay                       (knx.paramByte(SAX_Ch10TWinDelay))
// Funktion
#define ParamSAX_Ch11FunctionSel                     ((knx.paramByte(SAX_Ch11FunctionSel) & SAX_Ch11FunctionSelMask) >> SAX_Ch11FunctionSelShift)
// Phase
#define ParamSAX_Ch11Phase                           (knx.paramByte(SAX_Ch11Phase) & SAX_Ch11PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch11Function                        ((knx.paramByte(SAX_Ch11Function) & SAX_Ch11FunctionMask) >> SAX_Ch11FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch11PhaseMonitor                    ((bool)(knx.paramByte(SAX_Ch11PhaseMonitor) & SAX_Ch11PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch11RuntimeMode                     ((bool)(knx.paramByte(SAX_Ch11RuntimeMode) & SAX_Ch11RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch11AlarmWind                       ((bool)(knx.paramByte(SAX_Ch11AlarmWind) & SAX_Ch11AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch11AlarmRain                       ((bool)(knx.paramByte(SAX_Ch11AlarmRain) & SAX_Ch11AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch11AlarmFrost                      ((bool)(knx.paramByte(SAX_Ch11AlarmFrost) & SAX_Ch11AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch11AlarmAction                     ((knx.paramByte(SAX_Ch11AlarmAction) & SAX_Ch11AlarmActionMask) >> SAX_Ch11AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch11LockAction                      (knx.paramByte(SAX_Ch11LockAction) & SAX_Ch11LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch11BusReturnAction                 ((knx.paramByte(SAX_Ch11BusReturnAction) & SAX_Ch11BusReturnActionMask) >> SAX_Ch11BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch11TimeUp                          (knx.paramFloat(SAX_Ch11TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch11TimeDown                        (knx.paramFloat(SAX_Ch11TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch11SlatTime                        (knx.paramFloat(SAX_Ch11SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch11SlatStep                        (knx.paramByte(SAX_Ch11SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch11PauseReverse                    (knx.paramByte(SAX_Ch11PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch11EndExtra                        (knx.paramByte(SAX_Ch11EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch11CurrentThreshold                (knx.paramByte(SAX_Ch11CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch11TMode                           ((bool)(knx.paramByte(SAX_Ch11TMode) & SAX_Ch11TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch11TModeByKo                       ((bool)(knx.paramByte(SAX_Ch11TModeByKo) & SAX_Ch11TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch11TEmergency                      ((knx.paramByte(SAX_Ch11TEmergency) & SAX_Ch11TEmergencyMask) >> SAX_Ch11TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch11TContact                        ((bool)(knx.paramByte(SAX_Ch11TContact) & SAX_Ch11TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch11TSetpoint                       (knx.paramFloat(SAX_Ch11TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch11THysteresis                     (knx.paramFloat(SAX_Ch11THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch11TMonitor                        (knx.paramByte(SAX_Ch11TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch11TEmergencyPwm                   (knx.paramByte(SAX_Ch11TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch11TPwmCycle                       (knx.paramByte(SAX_Ch11TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch11TFrost                          (knx.paramByte(SAX_Ch11TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch11ForceEnd                        ((knx.paramByte(SAX_Ch11ForceEnd) & SAX_Ch11ForceEndMask) >> SAX_Ch11ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch11LinkMode                        ((knx.paramByte(SAX_Ch11LinkMode) & SAX_Ch11LinkModeMask) >> SAX_Ch11LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch11LinkInit                        ((bool)(knx.paramByte(SAX_Ch11LinkInit) & SAX_Ch11LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch11CountersOn                      ((bool)(knx.paramByte(SAX_Ch11CountersOn) & SAX_Ch11CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch11LoadOn                          ((bool)(knx.paramByte(SAX_Ch11LoadOn) & SAX_Ch11LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch11ForceActive                     ((bool)(knx.paramByte(SAX_Ch11ForceActive) & SAX_Ch11ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch11UnderAlarm                      ((bool)(knx.paramByte(SAX_Ch11UnderAlarm) & SAX_Ch11UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch11OverAlarm                       ((bool)(knx.paramByte(SAX_Ch11OverAlarm) & SAX_Ch11OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch11OverOff                         ((bool)(knx.paramByte(SAX_Ch11OverOff) & SAX_Ch11OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch11HoursLimit                      (knx.paramWord(SAX_Ch11HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch11CyclesLimit                     (knx.paramInt(SAX_Ch11CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch11LoadThreshold                   (knx.paramByte(SAX_Ch11LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch11UnderThreshold                  (knx.paramWord(SAX_Ch11UnderThreshold))
// Überstrom über
#define ParamSAX_Ch11OverThreshold                   (knx.paramWord(SAX_Ch11OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch11AlarmDelay                      (knx.paramByte(SAX_Ch11AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch11AutoOn                          ((bool)(knx.paramByte(SAX_Ch11AutoOn) & SAX_Ch11AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch11RestartKo                       ((bool)(knx.paramByte(SAX_Ch11RestartKo) & SAX_Ch11RestartKoMask))
// Auszeit
#define ParamSAX_Ch11RestartTime                     (knx.paramWord(SAX_Ch11RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch11MeasureOnly                     ((bool)(knx.paramByte(SAX_Ch11MeasureOnly) & SAX_Ch11MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch11WinOn                           ((bool)(knx.paramByte(SAX_Ch11WinOn) & SAX_Ch11WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch11WinTiltOn                       ((bool)(knx.paramByte(SAX_Ch11WinTiltOn) & SAX_Ch11WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch11WinOpenInvert                   ((bool)(knx.paramByte(SAX_Ch11WinOpenInvert) & SAX_Ch11WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch11WinTiltInvert                   ((bool)(knx.paramByte(SAX_Ch11WinTiltInvert) & SAX_Ch11WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch11WinOpenPosCtl                   ((knx.paramByte(SAX_Ch11WinOpenPosCtl) & SAX_Ch11WinOpenPosCtlMask) >> SAX_Ch11WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch11WinOpenSlatCtl                  ((knx.paramByte(SAX_Ch11WinOpenSlatCtl) & SAX_Ch11WinOpenSlatCtlMask) >> SAX_Ch11WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch11WinTiltPosCtl                   ((knx.paramByte(SAX_Ch11WinTiltPosCtl) & SAX_Ch11WinTiltPosCtlMask) >> SAX_Ch11WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch11WinTiltSlatCtl                  (knx.paramByte(SAX_Ch11WinTiltSlatCtl) & SAX_Ch11WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch11WinOpenPos                      (knx.paramByte(SAX_Ch11WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch11WinOpenSlat                     (knx.paramByte(SAX_Ch11WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch11WinTiltPos                      (knx.paramByte(SAX_Ch11WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch11WinTiltSlat                     (knx.paramByte(SAX_Ch11WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch11WinLockOutOn                    ((bool)(knx.paramByte(SAX_Ch11WinLockOutOn) & SAX_Ch11WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch11WinLockOut                      (knx.paramByte(SAX_Ch11WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch11WinWait                         (knx.paramByte(SAX_Ch11WinWait))
// Nach dem Schließen
#define ParamSAX_Ch11WinAfter                        ((knx.paramByte(SAX_Ch11WinAfter) & SAX_Ch11WinAfterMask) >> SAX_Ch11WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch11DsSend                          ((bool)(knx.paramByte(SAX_Ch11DsSend) & SAX_Ch11DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch11DsChangePct                     (knx.paramByte(SAX_Ch11DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch11DsCyclic                        (knx.paramWord(SAX_Ch11DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch11TWinOn                          ((bool)(knx.paramByte(SAX_Ch11TWinOn) & SAX_Ch11TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch11TWinInvert                      ((bool)(knx.paramByte(SAX_Ch11TWinInvert) & SAX_Ch11TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch11TWinAction                      ((knx.paramByte(SAX_Ch11TWinAction) & SAX_Ch11TWinActionMask) >> SAX_Ch11TWinActionShift)
// Verzögerung
#define ParamSAX_Ch11TWinDelay                       (knx.paramByte(SAX_Ch11TWinDelay))
// Funktion
#define ParamSAX_Ch12FunctionSel                     ((knx.paramByte(SAX_Ch12FunctionSel) & SAX_Ch12FunctionSelMask) >> SAX_Ch12FunctionSelShift)
// Phase
#define ParamSAX_Ch12Phase                           (knx.paramByte(SAX_Ch12Phase) & SAX_Ch12PhaseMask)
// Wirksame Funktion
#define ParamSAX_Ch12Function                        ((knx.paramByte(SAX_Ch12Function) & SAX_Ch12FunctionMask) >> SAX_Ch12FunctionShift)
// Phasenausfall melden
#define ParamSAX_Ch12PhaseMonitor                    ((bool)(knx.paramByte(SAX_Ch12PhaseMonitor) & SAX_Ch12PhaseMonitorMask))
// Fahrzeit
#define ParamSAX_Ch12RuntimeMode                     ((bool)(knx.paramByte(SAX_Ch12RuntimeMode) & SAX_Ch12RuntimeModeMask))
// Reagiert auf Windalarm
#define ParamSAX_Ch12AlarmWind                       ((bool)(knx.paramByte(SAX_Ch12AlarmWind) & SAX_Ch12AlarmWindMask))
// Reagiert auf Regenalarm
#define ParamSAX_Ch12AlarmRain                       ((bool)(knx.paramByte(SAX_Ch12AlarmRain) & SAX_Ch12AlarmRainMask))
// Reagiert auf Frostalarm
#define ParamSAX_Ch12AlarmFrost                      ((bool)(knx.paramByte(SAX_Ch12AlarmFrost) & SAX_Ch12AlarmFrostMask))
// Bei Wetteralarm
#define ParamSAX_Ch12AlarmAction                     ((knx.paramByte(SAX_Ch12AlarmAction) & SAX_Ch12AlarmActionMask) >> SAX_Ch12AlarmActionShift)
// Bei Sperre
#define ParamSAX_Ch12LockAction                      (knx.paramByte(SAX_Ch12LockAction) & SAX_Ch12LockActionMask)
// Nach Busspannungswiederkehr
#define ParamSAX_Ch12BusReturnAction                 ((knx.paramByte(SAX_Ch12BusReturnAction) & SAX_Ch12BusReturnActionMask) >> SAX_Ch12BusReturnActionShift)
// Fahrzeit Auf
#define ParamSAX_Ch12TimeUp                          (knx.paramFloat(SAX_Ch12TimeUp, Float_Enc_IEEE754Single))
// Fahrzeit Ab
#define ParamSAX_Ch12TimeDown                        (knx.paramFloat(SAX_Ch12TimeDown, Float_Enc_IEEE754Single))
// Wendezeit Lamelle (0 → 100 %)
#define ParamSAX_Ch12SlatTime                        (knx.paramFloat(SAX_Ch12SlatTime, Float_Enc_IEEE754Single))
// Lamellenschritt (Stopp/Lamelle)
#define ParamSAX_Ch12SlatStep                        (knx.paramByte(SAX_Ch12SlatStep))
// Umschaltpause bei Richtungswechsel
#define ParamSAX_Ch12PauseReverse                    (knx.paramByte(SAX_Ch12PauseReverse))
// Nachlauf in die Endlage
#define ParamSAX_Ch12EndExtra                        (knx.paramByte(SAX_Ch12EndExtra))
// Endlage erkannt unter
#define ParamSAX_Ch12CurrentThreshold                (knx.paramByte(SAX_Ch12CurrentThreshold))
// Betriebsart
#define ParamSAX_Ch12TMode                           ((bool)(knx.paramByte(SAX_Ch12TMode) & SAX_Ch12TModeMask))
// Heizen/Kühlen über Objekt umschalten
#define ParamSAX_Ch12TModeByKo                       ((bool)(knx.paramByte(SAX_Ch12TModeByKo) & SAX_Ch12TModeByKoMask))
// Notbetrieb bei fehlender Ist-Temperatur
#define ParamSAX_Ch12TEmergency                      ((knx.paramByte(SAX_Ch12TEmergency) & SAX_Ch12TEmergencyMask) >> SAX_Ch12TEmergencyShift)
// Stellantrieb
#define ParamSAX_Ch12TContact                        ((bool)(knx.paramByte(SAX_Ch12TContact) & SAX_Ch12TContactMask))
// Sollwert nach Neustart
#define ParamSAX_Ch12TSetpoint                       (knx.paramFloat(SAX_Ch12TSetpoint, Float_Enc_IEEE754Single))
// Hysterese (gesamt)
#define ParamSAX_Ch12THysteresis                     (knx.paramFloat(SAX_Ch12THysteresis, Float_Enc_IEEE754Single))
// Ist-Temperatur überwachen (0 = nein)
#define ParamSAX_Ch12TMonitor                        (knx.paramByte(SAX_Ch12TMonitor))
// Notbetrieb Einschaltdauer
#define ParamSAX_Ch12TEmergencyPwm                   (knx.paramByte(SAX_Ch12TEmergencyPwm))
// Notbetrieb Zykluszeit
#define ParamSAX_Ch12TPwmCycle                       (knx.paramByte(SAX_Ch12TPwmCycle))
// Frostschutz (Heizen) unter
#define ParamSAX_Ch12TFrost                          (knx.paramByte(SAX_Ch12TFrost))
// Nach Ende der Zwangsführung
#define ParamSAX_Ch12ForceEnd                        ((knx.paramByte(SAX_Ch12ForceEnd) & SAX_Ch12ForceEndMask) >> SAX_Ch12ForceEndShift)
// Verknüpfung
#define ParamSAX_Ch12LinkMode                        ((knx.paramByte(SAX_Ch12LinkMode) & SAX_Ch12LinkModeMask) >> SAX_Ch12LinkModeShift)
// Verknüpfungsobjekt nach Neustart
#define ParamSAX_Ch12LinkInit                        ((bool)(knx.paramByte(SAX_Ch12LinkInit) & SAX_Ch12LinkInitMask))
// Betriebsstunden und Schaltspiele zählen
#define ParamSAX_Ch12CountersOn                      ((bool)(knx.paramByte(SAX_Ch12CountersOn) & SAX_Ch12CountersOnMask))
// Laststatus melden
#define ParamSAX_Ch12LoadOn                          ((bool)(knx.paramByte(SAX_Ch12LoadOn) & SAX_Ch12LoadOnMask))
// Zwangsführung
#define ParamSAX_Ch12ForceActive                     ((bool)(knx.paramByte(SAX_Ch12ForceActive) & SAX_Ch12ForceActiveMask))
// Unterstrom melden (Last ausgefallen)
#define ParamSAX_Ch12UnderAlarm                      ((bool)(knx.paramByte(SAX_Ch12UnderAlarm) & SAX_Ch12UnderAlarmMask))
// Überstrom melden
#define ParamSAX_Ch12OverAlarm                       ((bool)(knx.paramByte(SAX_Ch12OverAlarm) & SAX_Ch12OverAlarmMask))
// Bei Überstrom Kanal ausschalten
#define ParamSAX_Ch12OverOff                         ((bool)(knx.paramByte(SAX_Ch12OverOff) & SAX_Ch12OverOffMask))
// Wartung fällig nach Betriebsstunden (0 = nein)
#define ParamSAX_Ch12HoursLimit                      (knx.paramWord(SAX_Ch12HoursLimit))
// Wartung fällig nach Schaltspielen (0 = nein)
#define ParamSAX_Ch12CyclesLimit                     (knx.paramInt(SAX_Ch12CyclesLimit))
// Last erkannt ab
#define ParamSAX_Ch12LoadThreshold                   (knx.paramByte(SAX_Ch12LoadThreshold))
// Unterstrom, wenn eingeschaltet und unter
#define ParamSAX_Ch12UnderThreshold                  (knx.paramWord(SAX_Ch12UnderThreshold))
// Überstrom über
#define ParamSAX_Ch12OverThreshold                   (knx.paramWord(SAX_Ch12OverThreshold))
// Verzögerung der Strommeldungen
#define ParamSAX_Ch12AlarmDelay                      (knx.paramByte(SAX_Ch12AlarmDelay))
// Nach dem Ausschalten automatisch wieder einschalten
#define ParamSAX_Ch12AutoOn                          ((bool)(knx.paramByte(SAX_Ch12AutoOn) & SAX_Ch12AutoOnMask))
// Objekt Neustart (aus, warten, ein)
#define ParamSAX_Ch12RestartKo                       ((bool)(knx.paramByte(SAX_Ch12RestartKo) & SAX_Ch12RestartKoMask))
// Auszeit
#define ParamSAX_Ch12RestartTime                     (knx.paramWord(SAX_Ch12RestartTime))
// Nur messen (Relais dauerhaft ein)
#define ParamSAX_Ch12MeasureOnly                     ((bool)(knx.paramByte(SAX_Ch12MeasureOnly) & SAX_Ch12MeasureOnlyMask))
// Fensterkontakt
#define ParamSAX_Ch12WinOn                           ((bool)(knx.paramByte(SAX_Ch12WinOn) & SAX_Ch12WinOnMask))
// Eigener Kontakt für gekippt
#define ParamSAX_Ch12WinTiltOn                       ((bool)(knx.paramByte(SAX_Ch12WinTiltOn) & SAX_Ch12WinTiltOnMask))
// Objekt Fenster offen
#define ParamSAX_Ch12WinOpenInvert                   ((bool)(knx.paramByte(SAX_Ch12WinOpenInvert) & SAX_Ch12WinOpenInvertMask))
// Objekt Fenster gekippt
#define ParamSAX_Ch12WinTiltInvert                   ((bool)(knx.paramByte(SAX_Ch12WinTiltInvert) & SAX_Ch12WinTiltInvertMask))
// Fenster offen: Position anfahren
#define ParamSAX_Ch12WinOpenPosCtl                   ((knx.paramByte(SAX_Ch12WinOpenPosCtl) & SAX_Ch12WinOpenPosCtlMask) >> SAX_Ch12WinOpenPosCtlShift)
// Fenster offen: Lamelle
#define ParamSAX_Ch12WinOpenSlatCtl                  ((knx.paramByte(SAX_Ch12WinOpenSlatCtl) & SAX_Ch12WinOpenSlatCtlMask) >> SAX_Ch12WinOpenSlatCtlShift)
// Fenster gekippt: Position anfahren
#define ParamSAX_Ch12WinTiltPosCtl                   ((knx.paramByte(SAX_Ch12WinTiltPosCtl) & SAX_Ch12WinTiltPosCtlMask) >> SAX_Ch12WinTiltPosCtlShift)
// Fenster gekippt: Lamelle
#define ParamSAX_Ch12WinTiltSlatCtl                  (knx.paramByte(SAX_Ch12WinTiltSlatCtl) & SAX_Ch12WinTiltSlatCtlMask)
// Fenster offen: Position Höhe
#define ParamSAX_Ch12WinOpenPos                      (knx.paramByte(SAX_Ch12WinOpenPos))
// Fenster offen: Position Lamelle
#define ParamSAX_Ch12WinOpenSlat                     (knx.paramByte(SAX_Ch12WinOpenSlat))
// Fenster gekippt: Position Höhe
#define ParamSAX_Ch12WinTiltPos                      (knx.paramByte(SAX_Ch12WinTiltPos))
// Fenster gekippt: Position Lamelle
#define ParamSAX_Ch12WinTiltSlat                     (knx.paramByte(SAX_Ch12WinTiltSlat))
// Aussperrschutz (Fenster offen)
#define ParamSAX_Ch12WinLockOutOn                    ((bool)(knx.paramByte(SAX_Ch12WinLockOutOn) & SAX_Ch12WinLockOutOnMask))
// Aussperrschutz: nicht tiefer als
#define ParamSAX_Ch12WinLockOut                      (knx.paramByte(SAX_Ch12WinLockOut))
// Kontaktänderung auswerten nach
#define ParamSAX_Ch12WinWait                         (knx.paramByte(SAX_Ch12WinWait))
// Nach dem Schließen
#define ParamSAX_Ch12WinAfter                        ((knx.paramByte(SAX_Ch12WinAfter) & SAX_Ch12WinAfterMask) >> SAX_Ch12WinAfterShift)
// Messwerte je Phase und gesamt senden
#define ParamSAX_Ch12DsSend                          ((bool)(knx.paramByte(SAX_Ch12DsSend) & SAX_Ch12DsSendMask))
// Bei Änderung um
#define ParamSAX_Ch12DsChangePct                     (knx.paramByte(SAX_Ch12DsChangePct))
// Zyklisch senden (0 = nicht)
#define ParamSAX_Ch12DsCyclic                        (knx.paramWord(SAX_Ch12DsCyclic))
// Fensterkontakt
#define ParamSAX_Ch12TWinOn                          ((bool)(knx.paramByte(SAX_Ch12TWinOn) & SAX_Ch12TWinOnMask))
// Objekt Fensterkontakt
#define ParamSAX_Ch12TWinInvert                      ((bool)(knx.paramByte(SAX_Ch12TWinInvert) & SAX_Ch12TWinInvertMask))
// Bei offenem Fenster
#define ParamSAX_Ch12TWinAction                      ((knx.paramByte(SAX_Ch12TWinAction) & SAX_Ch12TWinActionMask) >> SAX_Ch12TWinActionShift)
// Verzögerung
#define ParamSAX_Ch12TWinDelay                       (knx.paramByte(SAX_Ch12TWinDelay))
// Leistung je Phase senden
#define ParamSAX_PhasePowerSend                      ((bool)(knx.paramByte(SAX_PhasePowerSend) & SAX_PhasePowerSendMask))
// Phasen automatisch erkennen
#define ParamSAX_PhaseAuto                           ((bool)(knx.paramByte(SAX_PhaseAuto) & SAX_PhaseAutoMask))

#define SAX_KoCh1UpDown 590
#define SAX_KoCh1StopStep 591
#define SAX_KoCh1Position 592
#define SAX_KoCh1SlatPosition 593
#define SAX_KoCh1PositionStatus 594
#define SAX_KoCh1SlatStatus 595
#define SAX_KoCh1Moving 596
#define SAX_KoCh1TopEnd 597
#define SAX_KoCh1BottomEnd 598
#define SAX_KoCh1Lock 599
#define SAX_KoCh1Learn 600
#define SAX_KoCh1Actual 601
#define SAX_KoCh1Setpoint 602
#define SAX_KoCh1SetpointStatus 603
#define SAX_KoCh1HeatCool 604
#define SAX_KoCh1Output 605
#define SAX_KoCh1Fault 606
#define SAX_KoCh1PhaseFault 607
#define SAX_KoCh1Force 608
#define SAX_KoCh1Link 609
#define SAX_KoCh1Hours 610
#define SAX_KoCh1Cycles 611
#define SAX_KoCh1CounterReset 612
#define SAX_KoCh1Maintenance 613
#define SAX_KoCh1Load 614
#define SAX_KoCh1Under 615
#define SAX_KoCh1Over 616
#define SAX_KoCh1Restart 617
#define SAX_KoCh1Restarting 618
#define SAX_KoCh1WinOpen 619
#define SAX_KoCh1WinTilt 620
#define SAX_KoCh1WinLock 621
#define SAX_KoCh1WinActive 622
#define SAX_KoCh1PowerL1 623
#define SAX_KoCh1PowerL2 624
#define SAX_KoCh1PowerL3 625
#define SAX_KoCh1PowerSum 626
#define SAX_KoCh1CurrentL1 627
#define SAX_KoCh1CurrentL2 628
#define SAX_KoCh1CurrentL3 629
#define SAX_KoCh1CurrentSum 630
#define SAX_KoCh1VoltageL1 631
#define SAX_KoCh1VoltageL2 632
#define SAX_KoCh1VoltageL3 633
#define SAX_KoCh2UpDown 634
#define SAX_KoCh2StopStep 635
#define SAX_KoCh2Position 636
#define SAX_KoCh2SlatPosition 637
#define SAX_KoCh2PositionStatus 638
#define SAX_KoCh2SlatStatus 639
#define SAX_KoCh2Moving 640
#define SAX_KoCh2TopEnd 641
#define SAX_KoCh2BottomEnd 642
#define SAX_KoCh2Lock 643
#define SAX_KoCh2Learn 644
#define SAX_KoCh2Actual 645
#define SAX_KoCh2Setpoint 646
#define SAX_KoCh2SetpointStatus 647
#define SAX_KoCh2HeatCool 648
#define SAX_KoCh2Output 649
#define SAX_KoCh2Fault 650
#define SAX_KoCh2PhaseFault 651
#define SAX_KoCh2Force 652
#define SAX_KoCh2Link 653
#define SAX_KoCh2Hours 654
#define SAX_KoCh2Cycles 655
#define SAX_KoCh2CounterReset 656
#define SAX_KoCh2Maintenance 657
#define SAX_KoCh2Load 658
#define SAX_KoCh2Under 659
#define SAX_KoCh2Over 660
#define SAX_KoCh2Restart 661
#define SAX_KoCh2Restarting 662
#define SAX_KoCh2WinOpen 663
#define SAX_KoCh2WinTilt 664
#define SAX_KoCh2WinLock 665
#define SAX_KoCh2WinActive 666
#define SAX_KoCh2PowerL1 667
#define SAX_KoCh2PowerL2 668
#define SAX_KoCh2PowerL3 669
#define SAX_KoCh2PowerSum 670
#define SAX_KoCh2CurrentL1 671
#define SAX_KoCh2CurrentL2 672
#define SAX_KoCh2CurrentL3 673
#define SAX_KoCh2CurrentSum 674
#define SAX_KoCh2VoltageL1 675
#define SAX_KoCh2VoltageL2 676
#define SAX_KoCh2VoltageL3 677
#define SAX_KoCh3UpDown 678
#define SAX_KoCh3StopStep 679
#define SAX_KoCh3Position 680
#define SAX_KoCh3SlatPosition 681
#define SAX_KoCh3PositionStatus 682
#define SAX_KoCh3SlatStatus 683
#define SAX_KoCh3Moving 684
#define SAX_KoCh3TopEnd 685
#define SAX_KoCh3BottomEnd 686
#define SAX_KoCh3Lock 687
#define SAX_KoCh3Learn 688
#define SAX_KoCh3Actual 689
#define SAX_KoCh3Setpoint 690
#define SAX_KoCh3SetpointStatus 691
#define SAX_KoCh3HeatCool 692
#define SAX_KoCh3Output 693
#define SAX_KoCh3Fault 694
#define SAX_KoCh3PhaseFault 695
#define SAX_KoCh3Force 696
#define SAX_KoCh3Link 697
#define SAX_KoCh3Hours 698
#define SAX_KoCh3Cycles 699
#define SAX_KoCh3CounterReset 700
#define SAX_KoCh3Maintenance 701
#define SAX_KoCh3Load 702
#define SAX_KoCh3Under 703
#define SAX_KoCh3Over 704
#define SAX_KoCh3Restart 705
#define SAX_KoCh3Restarting 706
#define SAX_KoCh3WinOpen 707
#define SAX_KoCh3WinTilt 708
#define SAX_KoCh3WinLock 709
#define SAX_KoCh3WinActive 710
#define SAX_KoCh3PowerL1 711
#define SAX_KoCh3PowerL2 712
#define SAX_KoCh3PowerL3 713
#define SAX_KoCh3PowerSum 714
#define SAX_KoCh3CurrentL1 715
#define SAX_KoCh3CurrentL2 716
#define SAX_KoCh3CurrentL3 717
#define SAX_KoCh3CurrentSum 718
#define SAX_KoCh3VoltageL1 719
#define SAX_KoCh3VoltageL2 720
#define SAX_KoCh3VoltageL3 721
#define SAX_KoCh4UpDown 722
#define SAX_KoCh4StopStep 723
#define SAX_KoCh4Position 724
#define SAX_KoCh4SlatPosition 725
#define SAX_KoCh4PositionStatus 726
#define SAX_KoCh4SlatStatus 727
#define SAX_KoCh4Moving 728
#define SAX_KoCh4TopEnd 729
#define SAX_KoCh4BottomEnd 730
#define SAX_KoCh4Lock 731
#define SAX_KoCh4Learn 732
#define SAX_KoCh4Actual 733
#define SAX_KoCh4Setpoint 734
#define SAX_KoCh4SetpointStatus 735
#define SAX_KoCh4HeatCool 736
#define SAX_KoCh4Output 737
#define SAX_KoCh4Fault 738
#define SAX_KoCh4PhaseFault 739
#define SAX_KoCh4Force 740
#define SAX_KoCh4Link 741
#define SAX_KoCh4Hours 742
#define SAX_KoCh4Cycles 743
#define SAX_KoCh4CounterReset 744
#define SAX_KoCh4Maintenance 745
#define SAX_KoCh4Load 746
#define SAX_KoCh4Under 747
#define SAX_KoCh4Over 748
#define SAX_KoCh4Restart 749
#define SAX_KoCh4Restarting 750
#define SAX_KoCh4WinOpen 751
#define SAX_KoCh4WinTilt 752
#define SAX_KoCh4WinLock 753
#define SAX_KoCh4WinActive 754
#define SAX_KoCh4PowerL1 755
#define SAX_KoCh4PowerL2 756
#define SAX_KoCh4PowerL3 757
#define SAX_KoCh4PowerSum 758
#define SAX_KoCh4CurrentL1 759
#define SAX_KoCh4CurrentL2 760
#define SAX_KoCh4CurrentL3 761
#define SAX_KoCh4CurrentSum 762
#define SAX_KoCh4VoltageL1 763
#define SAX_KoCh4VoltageL2 764
#define SAX_KoCh4VoltageL3 765
#define SAX_KoCh5UpDown 766
#define SAX_KoCh5StopStep 767
#define SAX_KoCh5Position 768
#define SAX_KoCh5SlatPosition 769
#define SAX_KoCh5PositionStatus 770
#define SAX_KoCh5SlatStatus 771
#define SAX_KoCh5Moving 772
#define SAX_KoCh5TopEnd 773
#define SAX_KoCh5BottomEnd 774
#define SAX_KoCh5Lock 775
#define SAX_KoCh5Learn 776
#define SAX_KoCh5Actual 777
#define SAX_KoCh5Setpoint 778
#define SAX_KoCh5SetpointStatus 779
#define SAX_KoCh5HeatCool 780
#define SAX_KoCh5Output 781
#define SAX_KoCh5Fault 782
#define SAX_KoCh5PhaseFault 783
#define SAX_KoCh5Force 784
#define SAX_KoCh5Link 785
#define SAX_KoCh5Hours 786
#define SAX_KoCh5Cycles 787
#define SAX_KoCh5CounterReset 788
#define SAX_KoCh5Maintenance 789
#define SAX_KoCh5Load 790
#define SAX_KoCh5Under 791
#define SAX_KoCh5Over 792
#define SAX_KoCh5Restart 793
#define SAX_KoCh5Restarting 794
#define SAX_KoCh5WinOpen 795
#define SAX_KoCh5WinTilt 796
#define SAX_KoCh5WinLock 797
#define SAX_KoCh5WinActive 798
#define SAX_KoCh5PowerL1 799
#define SAX_KoCh5PowerL2 800
#define SAX_KoCh5PowerL3 801
#define SAX_KoCh5PowerSum 802
#define SAX_KoCh5CurrentL1 803
#define SAX_KoCh5CurrentL2 804
#define SAX_KoCh5CurrentL3 805
#define SAX_KoCh5CurrentSum 806
#define SAX_KoCh5VoltageL1 807
#define SAX_KoCh5VoltageL2 808
#define SAX_KoCh5VoltageL3 809
#define SAX_KoCh6UpDown 810
#define SAX_KoCh6StopStep 811
#define SAX_KoCh6Position 812
#define SAX_KoCh6SlatPosition 813
#define SAX_KoCh6PositionStatus 814
#define SAX_KoCh6SlatStatus 815
#define SAX_KoCh6Moving 816
#define SAX_KoCh6TopEnd 817
#define SAX_KoCh6BottomEnd 818
#define SAX_KoCh6Lock 819
#define SAX_KoCh6Learn 820
#define SAX_KoCh6Actual 821
#define SAX_KoCh6Setpoint 822
#define SAX_KoCh6SetpointStatus 823
#define SAX_KoCh6HeatCool 824
#define SAX_KoCh6Output 825
#define SAX_KoCh6Fault 826
#define SAX_KoCh6PhaseFault 827
#define SAX_KoCh6Force 828
#define SAX_KoCh6Link 829
#define SAX_KoCh6Hours 830
#define SAX_KoCh6Cycles 831
#define SAX_KoCh6CounterReset 832
#define SAX_KoCh6Maintenance 833
#define SAX_KoCh6Load 834
#define SAX_KoCh6Under 835
#define SAX_KoCh6Over 836
#define SAX_KoCh6Restart 837
#define SAX_KoCh6Restarting 838
#define SAX_KoCh6WinOpen 839
#define SAX_KoCh6WinTilt 840
#define SAX_KoCh6WinLock 841
#define SAX_KoCh6WinActive 842
#define SAX_KoCh6PowerL1 843
#define SAX_KoCh6PowerL2 844
#define SAX_KoCh6PowerL3 845
#define SAX_KoCh6PowerSum 846
#define SAX_KoCh6CurrentL1 847
#define SAX_KoCh6CurrentL2 848
#define SAX_KoCh6CurrentL3 849
#define SAX_KoCh6CurrentSum 850
#define SAX_KoCh6VoltageL1 851
#define SAX_KoCh6VoltageL2 852
#define SAX_KoCh6VoltageL3 853
#define SAX_KoCh7UpDown 854
#define SAX_KoCh7StopStep 855
#define SAX_KoCh7Position 856
#define SAX_KoCh7SlatPosition 857
#define SAX_KoCh7PositionStatus 858
#define SAX_KoCh7SlatStatus 859
#define SAX_KoCh7Moving 860
#define SAX_KoCh7TopEnd 861
#define SAX_KoCh7BottomEnd 862
#define SAX_KoCh7Lock 863
#define SAX_KoCh7Learn 864
#define SAX_KoCh7Actual 865
#define SAX_KoCh7Setpoint 866
#define SAX_KoCh7SetpointStatus 867
#define SAX_KoCh7HeatCool 868
#define SAX_KoCh7Output 869
#define SAX_KoCh7Fault 870
#define SAX_KoCh7PhaseFault 871
#define SAX_KoCh7Force 872
#define SAX_KoCh7Link 873
#define SAX_KoCh7Hours 874
#define SAX_KoCh7Cycles 875
#define SAX_KoCh7CounterReset 876
#define SAX_KoCh7Maintenance 877
#define SAX_KoCh7Load 878
#define SAX_KoCh7Under 879
#define SAX_KoCh7Over 880
#define SAX_KoCh7Restart 881
#define SAX_KoCh7Restarting 882
#define SAX_KoCh7WinOpen 883
#define SAX_KoCh7WinTilt 884
#define SAX_KoCh7WinLock 885
#define SAX_KoCh7WinActive 886
#define SAX_KoCh7PowerL1 887
#define SAX_KoCh7PowerL2 888
#define SAX_KoCh7PowerL3 889
#define SAX_KoCh7PowerSum 890
#define SAX_KoCh7CurrentL1 891
#define SAX_KoCh7CurrentL2 892
#define SAX_KoCh7CurrentL3 893
#define SAX_KoCh7CurrentSum 894
#define SAX_KoCh7VoltageL1 895
#define SAX_KoCh7VoltageL2 896
#define SAX_KoCh7VoltageL3 897
#define SAX_KoCh8UpDown 898
#define SAX_KoCh8StopStep 899
#define SAX_KoCh8Position 900
#define SAX_KoCh8SlatPosition 901
#define SAX_KoCh8PositionStatus 902
#define SAX_KoCh8SlatStatus 903
#define SAX_KoCh8Moving 904
#define SAX_KoCh8TopEnd 905
#define SAX_KoCh8BottomEnd 906
#define SAX_KoCh8Lock 907
#define SAX_KoCh8Learn 908
#define SAX_KoCh8Actual 909
#define SAX_KoCh8Setpoint 910
#define SAX_KoCh8SetpointStatus 911
#define SAX_KoCh8HeatCool 912
#define SAX_KoCh8Output 913
#define SAX_KoCh8Fault 914
#define SAX_KoCh8PhaseFault 915
#define SAX_KoCh8Force 916
#define SAX_KoCh8Link 917
#define SAX_KoCh8Hours 918
#define SAX_KoCh8Cycles 919
#define SAX_KoCh8CounterReset 920
#define SAX_KoCh8Maintenance 921
#define SAX_KoCh8Load 922
#define SAX_KoCh8Under 923
#define SAX_KoCh8Over 924
#define SAX_KoCh8Restart 925
#define SAX_KoCh8Restarting 926
#define SAX_KoCh8WinOpen 927
#define SAX_KoCh8WinTilt 928
#define SAX_KoCh8WinLock 929
#define SAX_KoCh8WinActive 930
#define SAX_KoCh8PowerL1 931
#define SAX_KoCh8PowerL2 932
#define SAX_KoCh8PowerL3 933
#define SAX_KoCh8PowerSum 934
#define SAX_KoCh8CurrentL1 935
#define SAX_KoCh8CurrentL2 936
#define SAX_KoCh8CurrentL3 937
#define SAX_KoCh8CurrentSum 938
#define SAX_KoCh8VoltageL1 939
#define SAX_KoCh8VoltageL2 940
#define SAX_KoCh8VoltageL3 941
#define SAX_KoCh9UpDown 942
#define SAX_KoCh9StopStep 943
#define SAX_KoCh9Position 944
#define SAX_KoCh9SlatPosition 945
#define SAX_KoCh9PositionStatus 946
#define SAX_KoCh9SlatStatus 947
#define SAX_KoCh9Moving 948
#define SAX_KoCh9TopEnd 949
#define SAX_KoCh9BottomEnd 950
#define SAX_KoCh9Lock 951
#define SAX_KoCh9Learn 952
#define SAX_KoCh9Actual 953
#define SAX_KoCh9Setpoint 954
#define SAX_KoCh9SetpointStatus 955
#define SAX_KoCh9HeatCool 956
#define SAX_KoCh9Output 957
#define SAX_KoCh9Fault 958
#define SAX_KoCh9PhaseFault 959
#define SAX_KoCh9Force 960
#define SAX_KoCh9Link 961
#define SAX_KoCh9Hours 962
#define SAX_KoCh9Cycles 963
#define SAX_KoCh9CounterReset 964
#define SAX_KoCh9Maintenance 965
#define SAX_KoCh9Load 966
#define SAX_KoCh9Under 967
#define SAX_KoCh9Over 968
#define SAX_KoCh9Restart 969
#define SAX_KoCh9Restarting 970
#define SAX_KoCh9WinOpen 971
#define SAX_KoCh9WinTilt 972
#define SAX_KoCh9WinLock 973
#define SAX_KoCh9WinActive 974
#define SAX_KoCh9PowerL1 975
#define SAX_KoCh9PowerL2 976
#define SAX_KoCh9PowerL3 977
#define SAX_KoCh9PowerSum 978
#define SAX_KoCh9CurrentL1 979
#define SAX_KoCh9CurrentL2 980
#define SAX_KoCh9CurrentL3 981
#define SAX_KoCh9CurrentSum 982
#define SAX_KoCh9VoltageL1 983
#define SAX_KoCh9VoltageL2 984
#define SAX_KoCh9VoltageL3 985
#define SAX_KoCh10UpDown 986
#define SAX_KoCh10StopStep 987
#define SAX_KoCh10Position 988
#define SAX_KoCh10SlatPosition 989
#define SAX_KoCh10PositionStatus 990
#define SAX_KoCh10SlatStatus 991
#define SAX_KoCh10Moving 992
#define SAX_KoCh10TopEnd 993
#define SAX_KoCh10BottomEnd 994
#define SAX_KoCh10Lock 995
#define SAX_KoCh10Learn 996
#define SAX_KoCh10Actual 997
#define SAX_KoCh10Setpoint 998
#define SAX_KoCh10SetpointStatus 999
#define SAX_KoCh10HeatCool 1000
#define SAX_KoCh10Output 1001
#define SAX_KoCh10Fault 1002
#define SAX_KoCh10PhaseFault 1003
#define SAX_KoCh10Force 1004
#define SAX_KoCh10Link 1005
#define SAX_KoCh10Hours 1006
#define SAX_KoCh10Cycles 1007
#define SAX_KoCh10CounterReset 1008
#define SAX_KoCh10Maintenance 1009
#define SAX_KoCh10Load 1010
#define SAX_KoCh10Under 1011
#define SAX_KoCh10Over 1012
#define SAX_KoCh10Restart 1013
#define SAX_KoCh10Restarting 1014
#define SAX_KoCh10WinOpen 1015
#define SAX_KoCh10WinTilt 1016
#define SAX_KoCh10WinLock 1017
#define SAX_KoCh10WinActive 1018
#define SAX_KoCh10PowerL1 1019
#define SAX_KoCh10PowerL2 1020
#define SAX_KoCh10PowerL3 1021
#define SAX_KoCh10PowerSum 1022
#define SAX_KoCh10CurrentL1 1023
#define SAX_KoCh10CurrentL2 1024
#define SAX_KoCh10CurrentL3 1025
#define SAX_KoCh10CurrentSum 1026
#define SAX_KoCh10VoltageL1 1027
#define SAX_KoCh10VoltageL2 1028
#define SAX_KoCh10VoltageL3 1029
#define SAX_KoCh11UpDown 1030
#define SAX_KoCh11StopStep 1031
#define SAX_KoCh11Position 1032
#define SAX_KoCh11SlatPosition 1033
#define SAX_KoCh11PositionStatus 1034
#define SAX_KoCh11SlatStatus 1035
#define SAX_KoCh11Moving 1036
#define SAX_KoCh11TopEnd 1037
#define SAX_KoCh11BottomEnd 1038
#define SAX_KoCh11Lock 1039
#define SAX_KoCh11Learn 1040
#define SAX_KoCh11Actual 1041
#define SAX_KoCh11Setpoint 1042
#define SAX_KoCh11SetpointStatus 1043
#define SAX_KoCh11HeatCool 1044
#define SAX_KoCh11Output 1045
#define SAX_KoCh11Fault 1046
#define SAX_KoCh11PhaseFault 1047
#define SAX_KoCh11Force 1048
#define SAX_KoCh11Link 1049
#define SAX_KoCh11Hours 1050
#define SAX_KoCh11Cycles 1051
#define SAX_KoCh11CounterReset 1052
#define SAX_KoCh11Maintenance 1053
#define SAX_KoCh11Load 1054
#define SAX_KoCh11Under 1055
#define SAX_KoCh11Over 1056
#define SAX_KoCh11Restart 1057
#define SAX_KoCh11Restarting 1058
#define SAX_KoCh11WinOpen 1059
#define SAX_KoCh11WinTilt 1060
#define SAX_KoCh11WinLock 1061
#define SAX_KoCh11WinActive 1062
#define SAX_KoCh11PowerL1 1063
#define SAX_KoCh11PowerL2 1064
#define SAX_KoCh11PowerL3 1065
#define SAX_KoCh11PowerSum 1066
#define SAX_KoCh11CurrentL1 1067
#define SAX_KoCh11CurrentL2 1068
#define SAX_KoCh11CurrentL3 1069
#define SAX_KoCh11CurrentSum 1070
#define SAX_KoCh11VoltageL1 1071
#define SAX_KoCh11VoltageL2 1072
#define SAX_KoCh11VoltageL3 1073
#define SAX_KoCh12UpDown 1074
#define SAX_KoCh12StopStep 1075
#define SAX_KoCh12Position 1076
#define SAX_KoCh12SlatPosition 1077
#define SAX_KoCh12PositionStatus 1078
#define SAX_KoCh12SlatStatus 1079
#define SAX_KoCh12Moving 1080
#define SAX_KoCh12TopEnd 1081
#define SAX_KoCh12BottomEnd 1082
#define SAX_KoCh12Lock 1083
#define SAX_KoCh12Learn 1084
#define SAX_KoCh12Actual 1085
#define SAX_KoCh12Setpoint 1086
#define SAX_KoCh12SetpointStatus 1087
#define SAX_KoCh12HeatCool 1088
#define SAX_KoCh12Output 1089
#define SAX_KoCh12Fault 1090
#define SAX_KoCh12PhaseFault 1091
#define SAX_KoCh12Force 1092
#define SAX_KoCh12Link 1093
#define SAX_KoCh12Hours 1094
#define SAX_KoCh12Cycles 1095
#define SAX_KoCh12CounterReset 1096
#define SAX_KoCh12Maintenance 1097
#define SAX_KoCh12Load 1098
#define SAX_KoCh12Under 1099
#define SAX_KoCh12Over 1100
#define SAX_KoCh12Restart 1101
#define SAX_KoCh12Restarting 1102
#define SAX_KoCh12WinOpen 1103
#define SAX_KoCh12WinTilt 1104
#define SAX_KoCh12WinLock 1105
#define SAX_KoCh12WinActive 1106
#define SAX_KoCh12PowerL1 1107
#define SAX_KoCh12PowerL2 1108
#define SAX_KoCh12PowerL3 1109
#define SAX_KoCh12PowerSum 1110
#define SAX_KoCh12CurrentL1 1111
#define SAX_KoCh12CurrentL2 1112
#define SAX_KoCh12CurrentL3 1113
#define SAX_KoCh12CurrentSum 1114
#define SAX_KoCh12VoltageL1 1115
#define SAX_KoCh12VoltageL2 1116
#define SAX_KoCh12VoltageL3 1117
#define SAX_KoPowerL1 580
#define SAX_KoPowerL2 581
#define SAX_KoPowerL3 582
#define SAX_KoWind 583
#define SAX_KoRain 584
#define SAX_KoFrost 585

// Auf/Ab
#define KoSAX_Ch1UpDown                           (knx.getGroupObject(SAX_KoCh1UpDown))
// Stopp/Lamelle
#define KoSAX_Ch1StopStep                         (knx.getGroupObject(SAX_KoCh1StopStep))
// Position Höhe
#define KoSAX_Ch1Position                         (knx.getGroupObject(SAX_KoCh1Position))
// Position Lamelle
#define KoSAX_Ch1SlatPosition                     (knx.getGroupObject(SAX_KoCh1SlatPosition))
// Status Höhe
#define KoSAX_Ch1PositionStatus                   (knx.getGroupObject(SAX_KoCh1PositionStatus))
// Status Lamelle
#define KoSAX_Ch1SlatStatus                       (knx.getGroupObject(SAX_KoCh1SlatStatus))
// Status Fahrt
#define KoSAX_Ch1Moving                           (knx.getGroupObject(SAX_KoCh1Moving))
// Status obere Endlage
#define KoSAX_Ch1TopEnd                           (knx.getGroupObject(SAX_KoCh1TopEnd))
// Status untere Endlage
#define KoSAX_Ch1BottomEnd                        (knx.getGroupObject(SAX_KoCh1BottomEnd))
// Sperre
#define KoSAX_Ch1Lock                             (knx.getGroupObject(SAX_KoCh1Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch1Learn                            (knx.getGroupObject(SAX_KoCh1Learn))
// Ist-Temperatur
#define KoSAX_Ch1Actual                           (knx.getGroupObject(SAX_KoCh1Actual))
// Sollwert
#define KoSAX_Ch1Setpoint                         (knx.getGroupObject(SAX_KoCh1Setpoint))
// Status Sollwert
#define KoSAX_Ch1SetpointStatus                   (knx.getGroupObject(SAX_KoCh1SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch1HeatCool                         (knx.getGroupObject(SAX_KoCh1HeatCool))
// Status Stellgröße
#define KoSAX_Ch1Output                           (knx.getGroupObject(SAX_KoCh1Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch1Fault                            (knx.getGroupObject(SAX_KoCh1Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch1PhaseFault                       (knx.getGroupObject(SAX_KoCh1PhaseFault))
// Zwangsführung
#define KoSAX_Ch1Force                            (knx.getGroupObject(SAX_KoCh1Force))
// Verknüpfung
#define KoSAX_Ch1Link                             (knx.getGroupObject(SAX_KoCh1Link))
// Betriebsstunden
#define KoSAX_Ch1Hours                            (knx.getGroupObject(SAX_KoCh1Hours))
// Schaltspiele
#define KoSAX_Ch1Cycles                           (knx.getGroupObject(SAX_KoCh1Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch1CounterReset                     (knx.getGroupObject(SAX_KoCh1CounterReset))
// Wartung fällig
#define KoSAX_Ch1Maintenance                      (knx.getGroupObject(SAX_KoCh1Maintenance))
// Laststatus
#define KoSAX_Ch1Load                             (knx.getGroupObject(SAX_KoCh1Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch1Under                            (knx.getGroupObject(SAX_KoCh1Under))
// Überstrom
#define KoSAX_Ch1Over                             (knx.getGroupObject(SAX_KoCh1Over))
// Neustart
#define KoSAX_Ch1Restart                          (knx.getGroupObject(SAX_KoCh1Restart))
// Neustart läuft
#define KoSAX_Ch1Restarting                       (knx.getGroupObject(SAX_KoCh1Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch1WinOpen                          (knx.getGroupObject(SAX_KoCh1WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch1WinTilt                          (knx.getGroupObject(SAX_KoCh1WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch1WinLock                          (knx.getGroupObject(SAX_KoCh1WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch1WinActive                        (knx.getGroupObject(SAX_KoCh1WinActive))
// Wirkleistung L1
#define KoSAX_Ch1PowerL1                          (knx.getGroupObject(SAX_KoCh1PowerL1))
// Wirkleistung L2
#define KoSAX_Ch1PowerL2                          (knx.getGroupObject(SAX_KoCh1PowerL2))
// Wirkleistung L3
#define KoSAX_Ch1PowerL3                          (knx.getGroupObject(SAX_KoCh1PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch1PowerSum                         (knx.getGroupObject(SAX_KoCh1PowerSum))
// Strom L1
#define KoSAX_Ch1CurrentL1                        (knx.getGroupObject(SAX_KoCh1CurrentL1))
// Strom L2
#define KoSAX_Ch1CurrentL2                        (knx.getGroupObject(SAX_KoCh1CurrentL2))
// Strom L3
#define KoSAX_Ch1CurrentL3                        (knx.getGroupObject(SAX_KoCh1CurrentL3))
// Strom gesamt
#define KoSAX_Ch1CurrentSum                       (knx.getGroupObject(SAX_KoCh1CurrentSum))
// Spannung L1
#define KoSAX_Ch1VoltageL1                        (knx.getGroupObject(SAX_KoCh1VoltageL1))
// Spannung L2
#define KoSAX_Ch1VoltageL2                        (knx.getGroupObject(SAX_KoCh1VoltageL2))
// Spannung L3
#define KoSAX_Ch1VoltageL3                        (knx.getGroupObject(SAX_KoCh1VoltageL3))
// Auf/Ab
#define KoSAX_Ch2UpDown                           (knx.getGroupObject(SAX_KoCh2UpDown))
// Stopp/Lamelle
#define KoSAX_Ch2StopStep                         (knx.getGroupObject(SAX_KoCh2StopStep))
// Position Höhe
#define KoSAX_Ch2Position                         (knx.getGroupObject(SAX_KoCh2Position))
// Position Lamelle
#define KoSAX_Ch2SlatPosition                     (knx.getGroupObject(SAX_KoCh2SlatPosition))
// Status Höhe
#define KoSAX_Ch2PositionStatus                   (knx.getGroupObject(SAX_KoCh2PositionStatus))
// Status Lamelle
#define KoSAX_Ch2SlatStatus                       (knx.getGroupObject(SAX_KoCh2SlatStatus))
// Status Fahrt
#define KoSAX_Ch2Moving                           (knx.getGroupObject(SAX_KoCh2Moving))
// Status obere Endlage
#define KoSAX_Ch2TopEnd                           (knx.getGroupObject(SAX_KoCh2TopEnd))
// Status untere Endlage
#define KoSAX_Ch2BottomEnd                        (knx.getGroupObject(SAX_KoCh2BottomEnd))
// Sperre
#define KoSAX_Ch2Lock                             (knx.getGroupObject(SAX_KoCh2Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch2Learn                            (knx.getGroupObject(SAX_KoCh2Learn))
// Ist-Temperatur
#define KoSAX_Ch2Actual                           (knx.getGroupObject(SAX_KoCh2Actual))
// Sollwert
#define KoSAX_Ch2Setpoint                         (knx.getGroupObject(SAX_KoCh2Setpoint))
// Status Sollwert
#define KoSAX_Ch2SetpointStatus                   (knx.getGroupObject(SAX_KoCh2SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch2HeatCool                         (knx.getGroupObject(SAX_KoCh2HeatCool))
// Status Stellgröße
#define KoSAX_Ch2Output                           (knx.getGroupObject(SAX_KoCh2Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch2Fault                            (knx.getGroupObject(SAX_KoCh2Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch2PhaseFault                       (knx.getGroupObject(SAX_KoCh2PhaseFault))
// Zwangsführung
#define KoSAX_Ch2Force                            (knx.getGroupObject(SAX_KoCh2Force))
// Verknüpfung
#define KoSAX_Ch2Link                             (knx.getGroupObject(SAX_KoCh2Link))
// Betriebsstunden
#define KoSAX_Ch2Hours                            (knx.getGroupObject(SAX_KoCh2Hours))
// Schaltspiele
#define KoSAX_Ch2Cycles                           (knx.getGroupObject(SAX_KoCh2Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch2CounterReset                     (knx.getGroupObject(SAX_KoCh2CounterReset))
// Wartung fällig
#define KoSAX_Ch2Maintenance                      (knx.getGroupObject(SAX_KoCh2Maintenance))
// Laststatus
#define KoSAX_Ch2Load                             (knx.getGroupObject(SAX_KoCh2Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch2Under                            (knx.getGroupObject(SAX_KoCh2Under))
// Überstrom
#define KoSAX_Ch2Over                             (knx.getGroupObject(SAX_KoCh2Over))
// Neustart
#define KoSAX_Ch2Restart                          (knx.getGroupObject(SAX_KoCh2Restart))
// Neustart läuft
#define KoSAX_Ch2Restarting                       (knx.getGroupObject(SAX_KoCh2Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch2WinOpen                          (knx.getGroupObject(SAX_KoCh2WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch2WinTilt                          (knx.getGroupObject(SAX_KoCh2WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch2WinLock                          (knx.getGroupObject(SAX_KoCh2WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch2WinActive                        (knx.getGroupObject(SAX_KoCh2WinActive))
// Wirkleistung L1
#define KoSAX_Ch2PowerL1                          (knx.getGroupObject(SAX_KoCh2PowerL1))
// Wirkleistung L2
#define KoSAX_Ch2PowerL2                          (knx.getGroupObject(SAX_KoCh2PowerL2))
// Wirkleistung L3
#define KoSAX_Ch2PowerL3                          (knx.getGroupObject(SAX_KoCh2PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch2PowerSum                         (knx.getGroupObject(SAX_KoCh2PowerSum))
// Strom L1
#define KoSAX_Ch2CurrentL1                        (knx.getGroupObject(SAX_KoCh2CurrentL1))
// Strom L2
#define KoSAX_Ch2CurrentL2                        (knx.getGroupObject(SAX_KoCh2CurrentL2))
// Strom L3
#define KoSAX_Ch2CurrentL3                        (knx.getGroupObject(SAX_KoCh2CurrentL3))
// Strom gesamt
#define KoSAX_Ch2CurrentSum                       (knx.getGroupObject(SAX_KoCh2CurrentSum))
// Spannung L1
#define KoSAX_Ch2VoltageL1                        (knx.getGroupObject(SAX_KoCh2VoltageL1))
// Spannung L2
#define KoSAX_Ch2VoltageL2                        (knx.getGroupObject(SAX_KoCh2VoltageL2))
// Spannung L3
#define KoSAX_Ch2VoltageL3                        (knx.getGroupObject(SAX_KoCh2VoltageL3))
// Auf/Ab
#define KoSAX_Ch3UpDown                           (knx.getGroupObject(SAX_KoCh3UpDown))
// Stopp/Lamelle
#define KoSAX_Ch3StopStep                         (knx.getGroupObject(SAX_KoCh3StopStep))
// Position Höhe
#define KoSAX_Ch3Position                         (knx.getGroupObject(SAX_KoCh3Position))
// Position Lamelle
#define KoSAX_Ch3SlatPosition                     (knx.getGroupObject(SAX_KoCh3SlatPosition))
// Status Höhe
#define KoSAX_Ch3PositionStatus                   (knx.getGroupObject(SAX_KoCh3PositionStatus))
// Status Lamelle
#define KoSAX_Ch3SlatStatus                       (knx.getGroupObject(SAX_KoCh3SlatStatus))
// Status Fahrt
#define KoSAX_Ch3Moving                           (knx.getGroupObject(SAX_KoCh3Moving))
// Status obere Endlage
#define KoSAX_Ch3TopEnd                           (knx.getGroupObject(SAX_KoCh3TopEnd))
// Status untere Endlage
#define KoSAX_Ch3BottomEnd                        (knx.getGroupObject(SAX_KoCh3BottomEnd))
// Sperre
#define KoSAX_Ch3Lock                             (knx.getGroupObject(SAX_KoCh3Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch3Learn                            (knx.getGroupObject(SAX_KoCh3Learn))
// Ist-Temperatur
#define KoSAX_Ch3Actual                           (knx.getGroupObject(SAX_KoCh3Actual))
// Sollwert
#define KoSAX_Ch3Setpoint                         (knx.getGroupObject(SAX_KoCh3Setpoint))
// Status Sollwert
#define KoSAX_Ch3SetpointStatus                   (knx.getGroupObject(SAX_KoCh3SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch3HeatCool                         (knx.getGroupObject(SAX_KoCh3HeatCool))
// Status Stellgröße
#define KoSAX_Ch3Output                           (knx.getGroupObject(SAX_KoCh3Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch3Fault                            (knx.getGroupObject(SAX_KoCh3Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch3PhaseFault                       (knx.getGroupObject(SAX_KoCh3PhaseFault))
// Zwangsführung
#define KoSAX_Ch3Force                            (knx.getGroupObject(SAX_KoCh3Force))
// Verknüpfung
#define KoSAX_Ch3Link                             (knx.getGroupObject(SAX_KoCh3Link))
// Betriebsstunden
#define KoSAX_Ch3Hours                            (knx.getGroupObject(SAX_KoCh3Hours))
// Schaltspiele
#define KoSAX_Ch3Cycles                           (knx.getGroupObject(SAX_KoCh3Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch3CounterReset                     (knx.getGroupObject(SAX_KoCh3CounterReset))
// Wartung fällig
#define KoSAX_Ch3Maintenance                      (knx.getGroupObject(SAX_KoCh3Maintenance))
// Laststatus
#define KoSAX_Ch3Load                             (knx.getGroupObject(SAX_KoCh3Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch3Under                            (knx.getGroupObject(SAX_KoCh3Under))
// Überstrom
#define KoSAX_Ch3Over                             (knx.getGroupObject(SAX_KoCh3Over))
// Neustart
#define KoSAX_Ch3Restart                          (knx.getGroupObject(SAX_KoCh3Restart))
// Neustart läuft
#define KoSAX_Ch3Restarting                       (knx.getGroupObject(SAX_KoCh3Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch3WinOpen                          (knx.getGroupObject(SAX_KoCh3WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch3WinTilt                          (knx.getGroupObject(SAX_KoCh3WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch3WinLock                          (knx.getGroupObject(SAX_KoCh3WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch3WinActive                        (knx.getGroupObject(SAX_KoCh3WinActive))
// Wirkleistung L1
#define KoSAX_Ch3PowerL1                          (knx.getGroupObject(SAX_KoCh3PowerL1))
// Wirkleistung L2
#define KoSAX_Ch3PowerL2                          (knx.getGroupObject(SAX_KoCh3PowerL2))
// Wirkleistung L3
#define KoSAX_Ch3PowerL3                          (knx.getGroupObject(SAX_KoCh3PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch3PowerSum                         (knx.getGroupObject(SAX_KoCh3PowerSum))
// Strom L1
#define KoSAX_Ch3CurrentL1                        (knx.getGroupObject(SAX_KoCh3CurrentL1))
// Strom L2
#define KoSAX_Ch3CurrentL2                        (knx.getGroupObject(SAX_KoCh3CurrentL2))
// Strom L3
#define KoSAX_Ch3CurrentL3                        (knx.getGroupObject(SAX_KoCh3CurrentL3))
// Strom gesamt
#define KoSAX_Ch3CurrentSum                       (knx.getGroupObject(SAX_KoCh3CurrentSum))
// Spannung L1
#define KoSAX_Ch3VoltageL1                        (knx.getGroupObject(SAX_KoCh3VoltageL1))
// Spannung L2
#define KoSAX_Ch3VoltageL2                        (knx.getGroupObject(SAX_KoCh3VoltageL2))
// Spannung L3
#define KoSAX_Ch3VoltageL3                        (knx.getGroupObject(SAX_KoCh3VoltageL3))
// Auf/Ab
#define KoSAX_Ch4UpDown                           (knx.getGroupObject(SAX_KoCh4UpDown))
// Stopp/Lamelle
#define KoSAX_Ch4StopStep                         (knx.getGroupObject(SAX_KoCh4StopStep))
// Position Höhe
#define KoSAX_Ch4Position                         (knx.getGroupObject(SAX_KoCh4Position))
// Position Lamelle
#define KoSAX_Ch4SlatPosition                     (knx.getGroupObject(SAX_KoCh4SlatPosition))
// Status Höhe
#define KoSAX_Ch4PositionStatus                   (knx.getGroupObject(SAX_KoCh4PositionStatus))
// Status Lamelle
#define KoSAX_Ch4SlatStatus                       (knx.getGroupObject(SAX_KoCh4SlatStatus))
// Status Fahrt
#define KoSAX_Ch4Moving                           (knx.getGroupObject(SAX_KoCh4Moving))
// Status obere Endlage
#define KoSAX_Ch4TopEnd                           (knx.getGroupObject(SAX_KoCh4TopEnd))
// Status untere Endlage
#define KoSAX_Ch4BottomEnd                        (knx.getGroupObject(SAX_KoCh4BottomEnd))
// Sperre
#define KoSAX_Ch4Lock                             (knx.getGroupObject(SAX_KoCh4Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch4Learn                            (knx.getGroupObject(SAX_KoCh4Learn))
// Ist-Temperatur
#define KoSAX_Ch4Actual                           (knx.getGroupObject(SAX_KoCh4Actual))
// Sollwert
#define KoSAX_Ch4Setpoint                         (knx.getGroupObject(SAX_KoCh4Setpoint))
// Status Sollwert
#define KoSAX_Ch4SetpointStatus                   (knx.getGroupObject(SAX_KoCh4SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch4HeatCool                         (knx.getGroupObject(SAX_KoCh4HeatCool))
// Status Stellgröße
#define KoSAX_Ch4Output                           (knx.getGroupObject(SAX_KoCh4Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch4Fault                            (knx.getGroupObject(SAX_KoCh4Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch4PhaseFault                       (knx.getGroupObject(SAX_KoCh4PhaseFault))
// Zwangsführung
#define KoSAX_Ch4Force                            (knx.getGroupObject(SAX_KoCh4Force))
// Verknüpfung
#define KoSAX_Ch4Link                             (knx.getGroupObject(SAX_KoCh4Link))
// Betriebsstunden
#define KoSAX_Ch4Hours                            (knx.getGroupObject(SAX_KoCh4Hours))
// Schaltspiele
#define KoSAX_Ch4Cycles                           (knx.getGroupObject(SAX_KoCh4Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch4CounterReset                     (knx.getGroupObject(SAX_KoCh4CounterReset))
// Wartung fällig
#define KoSAX_Ch4Maintenance                      (knx.getGroupObject(SAX_KoCh4Maintenance))
// Laststatus
#define KoSAX_Ch4Load                             (knx.getGroupObject(SAX_KoCh4Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch4Under                            (knx.getGroupObject(SAX_KoCh4Under))
// Überstrom
#define KoSAX_Ch4Over                             (knx.getGroupObject(SAX_KoCh4Over))
// Neustart
#define KoSAX_Ch4Restart                          (knx.getGroupObject(SAX_KoCh4Restart))
// Neustart läuft
#define KoSAX_Ch4Restarting                       (knx.getGroupObject(SAX_KoCh4Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch4WinOpen                          (knx.getGroupObject(SAX_KoCh4WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch4WinTilt                          (knx.getGroupObject(SAX_KoCh4WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch4WinLock                          (knx.getGroupObject(SAX_KoCh4WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch4WinActive                        (knx.getGroupObject(SAX_KoCh4WinActive))
// Wirkleistung L1
#define KoSAX_Ch4PowerL1                          (knx.getGroupObject(SAX_KoCh4PowerL1))
// Wirkleistung L2
#define KoSAX_Ch4PowerL2                          (knx.getGroupObject(SAX_KoCh4PowerL2))
// Wirkleistung L3
#define KoSAX_Ch4PowerL3                          (knx.getGroupObject(SAX_KoCh4PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch4PowerSum                         (knx.getGroupObject(SAX_KoCh4PowerSum))
// Strom L1
#define KoSAX_Ch4CurrentL1                        (knx.getGroupObject(SAX_KoCh4CurrentL1))
// Strom L2
#define KoSAX_Ch4CurrentL2                        (knx.getGroupObject(SAX_KoCh4CurrentL2))
// Strom L3
#define KoSAX_Ch4CurrentL3                        (knx.getGroupObject(SAX_KoCh4CurrentL3))
// Strom gesamt
#define KoSAX_Ch4CurrentSum                       (knx.getGroupObject(SAX_KoCh4CurrentSum))
// Spannung L1
#define KoSAX_Ch4VoltageL1                        (knx.getGroupObject(SAX_KoCh4VoltageL1))
// Spannung L2
#define KoSAX_Ch4VoltageL2                        (knx.getGroupObject(SAX_KoCh4VoltageL2))
// Spannung L3
#define KoSAX_Ch4VoltageL3                        (knx.getGroupObject(SAX_KoCh4VoltageL3))
// Auf/Ab
#define KoSAX_Ch5UpDown                           (knx.getGroupObject(SAX_KoCh5UpDown))
// Stopp/Lamelle
#define KoSAX_Ch5StopStep                         (knx.getGroupObject(SAX_KoCh5StopStep))
// Position Höhe
#define KoSAX_Ch5Position                         (knx.getGroupObject(SAX_KoCh5Position))
// Position Lamelle
#define KoSAX_Ch5SlatPosition                     (knx.getGroupObject(SAX_KoCh5SlatPosition))
// Status Höhe
#define KoSAX_Ch5PositionStatus                   (knx.getGroupObject(SAX_KoCh5PositionStatus))
// Status Lamelle
#define KoSAX_Ch5SlatStatus                       (knx.getGroupObject(SAX_KoCh5SlatStatus))
// Status Fahrt
#define KoSAX_Ch5Moving                           (knx.getGroupObject(SAX_KoCh5Moving))
// Status obere Endlage
#define KoSAX_Ch5TopEnd                           (knx.getGroupObject(SAX_KoCh5TopEnd))
// Status untere Endlage
#define KoSAX_Ch5BottomEnd                        (knx.getGroupObject(SAX_KoCh5BottomEnd))
// Sperre
#define KoSAX_Ch5Lock                             (knx.getGroupObject(SAX_KoCh5Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch5Learn                            (knx.getGroupObject(SAX_KoCh5Learn))
// Ist-Temperatur
#define KoSAX_Ch5Actual                           (knx.getGroupObject(SAX_KoCh5Actual))
// Sollwert
#define KoSAX_Ch5Setpoint                         (knx.getGroupObject(SAX_KoCh5Setpoint))
// Status Sollwert
#define KoSAX_Ch5SetpointStatus                   (knx.getGroupObject(SAX_KoCh5SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch5HeatCool                         (knx.getGroupObject(SAX_KoCh5HeatCool))
// Status Stellgröße
#define KoSAX_Ch5Output                           (knx.getGroupObject(SAX_KoCh5Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch5Fault                            (knx.getGroupObject(SAX_KoCh5Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch5PhaseFault                       (knx.getGroupObject(SAX_KoCh5PhaseFault))
// Zwangsführung
#define KoSAX_Ch5Force                            (knx.getGroupObject(SAX_KoCh5Force))
// Verknüpfung
#define KoSAX_Ch5Link                             (knx.getGroupObject(SAX_KoCh5Link))
// Betriebsstunden
#define KoSAX_Ch5Hours                            (knx.getGroupObject(SAX_KoCh5Hours))
// Schaltspiele
#define KoSAX_Ch5Cycles                           (knx.getGroupObject(SAX_KoCh5Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch5CounterReset                     (knx.getGroupObject(SAX_KoCh5CounterReset))
// Wartung fällig
#define KoSAX_Ch5Maintenance                      (knx.getGroupObject(SAX_KoCh5Maintenance))
// Laststatus
#define KoSAX_Ch5Load                             (knx.getGroupObject(SAX_KoCh5Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch5Under                            (knx.getGroupObject(SAX_KoCh5Under))
// Überstrom
#define KoSAX_Ch5Over                             (knx.getGroupObject(SAX_KoCh5Over))
// Neustart
#define KoSAX_Ch5Restart                          (knx.getGroupObject(SAX_KoCh5Restart))
// Neustart läuft
#define KoSAX_Ch5Restarting                       (knx.getGroupObject(SAX_KoCh5Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch5WinOpen                          (knx.getGroupObject(SAX_KoCh5WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch5WinTilt                          (knx.getGroupObject(SAX_KoCh5WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch5WinLock                          (knx.getGroupObject(SAX_KoCh5WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch5WinActive                        (knx.getGroupObject(SAX_KoCh5WinActive))
// Wirkleistung L1
#define KoSAX_Ch5PowerL1                          (knx.getGroupObject(SAX_KoCh5PowerL1))
// Wirkleistung L2
#define KoSAX_Ch5PowerL2                          (knx.getGroupObject(SAX_KoCh5PowerL2))
// Wirkleistung L3
#define KoSAX_Ch5PowerL3                          (knx.getGroupObject(SAX_KoCh5PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch5PowerSum                         (knx.getGroupObject(SAX_KoCh5PowerSum))
// Strom L1
#define KoSAX_Ch5CurrentL1                        (knx.getGroupObject(SAX_KoCh5CurrentL1))
// Strom L2
#define KoSAX_Ch5CurrentL2                        (knx.getGroupObject(SAX_KoCh5CurrentL2))
// Strom L3
#define KoSAX_Ch5CurrentL3                        (knx.getGroupObject(SAX_KoCh5CurrentL3))
// Strom gesamt
#define KoSAX_Ch5CurrentSum                       (knx.getGroupObject(SAX_KoCh5CurrentSum))
// Spannung L1
#define KoSAX_Ch5VoltageL1                        (knx.getGroupObject(SAX_KoCh5VoltageL1))
// Spannung L2
#define KoSAX_Ch5VoltageL2                        (knx.getGroupObject(SAX_KoCh5VoltageL2))
// Spannung L3
#define KoSAX_Ch5VoltageL3                        (knx.getGroupObject(SAX_KoCh5VoltageL3))
// Auf/Ab
#define KoSAX_Ch6UpDown                           (knx.getGroupObject(SAX_KoCh6UpDown))
// Stopp/Lamelle
#define KoSAX_Ch6StopStep                         (knx.getGroupObject(SAX_KoCh6StopStep))
// Position Höhe
#define KoSAX_Ch6Position                         (knx.getGroupObject(SAX_KoCh6Position))
// Position Lamelle
#define KoSAX_Ch6SlatPosition                     (knx.getGroupObject(SAX_KoCh6SlatPosition))
// Status Höhe
#define KoSAX_Ch6PositionStatus                   (knx.getGroupObject(SAX_KoCh6PositionStatus))
// Status Lamelle
#define KoSAX_Ch6SlatStatus                       (knx.getGroupObject(SAX_KoCh6SlatStatus))
// Status Fahrt
#define KoSAX_Ch6Moving                           (knx.getGroupObject(SAX_KoCh6Moving))
// Status obere Endlage
#define KoSAX_Ch6TopEnd                           (knx.getGroupObject(SAX_KoCh6TopEnd))
// Status untere Endlage
#define KoSAX_Ch6BottomEnd                        (knx.getGroupObject(SAX_KoCh6BottomEnd))
// Sperre
#define KoSAX_Ch6Lock                             (knx.getGroupObject(SAX_KoCh6Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch6Learn                            (knx.getGroupObject(SAX_KoCh6Learn))
// Ist-Temperatur
#define KoSAX_Ch6Actual                           (knx.getGroupObject(SAX_KoCh6Actual))
// Sollwert
#define KoSAX_Ch6Setpoint                         (knx.getGroupObject(SAX_KoCh6Setpoint))
// Status Sollwert
#define KoSAX_Ch6SetpointStatus                   (knx.getGroupObject(SAX_KoCh6SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch6HeatCool                         (knx.getGroupObject(SAX_KoCh6HeatCool))
// Status Stellgröße
#define KoSAX_Ch6Output                           (knx.getGroupObject(SAX_KoCh6Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch6Fault                            (knx.getGroupObject(SAX_KoCh6Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch6PhaseFault                       (knx.getGroupObject(SAX_KoCh6PhaseFault))
// Zwangsführung
#define KoSAX_Ch6Force                            (knx.getGroupObject(SAX_KoCh6Force))
// Verknüpfung
#define KoSAX_Ch6Link                             (knx.getGroupObject(SAX_KoCh6Link))
// Betriebsstunden
#define KoSAX_Ch6Hours                            (knx.getGroupObject(SAX_KoCh6Hours))
// Schaltspiele
#define KoSAX_Ch6Cycles                           (knx.getGroupObject(SAX_KoCh6Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch6CounterReset                     (knx.getGroupObject(SAX_KoCh6CounterReset))
// Wartung fällig
#define KoSAX_Ch6Maintenance                      (knx.getGroupObject(SAX_KoCh6Maintenance))
// Laststatus
#define KoSAX_Ch6Load                             (knx.getGroupObject(SAX_KoCh6Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch6Under                            (knx.getGroupObject(SAX_KoCh6Under))
// Überstrom
#define KoSAX_Ch6Over                             (knx.getGroupObject(SAX_KoCh6Over))
// Neustart
#define KoSAX_Ch6Restart                          (knx.getGroupObject(SAX_KoCh6Restart))
// Neustart läuft
#define KoSAX_Ch6Restarting                       (knx.getGroupObject(SAX_KoCh6Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch6WinOpen                          (knx.getGroupObject(SAX_KoCh6WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch6WinTilt                          (knx.getGroupObject(SAX_KoCh6WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch6WinLock                          (knx.getGroupObject(SAX_KoCh6WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch6WinActive                        (knx.getGroupObject(SAX_KoCh6WinActive))
// Wirkleistung L1
#define KoSAX_Ch6PowerL1                          (knx.getGroupObject(SAX_KoCh6PowerL1))
// Wirkleistung L2
#define KoSAX_Ch6PowerL2                          (knx.getGroupObject(SAX_KoCh6PowerL2))
// Wirkleistung L3
#define KoSAX_Ch6PowerL3                          (knx.getGroupObject(SAX_KoCh6PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch6PowerSum                         (knx.getGroupObject(SAX_KoCh6PowerSum))
// Strom L1
#define KoSAX_Ch6CurrentL1                        (knx.getGroupObject(SAX_KoCh6CurrentL1))
// Strom L2
#define KoSAX_Ch6CurrentL2                        (knx.getGroupObject(SAX_KoCh6CurrentL2))
// Strom L3
#define KoSAX_Ch6CurrentL3                        (knx.getGroupObject(SAX_KoCh6CurrentL3))
// Strom gesamt
#define KoSAX_Ch6CurrentSum                       (knx.getGroupObject(SAX_KoCh6CurrentSum))
// Spannung L1
#define KoSAX_Ch6VoltageL1                        (knx.getGroupObject(SAX_KoCh6VoltageL1))
// Spannung L2
#define KoSAX_Ch6VoltageL2                        (knx.getGroupObject(SAX_KoCh6VoltageL2))
// Spannung L3
#define KoSAX_Ch6VoltageL3                        (knx.getGroupObject(SAX_KoCh6VoltageL3))
// Auf/Ab
#define KoSAX_Ch7UpDown                           (knx.getGroupObject(SAX_KoCh7UpDown))
// Stopp/Lamelle
#define KoSAX_Ch7StopStep                         (knx.getGroupObject(SAX_KoCh7StopStep))
// Position Höhe
#define KoSAX_Ch7Position                         (knx.getGroupObject(SAX_KoCh7Position))
// Position Lamelle
#define KoSAX_Ch7SlatPosition                     (knx.getGroupObject(SAX_KoCh7SlatPosition))
// Status Höhe
#define KoSAX_Ch7PositionStatus                   (knx.getGroupObject(SAX_KoCh7PositionStatus))
// Status Lamelle
#define KoSAX_Ch7SlatStatus                       (knx.getGroupObject(SAX_KoCh7SlatStatus))
// Status Fahrt
#define KoSAX_Ch7Moving                           (knx.getGroupObject(SAX_KoCh7Moving))
// Status obere Endlage
#define KoSAX_Ch7TopEnd                           (knx.getGroupObject(SAX_KoCh7TopEnd))
// Status untere Endlage
#define KoSAX_Ch7BottomEnd                        (knx.getGroupObject(SAX_KoCh7BottomEnd))
// Sperre
#define KoSAX_Ch7Lock                             (knx.getGroupObject(SAX_KoCh7Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch7Learn                            (knx.getGroupObject(SAX_KoCh7Learn))
// Ist-Temperatur
#define KoSAX_Ch7Actual                           (knx.getGroupObject(SAX_KoCh7Actual))
// Sollwert
#define KoSAX_Ch7Setpoint                         (knx.getGroupObject(SAX_KoCh7Setpoint))
// Status Sollwert
#define KoSAX_Ch7SetpointStatus                   (knx.getGroupObject(SAX_KoCh7SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch7HeatCool                         (knx.getGroupObject(SAX_KoCh7HeatCool))
// Status Stellgröße
#define KoSAX_Ch7Output                           (knx.getGroupObject(SAX_KoCh7Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch7Fault                            (knx.getGroupObject(SAX_KoCh7Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch7PhaseFault                       (knx.getGroupObject(SAX_KoCh7PhaseFault))
// Zwangsführung
#define KoSAX_Ch7Force                            (knx.getGroupObject(SAX_KoCh7Force))
// Verknüpfung
#define KoSAX_Ch7Link                             (knx.getGroupObject(SAX_KoCh7Link))
// Betriebsstunden
#define KoSAX_Ch7Hours                            (knx.getGroupObject(SAX_KoCh7Hours))
// Schaltspiele
#define KoSAX_Ch7Cycles                           (knx.getGroupObject(SAX_KoCh7Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch7CounterReset                     (knx.getGroupObject(SAX_KoCh7CounterReset))
// Wartung fällig
#define KoSAX_Ch7Maintenance                      (knx.getGroupObject(SAX_KoCh7Maintenance))
// Laststatus
#define KoSAX_Ch7Load                             (knx.getGroupObject(SAX_KoCh7Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch7Under                            (knx.getGroupObject(SAX_KoCh7Under))
// Überstrom
#define KoSAX_Ch7Over                             (knx.getGroupObject(SAX_KoCh7Over))
// Neustart
#define KoSAX_Ch7Restart                          (knx.getGroupObject(SAX_KoCh7Restart))
// Neustart läuft
#define KoSAX_Ch7Restarting                       (knx.getGroupObject(SAX_KoCh7Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch7WinOpen                          (knx.getGroupObject(SAX_KoCh7WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch7WinTilt                          (knx.getGroupObject(SAX_KoCh7WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch7WinLock                          (knx.getGroupObject(SAX_KoCh7WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch7WinActive                        (knx.getGroupObject(SAX_KoCh7WinActive))
// Wirkleistung L1
#define KoSAX_Ch7PowerL1                          (knx.getGroupObject(SAX_KoCh7PowerL1))
// Wirkleistung L2
#define KoSAX_Ch7PowerL2                          (knx.getGroupObject(SAX_KoCh7PowerL2))
// Wirkleistung L3
#define KoSAX_Ch7PowerL3                          (knx.getGroupObject(SAX_KoCh7PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch7PowerSum                         (knx.getGroupObject(SAX_KoCh7PowerSum))
// Strom L1
#define KoSAX_Ch7CurrentL1                        (knx.getGroupObject(SAX_KoCh7CurrentL1))
// Strom L2
#define KoSAX_Ch7CurrentL2                        (knx.getGroupObject(SAX_KoCh7CurrentL2))
// Strom L3
#define KoSAX_Ch7CurrentL3                        (knx.getGroupObject(SAX_KoCh7CurrentL3))
// Strom gesamt
#define KoSAX_Ch7CurrentSum                       (knx.getGroupObject(SAX_KoCh7CurrentSum))
// Spannung L1
#define KoSAX_Ch7VoltageL1                        (knx.getGroupObject(SAX_KoCh7VoltageL1))
// Spannung L2
#define KoSAX_Ch7VoltageL2                        (knx.getGroupObject(SAX_KoCh7VoltageL2))
// Spannung L3
#define KoSAX_Ch7VoltageL3                        (knx.getGroupObject(SAX_KoCh7VoltageL3))
// Auf/Ab
#define KoSAX_Ch8UpDown                           (knx.getGroupObject(SAX_KoCh8UpDown))
// Stopp/Lamelle
#define KoSAX_Ch8StopStep                         (knx.getGroupObject(SAX_KoCh8StopStep))
// Position Höhe
#define KoSAX_Ch8Position                         (knx.getGroupObject(SAX_KoCh8Position))
// Position Lamelle
#define KoSAX_Ch8SlatPosition                     (knx.getGroupObject(SAX_KoCh8SlatPosition))
// Status Höhe
#define KoSAX_Ch8PositionStatus                   (knx.getGroupObject(SAX_KoCh8PositionStatus))
// Status Lamelle
#define KoSAX_Ch8SlatStatus                       (knx.getGroupObject(SAX_KoCh8SlatStatus))
// Status Fahrt
#define KoSAX_Ch8Moving                           (knx.getGroupObject(SAX_KoCh8Moving))
// Status obere Endlage
#define KoSAX_Ch8TopEnd                           (knx.getGroupObject(SAX_KoCh8TopEnd))
// Status untere Endlage
#define KoSAX_Ch8BottomEnd                        (knx.getGroupObject(SAX_KoCh8BottomEnd))
// Sperre
#define KoSAX_Ch8Lock                             (knx.getGroupObject(SAX_KoCh8Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch8Learn                            (knx.getGroupObject(SAX_KoCh8Learn))
// Ist-Temperatur
#define KoSAX_Ch8Actual                           (knx.getGroupObject(SAX_KoCh8Actual))
// Sollwert
#define KoSAX_Ch8Setpoint                         (knx.getGroupObject(SAX_KoCh8Setpoint))
// Status Sollwert
#define KoSAX_Ch8SetpointStatus                   (knx.getGroupObject(SAX_KoCh8SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch8HeatCool                         (knx.getGroupObject(SAX_KoCh8HeatCool))
// Status Stellgröße
#define KoSAX_Ch8Output                           (knx.getGroupObject(SAX_KoCh8Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch8Fault                            (knx.getGroupObject(SAX_KoCh8Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch8PhaseFault                       (knx.getGroupObject(SAX_KoCh8PhaseFault))
// Zwangsführung
#define KoSAX_Ch8Force                            (knx.getGroupObject(SAX_KoCh8Force))
// Verknüpfung
#define KoSAX_Ch8Link                             (knx.getGroupObject(SAX_KoCh8Link))
// Betriebsstunden
#define KoSAX_Ch8Hours                            (knx.getGroupObject(SAX_KoCh8Hours))
// Schaltspiele
#define KoSAX_Ch8Cycles                           (knx.getGroupObject(SAX_KoCh8Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch8CounterReset                     (knx.getGroupObject(SAX_KoCh8CounterReset))
// Wartung fällig
#define KoSAX_Ch8Maintenance                      (knx.getGroupObject(SAX_KoCh8Maintenance))
// Laststatus
#define KoSAX_Ch8Load                             (knx.getGroupObject(SAX_KoCh8Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch8Under                            (knx.getGroupObject(SAX_KoCh8Under))
// Überstrom
#define KoSAX_Ch8Over                             (knx.getGroupObject(SAX_KoCh8Over))
// Neustart
#define KoSAX_Ch8Restart                          (knx.getGroupObject(SAX_KoCh8Restart))
// Neustart läuft
#define KoSAX_Ch8Restarting                       (knx.getGroupObject(SAX_KoCh8Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch8WinOpen                          (knx.getGroupObject(SAX_KoCh8WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch8WinTilt                          (knx.getGroupObject(SAX_KoCh8WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch8WinLock                          (knx.getGroupObject(SAX_KoCh8WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch8WinActive                        (knx.getGroupObject(SAX_KoCh8WinActive))
// Wirkleistung L1
#define KoSAX_Ch8PowerL1                          (knx.getGroupObject(SAX_KoCh8PowerL1))
// Wirkleistung L2
#define KoSAX_Ch8PowerL2                          (knx.getGroupObject(SAX_KoCh8PowerL2))
// Wirkleistung L3
#define KoSAX_Ch8PowerL3                          (knx.getGroupObject(SAX_KoCh8PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch8PowerSum                         (knx.getGroupObject(SAX_KoCh8PowerSum))
// Strom L1
#define KoSAX_Ch8CurrentL1                        (knx.getGroupObject(SAX_KoCh8CurrentL1))
// Strom L2
#define KoSAX_Ch8CurrentL2                        (knx.getGroupObject(SAX_KoCh8CurrentL2))
// Strom L3
#define KoSAX_Ch8CurrentL3                        (knx.getGroupObject(SAX_KoCh8CurrentL3))
// Strom gesamt
#define KoSAX_Ch8CurrentSum                       (knx.getGroupObject(SAX_KoCh8CurrentSum))
// Spannung L1
#define KoSAX_Ch8VoltageL1                        (knx.getGroupObject(SAX_KoCh8VoltageL1))
// Spannung L2
#define KoSAX_Ch8VoltageL2                        (knx.getGroupObject(SAX_KoCh8VoltageL2))
// Spannung L3
#define KoSAX_Ch8VoltageL3                        (knx.getGroupObject(SAX_KoCh8VoltageL3))
// Auf/Ab
#define KoSAX_Ch9UpDown                           (knx.getGroupObject(SAX_KoCh9UpDown))
// Stopp/Lamelle
#define KoSAX_Ch9StopStep                         (knx.getGroupObject(SAX_KoCh9StopStep))
// Position Höhe
#define KoSAX_Ch9Position                         (knx.getGroupObject(SAX_KoCh9Position))
// Position Lamelle
#define KoSAX_Ch9SlatPosition                     (knx.getGroupObject(SAX_KoCh9SlatPosition))
// Status Höhe
#define KoSAX_Ch9PositionStatus                   (knx.getGroupObject(SAX_KoCh9PositionStatus))
// Status Lamelle
#define KoSAX_Ch9SlatStatus                       (knx.getGroupObject(SAX_KoCh9SlatStatus))
// Status Fahrt
#define KoSAX_Ch9Moving                           (knx.getGroupObject(SAX_KoCh9Moving))
// Status obere Endlage
#define KoSAX_Ch9TopEnd                           (knx.getGroupObject(SAX_KoCh9TopEnd))
// Status untere Endlage
#define KoSAX_Ch9BottomEnd                        (knx.getGroupObject(SAX_KoCh9BottomEnd))
// Sperre
#define KoSAX_Ch9Lock                             (knx.getGroupObject(SAX_KoCh9Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch9Learn                            (knx.getGroupObject(SAX_KoCh9Learn))
// Ist-Temperatur
#define KoSAX_Ch9Actual                           (knx.getGroupObject(SAX_KoCh9Actual))
// Sollwert
#define KoSAX_Ch9Setpoint                         (knx.getGroupObject(SAX_KoCh9Setpoint))
// Status Sollwert
#define KoSAX_Ch9SetpointStatus                   (knx.getGroupObject(SAX_KoCh9SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch9HeatCool                         (knx.getGroupObject(SAX_KoCh9HeatCool))
// Status Stellgröße
#define KoSAX_Ch9Output                           (knx.getGroupObject(SAX_KoCh9Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch9Fault                            (knx.getGroupObject(SAX_KoCh9Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch9PhaseFault                       (knx.getGroupObject(SAX_KoCh9PhaseFault))
// Zwangsführung
#define KoSAX_Ch9Force                            (knx.getGroupObject(SAX_KoCh9Force))
// Verknüpfung
#define KoSAX_Ch9Link                             (knx.getGroupObject(SAX_KoCh9Link))
// Betriebsstunden
#define KoSAX_Ch9Hours                            (knx.getGroupObject(SAX_KoCh9Hours))
// Schaltspiele
#define KoSAX_Ch9Cycles                           (knx.getGroupObject(SAX_KoCh9Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch9CounterReset                     (knx.getGroupObject(SAX_KoCh9CounterReset))
// Wartung fällig
#define KoSAX_Ch9Maintenance                      (knx.getGroupObject(SAX_KoCh9Maintenance))
// Laststatus
#define KoSAX_Ch9Load                             (knx.getGroupObject(SAX_KoCh9Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch9Under                            (knx.getGroupObject(SAX_KoCh9Under))
// Überstrom
#define KoSAX_Ch9Over                             (knx.getGroupObject(SAX_KoCh9Over))
// Neustart
#define KoSAX_Ch9Restart                          (knx.getGroupObject(SAX_KoCh9Restart))
// Neustart läuft
#define KoSAX_Ch9Restarting                       (knx.getGroupObject(SAX_KoCh9Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch9WinOpen                          (knx.getGroupObject(SAX_KoCh9WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch9WinTilt                          (knx.getGroupObject(SAX_KoCh9WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch9WinLock                          (knx.getGroupObject(SAX_KoCh9WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch9WinActive                        (knx.getGroupObject(SAX_KoCh9WinActive))
// Wirkleistung L1
#define KoSAX_Ch9PowerL1                          (knx.getGroupObject(SAX_KoCh9PowerL1))
// Wirkleistung L2
#define KoSAX_Ch9PowerL2                          (knx.getGroupObject(SAX_KoCh9PowerL2))
// Wirkleistung L3
#define KoSAX_Ch9PowerL3                          (knx.getGroupObject(SAX_KoCh9PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch9PowerSum                         (knx.getGroupObject(SAX_KoCh9PowerSum))
// Strom L1
#define KoSAX_Ch9CurrentL1                        (knx.getGroupObject(SAX_KoCh9CurrentL1))
// Strom L2
#define KoSAX_Ch9CurrentL2                        (knx.getGroupObject(SAX_KoCh9CurrentL2))
// Strom L3
#define KoSAX_Ch9CurrentL3                        (knx.getGroupObject(SAX_KoCh9CurrentL3))
// Strom gesamt
#define KoSAX_Ch9CurrentSum                       (knx.getGroupObject(SAX_KoCh9CurrentSum))
// Spannung L1
#define KoSAX_Ch9VoltageL1                        (knx.getGroupObject(SAX_KoCh9VoltageL1))
// Spannung L2
#define KoSAX_Ch9VoltageL2                        (knx.getGroupObject(SAX_KoCh9VoltageL2))
// Spannung L3
#define KoSAX_Ch9VoltageL3                        (knx.getGroupObject(SAX_KoCh9VoltageL3))
// Auf/Ab
#define KoSAX_Ch10UpDown                          (knx.getGroupObject(SAX_KoCh10UpDown))
// Stopp/Lamelle
#define KoSAX_Ch10StopStep                        (knx.getGroupObject(SAX_KoCh10StopStep))
// Position Höhe
#define KoSAX_Ch10Position                        (knx.getGroupObject(SAX_KoCh10Position))
// Position Lamelle
#define KoSAX_Ch10SlatPosition                    (knx.getGroupObject(SAX_KoCh10SlatPosition))
// Status Höhe
#define KoSAX_Ch10PositionStatus                  (knx.getGroupObject(SAX_KoCh10PositionStatus))
// Status Lamelle
#define KoSAX_Ch10SlatStatus                      (knx.getGroupObject(SAX_KoCh10SlatStatus))
// Status Fahrt
#define KoSAX_Ch10Moving                          (knx.getGroupObject(SAX_KoCh10Moving))
// Status obere Endlage
#define KoSAX_Ch10TopEnd                          (knx.getGroupObject(SAX_KoCh10TopEnd))
// Status untere Endlage
#define KoSAX_Ch10BottomEnd                       (knx.getGroupObject(SAX_KoCh10BottomEnd))
// Sperre
#define KoSAX_Ch10Lock                            (knx.getGroupObject(SAX_KoCh10Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch10Learn                           (knx.getGroupObject(SAX_KoCh10Learn))
// Ist-Temperatur
#define KoSAX_Ch10Actual                          (knx.getGroupObject(SAX_KoCh10Actual))
// Sollwert
#define KoSAX_Ch10Setpoint                        (knx.getGroupObject(SAX_KoCh10Setpoint))
// Status Sollwert
#define KoSAX_Ch10SetpointStatus                  (knx.getGroupObject(SAX_KoCh10SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch10HeatCool                        (knx.getGroupObject(SAX_KoCh10HeatCool))
// Status Stellgröße
#define KoSAX_Ch10Output                          (knx.getGroupObject(SAX_KoCh10Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch10Fault                           (knx.getGroupObject(SAX_KoCh10Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch10PhaseFault                      (knx.getGroupObject(SAX_KoCh10PhaseFault))
// Zwangsführung
#define KoSAX_Ch10Force                           (knx.getGroupObject(SAX_KoCh10Force))
// Verknüpfung
#define KoSAX_Ch10Link                            (knx.getGroupObject(SAX_KoCh10Link))
// Betriebsstunden
#define KoSAX_Ch10Hours                           (knx.getGroupObject(SAX_KoCh10Hours))
// Schaltspiele
#define KoSAX_Ch10Cycles                          (knx.getGroupObject(SAX_KoCh10Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch10CounterReset                    (knx.getGroupObject(SAX_KoCh10CounterReset))
// Wartung fällig
#define KoSAX_Ch10Maintenance                     (knx.getGroupObject(SAX_KoCh10Maintenance))
// Laststatus
#define KoSAX_Ch10Load                            (knx.getGroupObject(SAX_KoCh10Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch10Under                           (knx.getGroupObject(SAX_KoCh10Under))
// Überstrom
#define KoSAX_Ch10Over                            (knx.getGroupObject(SAX_KoCh10Over))
// Neustart
#define KoSAX_Ch10Restart                         (knx.getGroupObject(SAX_KoCh10Restart))
// Neustart läuft
#define KoSAX_Ch10Restarting                      (knx.getGroupObject(SAX_KoCh10Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch10WinOpen                         (knx.getGroupObject(SAX_KoCh10WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch10WinTilt                         (knx.getGroupObject(SAX_KoCh10WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch10WinLock                         (knx.getGroupObject(SAX_KoCh10WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch10WinActive                       (knx.getGroupObject(SAX_KoCh10WinActive))
// Wirkleistung L1
#define KoSAX_Ch10PowerL1                         (knx.getGroupObject(SAX_KoCh10PowerL1))
// Wirkleistung L2
#define KoSAX_Ch10PowerL2                         (knx.getGroupObject(SAX_KoCh10PowerL2))
// Wirkleistung L3
#define KoSAX_Ch10PowerL3                         (knx.getGroupObject(SAX_KoCh10PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch10PowerSum                        (knx.getGroupObject(SAX_KoCh10PowerSum))
// Strom L1
#define KoSAX_Ch10CurrentL1                       (knx.getGroupObject(SAX_KoCh10CurrentL1))
// Strom L2
#define KoSAX_Ch10CurrentL2                       (knx.getGroupObject(SAX_KoCh10CurrentL2))
// Strom L3
#define KoSAX_Ch10CurrentL3                       (knx.getGroupObject(SAX_KoCh10CurrentL3))
// Strom gesamt
#define KoSAX_Ch10CurrentSum                      (knx.getGroupObject(SAX_KoCh10CurrentSum))
// Spannung L1
#define KoSAX_Ch10VoltageL1                       (knx.getGroupObject(SAX_KoCh10VoltageL1))
// Spannung L2
#define KoSAX_Ch10VoltageL2                       (knx.getGroupObject(SAX_KoCh10VoltageL2))
// Spannung L3
#define KoSAX_Ch10VoltageL3                       (knx.getGroupObject(SAX_KoCh10VoltageL3))
// Auf/Ab
#define KoSAX_Ch11UpDown                          (knx.getGroupObject(SAX_KoCh11UpDown))
// Stopp/Lamelle
#define KoSAX_Ch11StopStep                        (knx.getGroupObject(SAX_KoCh11StopStep))
// Position Höhe
#define KoSAX_Ch11Position                        (knx.getGroupObject(SAX_KoCh11Position))
// Position Lamelle
#define KoSAX_Ch11SlatPosition                    (knx.getGroupObject(SAX_KoCh11SlatPosition))
// Status Höhe
#define KoSAX_Ch11PositionStatus                  (knx.getGroupObject(SAX_KoCh11PositionStatus))
// Status Lamelle
#define KoSAX_Ch11SlatStatus                      (knx.getGroupObject(SAX_KoCh11SlatStatus))
// Status Fahrt
#define KoSAX_Ch11Moving                          (knx.getGroupObject(SAX_KoCh11Moving))
// Status obere Endlage
#define KoSAX_Ch11TopEnd                          (knx.getGroupObject(SAX_KoCh11TopEnd))
// Status untere Endlage
#define KoSAX_Ch11BottomEnd                       (knx.getGroupObject(SAX_KoCh11BottomEnd))
// Sperre
#define KoSAX_Ch11Lock                            (knx.getGroupObject(SAX_KoCh11Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch11Learn                           (knx.getGroupObject(SAX_KoCh11Learn))
// Ist-Temperatur
#define KoSAX_Ch11Actual                          (knx.getGroupObject(SAX_KoCh11Actual))
// Sollwert
#define KoSAX_Ch11Setpoint                        (knx.getGroupObject(SAX_KoCh11Setpoint))
// Status Sollwert
#define KoSAX_Ch11SetpointStatus                  (knx.getGroupObject(SAX_KoCh11SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch11HeatCool                        (knx.getGroupObject(SAX_KoCh11HeatCool))
// Status Stellgröße
#define KoSAX_Ch11Output                          (knx.getGroupObject(SAX_KoCh11Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch11Fault                           (knx.getGroupObject(SAX_KoCh11Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch11PhaseFault                      (knx.getGroupObject(SAX_KoCh11PhaseFault))
// Zwangsführung
#define KoSAX_Ch11Force                           (knx.getGroupObject(SAX_KoCh11Force))
// Verknüpfung
#define KoSAX_Ch11Link                            (knx.getGroupObject(SAX_KoCh11Link))
// Betriebsstunden
#define KoSAX_Ch11Hours                           (knx.getGroupObject(SAX_KoCh11Hours))
// Schaltspiele
#define KoSAX_Ch11Cycles                          (knx.getGroupObject(SAX_KoCh11Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch11CounterReset                    (knx.getGroupObject(SAX_KoCh11CounterReset))
// Wartung fällig
#define KoSAX_Ch11Maintenance                     (knx.getGroupObject(SAX_KoCh11Maintenance))
// Laststatus
#define KoSAX_Ch11Load                            (knx.getGroupObject(SAX_KoCh11Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch11Under                           (knx.getGroupObject(SAX_KoCh11Under))
// Überstrom
#define KoSAX_Ch11Over                            (knx.getGroupObject(SAX_KoCh11Over))
// Neustart
#define KoSAX_Ch11Restart                         (knx.getGroupObject(SAX_KoCh11Restart))
// Neustart läuft
#define KoSAX_Ch11Restarting                      (knx.getGroupObject(SAX_KoCh11Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch11WinOpen                         (knx.getGroupObject(SAX_KoCh11WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch11WinTilt                         (knx.getGroupObject(SAX_KoCh11WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch11WinLock                         (knx.getGroupObject(SAX_KoCh11WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch11WinActive                       (knx.getGroupObject(SAX_KoCh11WinActive))
// Wirkleistung L1
#define KoSAX_Ch11PowerL1                         (knx.getGroupObject(SAX_KoCh11PowerL1))
// Wirkleistung L2
#define KoSAX_Ch11PowerL2                         (knx.getGroupObject(SAX_KoCh11PowerL2))
// Wirkleistung L3
#define KoSAX_Ch11PowerL3                         (knx.getGroupObject(SAX_KoCh11PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch11PowerSum                        (knx.getGroupObject(SAX_KoCh11PowerSum))
// Strom L1
#define KoSAX_Ch11CurrentL1                       (knx.getGroupObject(SAX_KoCh11CurrentL1))
// Strom L2
#define KoSAX_Ch11CurrentL2                       (knx.getGroupObject(SAX_KoCh11CurrentL2))
// Strom L3
#define KoSAX_Ch11CurrentL3                       (knx.getGroupObject(SAX_KoCh11CurrentL3))
// Strom gesamt
#define KoSAX_Ch11CurrentSum                      (knx.getGroupObject(SAX_KoCh11CurrentSum))
// Spannung L1
#define KoSAX_Ch11VoltageL1                       (knx.getGroupObject(SAX_KoCh11VoltageL1))
// Spannung L2
#define KoSAX_Ch11VoltageL2                       (knx.getGroupObject(SAX_KoCh11VoltageL2))
// Spannung L3
#define KoSAX_Ch11VoltageL3                       (knx.getGroupObject(SAX_KoCh11VoltageL3))
// Auf/Ab
#define KoSAX_Ch12UpDown                          (knx.getGroupObject(SAX_KoCh12UpDown))
// Stopp/Lamelle
#define KoSAX_Ch12StopStep                        (knx.getGroupObject(SAX_KoCh12StopStep))
// Position Höhe
#define KoSAX_Ch12Position                        (knx.getGroupObject(SAX_KoCh12Position))
// Position Lamelle
#define KoSAX_Ch12SlatPosition                    (knx.getGroupObject(SAX_KoCh12SlatPosition))
// Status Höhe
#define KoSAX_Ch12PositionStatus                  (knx.getGroupObject(SAX_KoCh12PositionStatus))
// Status Lamelle
#define KoSAX_Ch12SlatStatus                      (knx.getGroupObject(SAX_KoCh12SlatStatus))
// Status Fahrt
#define KoSAX_Ch12Moving                          (knx.getGroupObject(SAX_KoCh12Moving))
// Status obere Endlage
#define KoSAX_Ch12TopEnd                          (knx.getGroupObject(SAX_KoCh12TopEnd))
// Status untere Endlage
#define KoSAX_Ch12BottomEnd                       (knx.getGroupObject(SAX_KoCh12BottomEnd))
// Sperre
#define KoSAX_Ch12Lock                            (knx.getGroupObject(SAX_KoCh12Lock))
// Fahrzeit messen (Lernfahrt)
#define KoSAX_Ch12Learn                           (knx.getGroupObject(SAX_KoCh12Learn))
// Ist-Temperatur
#define KoSAX_Ch12Actual                          (knx.getGroupObject(SAX_KoCh12Actual))
// Sollwert
#define KoSAX_Ch12Setpoint                        (knx.getGroupObject(SAX_KoCh12Setpoint))
// Status Sollwert
#define KoSAX_Ch12SetpointStatus                  (knx.getGroupObject(SAX_KoCh12SetpointStatus))
// Heizen/Kühlen
#define KoSAX_Ch12HeatCool                        (knx.getGroupObject(SAX_KoCh12HeatCool))
// Status Stellgröße
#define KoSAX_Ch12Output                          (knx.getGroupObject(SAX_KoCh12Output))
// Fehler Ist-Temperatur (Notbetrieb)
#define KoSAX_Ch12Fault                           (knx.getGroupObject(SAX_KoCh12Fault))
// Drehstrom: Phasenausfall
#define KoSAX_Ch12PhaseFault                      (knx.getGroupObject(SAX_KoCh12PhaseFault))
// Zwangsführung
#define KoSAX_Ch12Force                           (knx.getGroupObject(SAX_KoCh12Force))
// Verknüpfung
#define KoSAX_Ch12Link                            (knx.getGroupObject(SAX_KoCh12Link))
// Betriebsstunden
#define KoSAX_Ch12Hours                           (knx.getGroupObject(SAX_KoCh12Hours))
// Schaltspiele
#define KoSAX_Ch12Cycles                          (knx.getGroupObject(SAX_KoCh12Cycles))
// Zähler zurücksetzen
#define KoSAX_Ch12CounterReset                    (knx.getGroupObject(SAX_KoCh12CounterReset))
// Wartung fällig
#define KoSAX_Ch12Maintenance                     (knx.getGroupObject(SAX_KoCh12Maintenance))
// Laststatus
#define KoSAX_Ch12Load                            (knx.getGroupObject(SAX_KoCh12Load))
// Unterstrom (Last ausgefallen)
#define KoSAX_Ch12Under                           (knx.getGroupObject(SAX_KoCh12Under))
// Überstrom
#define KoSAX_Ch12Over                            (knx.getGroupObject(SAX_KoCh12Over))
// Neustart
#define KoSAX_Ch12Restart                         (knx.getGroupObject(SAX_KoCh12Restart))
// Neustart läuft
#define KoSAX_Ch12Restarting                      (knx.getGroupObject(SAX_KoCh12Restarting))
// Fenster offen (Kontakt)
#define KoSAX_Ch12WinOpen                         (knx.getGroupObject(SAX_KoCh12WinOpen))
// Fenster gekippt (Kontakt)
#define KoSAX_Ch12WinTilt                         (knx.getGroupObject(SAX_KoCh12WinTilt))
// Fensterfunktion sperren
#define KoSAX_Ch12WinLock                         (knx.getGroupObject(SAX_KoCh12WinLock))
// Fensterfunktion aktiv
#define KoSAX_Ch12WinActive                       (knx.getGroupObject(SAX_KoCh12WinActive))
// Wirkleistung L1
#define KoSAX_Ch12PowerL1                         (knx.getGroupObject(SAX_KoCh12PowerL1))
// Wirkleistung L2
#define KoSAX_Ch12PowerL2                         (knx.getGroupObject(SAX_KoCh12PowerL2))
// Wirkleistung L3
#define KoSAX_Ch12PowerL3                         (knx.getGroupObject(SAX_KoCh12PowerL3))
// Wirkleistung gesamt
#define KoSAX_Ch12PowerSum                        (knx.getGroupObject(SAX_KoCh12PowerSum))
// Strom L1
#define KoSAX_Ch12CurrentL1                       (knx.getGroupObject(SAX_KoCh12CurrentL1))
// Strom L2
#define KoSAX_Ch12CurrentL2                       (knx.getGroupObject(SAX_KoCh12CurrentL2))
// Strom L3
#define KoSAX_Ch12CurrentL3                       (knx.getGroupObject(SAX_KoCh12CurrentL3))
// Strom gesamt
#define KoSAX_Ch12CurrentSum                      (knx.getGroupObject(SAX_KoCh12CurrentSum))
// Spannung L1
#define KoSAX_Ch12VoltageL1                       (knx.getGroupObject(SAX_KoCh12VoltageL1))
// Spannung L2
#define KoSAX_Ch12VoltageL2                       (knx.getGroupObject(SAX_KoCh12VoltageL2))
// Spannung L3
#define KoSAX_Ch12VoltageL3                       (knx.getGroupObject(SAX_KoCh12VoltageL3))
// Leistung L1
#define KoSAX_PowerL1                             (knx.getGroupObject(SAX_KoPowerL1))
// Leistung L2
#define KoSAX_PowerL2                             (knx.getGroupObject(SAX_KoPowerL2))
// Leistung L3
#define KoSAX_PowerL3                             (knx.getGroupObject(SAX_KoPowerL3))
// Windalarm
#define KoSAX_Wind                                (knx.getGroupObject(SAX_KoWind))
// Regenalarm
#define KoSAX_Rain                                (knx.getGroupObject(SAX_KoRain))
// Frostalarm
#define KoSAX_Frost                               (knx.getGroupObject(SAX_KoFrost))



// Header generation for Module 'BASE_KommentarModule'

#define BASE_KommentarModuleCount 0
#define BASE_KommentarModuleModuleParamSize 0
#define BASE_KommentarModuleSubmodulesParamSize 0
#define BASE_KommentarModuleParamSize 0
#define BASE_KommentarModuleParamOffset 14419
#define BASE_KommentarModuleCalcIndex(index, m1) (index + BASE_KommentarModuleParamOffset + _channelIndex * BASE_KommentarModuleCount * BASE_KommentarModuleParamSize + m1 * BASE_KommentarModuleParamSize)




// enumeration types
enum class PT_Logic
{
    AUS = 0,
    UND = 1,
    ODER = 2,
    EXOR = 3,
    TOR = 4,
    SCHALTER = 6,
    ZEITSCHALTUHR = 5
};

enum class PT_Calculate
{
    Invalid = 0,
    Valid = 1
};

enum class PT_GateTrigger
{
    None = 0,
    Off = 1,
    On = 2,
    Input = 3
};

enum class PT_LockTrigger
{
    None = 0,
    Off = 1,
    On = 2,
    Value = 3
};

enum class PT_LockResetQueue
{
    None = 0,
    ResetAfterLock = 1,
    ResetAfterUnlock = 2
};

enum class PT_InputEnable
{
    Inactive = 0,
    ActiveNormal = 1,
    ActiveInverted = 2
};

enum class PT_InputConv
{
    Wertintervall = 0,
    Differenzintervall = 1,
    Hysterese = 2,
    Differenzhysterese = 3,
    Einzelwerte = 4,
    Konstante = 5,
    Eingangswert = 6,
    Trigger = 7
};

enum class PT_LogicDpt
{
    DPT_1 = 0,
    DPT_2 = 1,
    DPT_3 = 17,
    DPT_5 = 2,
    DPT_5001 = 3,
    DPT_6 = 4,
    DPT_7 = 5,
    DPT_8 = 6,
    DPT_9 = 7,
    DPT_12 = 13,
    DPT_13 = 14,
    DPT_14 = 15,
    DPT_16 = 8,
    DPT_17 = 9,
    DPT_232 = 10
};

enum class PT_InputDefault
{
    None = 0,
    Bus = 1,
    Off = 2,
    On = 3
};

enum class PT_OnOffRepeat
{
    Verzoegerung_bleibt_bestehen = 0,
    Verzoegerung_wird_verlaengert = 1,
    Sofort_schalten_ohne_Verzoegerung = 2
};

enum class PT_OnOffReset
{
    Verzoegerung_bleibt_bestehen = 0,
    Verzoegerung_beenden_ohne_zu_schalten = 1
};

enum class PT_OutputFilter
{
    Alle_Wiederholungen_durchlassen = 0,
    Nur_EIN_Wiederholungen_durchlassen = 1,
    Nur_AUS_Wiederholungen_durchlassen = 2,
    Keine_Wiederholungen_durchlassen = 3
};

enum class PT_SendOnChange
{
    Alle_Werte_senden = 0,
    Nur_geaenderte_Werte_senden = 1
};

enum class PT_OutputSend
{
    None = 0,
    Constant = 1,
    ValueInput1 = 2,
    ValueInput2 = 3,
    OtherKo = 9,
    Function = 8,
    ReadRequest = 4,
    RestartDevice = 5,
    StatusLed = 7
};

enum class PT_YearDay
{
    Tagesschaltuhr = 0,
    Jahresschaltuhr = 1,
    Tagesschaltuhr_verbunden = 2,
    Jahresschaltuhr_verbunden = 3
};

enum class PT_Holiday
{
    Feiertage_nicht_beachten = 0,
    An_Feiertagen_nicht_schalten = 1,
    Nur_an_Feiertagen_schalten = 2,
    Feiertage_wie_Sonntage_behandeln = 3
};

enum class PT_Vacation
{
    Urlaub_nicht_beachten = 0,
    Bei_Urlaub_nicht_schalten = 1,
    Nur_bei_Urlaub_schalten = 2,
    Urlaub_wie_Sonntag_behandeln = 3
};

enum class PT_DuskDawn
{
    Inactive = 0,
    PointInTime = 1,
    Sunrise_Plus = 4,
    Sunrise_Minus = 5,
    Sunrise_Earliest = 6,
    Sunrise_Latest = 7,
    Sunrise_DegreeUp = 12,
    Sunrise_DegreeDown = 14,
    Sunset_Plus = 8,
    Sunset_Minus = 9,
    Sunset_Earliest = 10,
    Sunset_Latest = 11,
    Sunset_DegreeUp = 13,
    Sunset_DegreeDown = 15
};

enum class PT_KORelInput
{
    None = 0,
    Absolute = 1,
    Relative = 2,
    Bitmask = 3
};

enum class PT_StatusLedEffect
{
    Aus = 0,
    Ein = 1,
    Blinken = 2,
    Pulsieren = 3,
    Aufblitzen = 4
};

enum class PT_InternalInputType
{
    Anderen_Logikkanal = 0,
    Statuskanal = 1
};



#ifdef MAIN_FirmwareRevision
#ifndef FIRMWARE_REVISION
#define FIRMWARE_REVISION MAIN_FirmwareRevision
#endif
#endif
#ifdef MAIN_FirmwareName
#ifndef FIRMWARE_NAME
#define FIRMWARE_NAME MAIN_FirmwareName
#endif
#endif
