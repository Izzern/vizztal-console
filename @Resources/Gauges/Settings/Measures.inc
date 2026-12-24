;=================================================================
;------------------ Gauges Measures Config File ------------------
;=================================================================
[Variables]
@IncludeVars=#@#Gauges\Settings\VariablesGauges.inc
@IncludeVarsUser=#@#Gauges\Settings\VariablesUser.inc

;Hardware readings come from the data source picked in Settings (DataSource in VariablesUser.inc):
;BuiltIn, Afterburner or HWiNFO. Each source file defines the same measure names.
;The names keep their old "MSIA" endings so the gauge skins did not need to change.
@IncludeDataSource=#@#Gauges\Settings\Sources\Measures-#DataSource#.inc

[];===============================================================
;-------------------------- System Info --------------------------
;=================================================================
[HardwareScript] ;Gather Hardware Information for VariablesHarware.ini
Measure=RunCommand
Program=PowerShell
Parameter=-NoProfile -ExecutionPolicy Bypass -Command "& '#@#Gauges\Scripts\Hardware.ps1'"
OutputType=ANSI
UpdateDivider=-1
DynamicVariables=1

[HWiNFOScript] ;Find HWiNFO readings only (takes about a second), used by the Data Source picker
Measure=RunCommand
Program=PowerShell
Parameter=-NoProfile -ExecutionPolicy Bypass -Command "& '#@#Gauges\Scripts\HWiNFO.ps1'"
OutputType=ANSI
UpdateDivider=-1
DynamicVariables=1
FinishAction=[!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"][!Refresh]

[];===============================================================
;------------------------ Shown readings -------------------------
;=================================================================
;A reading the data source can't give reads 0. These show "--" instead
;of a misleading 0 in the gauges' numbers and tooltips.
[CPULoadShown] ;Whole number. HWiNFO's value is text, which a meter would show with its decimals.
Measure=Calc
Formula=Round(CPUCoreLoadMSIA)
Group=HWiNFOShown
RegExpSubstitute=1

[GPULoadShown] ;HWiNFOWatch.lua makes the HWiNFOShown group read "--" when HWiNFO's numbers freeze
Measure=Calc
Formula=Round(GPUCoreLoadMSIA)
Group=HWiNFOShown
RegExpSubstitute=1

[CPUTempShown]
Measure=Calc
Formula=CPUCoreTempMSIA
RegExpSubstitute=1
Substitute="^0$":"--"

[GPUTempShown]
Measure=Calc
Formula=GPUCoreTempMSIA
RegExpSubstitute=1
Substitute="^0$":"--"

[FPSShown]
Measure=Calc
Formula=MeasureFPS
RegExpSubstitute=1
Substitute="^0$":"--"

[];===============================================================
;------------------------------ FPS ------------------------------
;=================================================================
[MeasureFrametime]
Measure=Calc
Formula=(MeasureFPS > 0) ? (1000 / Max(MeasureFPS, 1)) : 0
NumOfDecimals=1

[];===============================================================
;----------------------------- Load ------------------------------
;=================================================================
[CPUClockGHz]
Measure=Calc
Formula=CPUClockMSIA / 1000

[CPUMaxClockGHz]
Measure=Calc
Formula=#CPUSpeed# / 1000
UpdateDivider=-1

[GPUCoreLoadMSIA]
Measure=Calc
Formula=(#GPUState# = 0) ? ((GPU0LoadMSIA + GPU1LoadMSIA + GPU2LoadMSIA + GPU3LoadMSIA) / #GPUCount#) : ((#GPUState# = 1) ? GPU0LoadMSIA : ((#GPUState# = 2) ? GPU1LoadMSIA : ((#GPUState# = 3) ? GPU2LoadMSIA : GPU3LoadMSIA)))
MinValue=0
MaxValue=100
DynamicVariables=1

; ================================================================
; GPU Core Clock (SourceId=32, MHz)
; ================================================================
[GPUCoreClockMSIA]
Measure=Calc
Formula=(#GPUState# = 0) ? Max(Max(GPU0ClockMSIA, GPU1ClockMSIA), Max(GPU2ClockMSIA, GPU3ClockMSIA)) : ((#GPUState# = 1) ? GPU0ClockMSIA : ((#GPUState# = 2) ? GPU1ClockMSIA : ((#GPUState# = 3) ? GPU2ClockMSIA : GPU3ClockMSIA)))
DynamicVariables=1

; ================================================================
; GPU Power Draw (SourceId=65, Watts)
; ================================================================
[GPUCorePowerMSIA]
Measure=Calc
Formula=(#GPUState# = 0) ? (GPU0PowerMSIA + GPU1PowerMSIA + GPU2PowerMSIA + GPU3PowerMSIA) : ((#GPUState# = 1) ? GPU0PowerMSIA : ((#GPUState# = 2) ? GPU1PowerMSIA : ((#GPUState# = 3) ? GPU2PowerMSIA : GPU3PowerMSIA)))
DynamicVariables=1

; ================================================================
; GPU Fan Speed (SourceId=16, %)
; ================================================================
[GPUCoreFanMSIA]
Measure=Calc
Formula=(#GPUState# = 0) ? Max(Max(GPU0FanMSIA, GPU1FanMSIA), Max(GPU2FanMSIA, GPU3FanMSIA)) : ((#GPUState# = 1) ? GPU0FanMSIA : ((#GPUState# = 2) ? GPU1FanMSIA : ((#GPUState# = 3) ? GPU2FanMSIA : GPU3FanMSIA)))
DynamicVariables=1

; ================================================================
; Shared VRAM GB Calc Measures (Used by All 3 GPU Tooltips)
; ================================================================
[VRAMProcGB]
Measure=Calc
Formula=VRAMProcMSIA / 1000

[GPU0VRAMGB]
Measure=Calc
Formula=GPU0VRAMMSIA / 1000

[GPU1VRAMGB]
Measure=Calc
Formula=GPU1VRAMMSIA / 1000

[GPU2VRAMGB]
Measure=Calc
Formula=GPU2VRAMMSIA / 1000

[GPU3VRAMGB]
Measure=Calc
Formula=GPU3VRAMMSIA / 1000

[];===============================================================
;---------------------------- Network ----------------------------
;=================================================================
[MeasureNetIn] ;Download
Measure=NetIn
Interface=#NetInterface#
MinValue=0
AverageSize=4
UpdateDivider=4
DynamicVariables=1

[MeasureInDelay] ;Download Calc
Measure=Calc
Formula=(MeasureNetIn * 10)

[MeasureNetOut] ;Upload
Measure=NetOut
Interface=#NetInterface#
MinValue=0
AverageSize=4
UpdateDivider=4
DynamicVariables=1

[MeasureOutDelay] ;Upload Calc
Measure=Calc
Formula=(MeasureNetOut * 10)

[];===============================================================
;------------------------------ RAM ------------------------------
;=================================================================
[MeasurePhysMemUsed]
Measure=PhysicalMemory
UpdateDivider=4
OnUpdateAction=[!SetVariable UsedPercent "(Round((([MeasurePhysMemUsed:]/[MeasurePhysMemUsed:MaxValue])*100)))"]
DynamicVariables=1

[];===============================================================
;----------------------------- Temp ------------------------------
;=================================================================
[GPUCoreTempMSIA]
Measure=Calc
Formula=(#GPUState# = 0) ? Max(Max(GPU0TempMSIA, GPU1TempMSIA), Max(GPU2TempMSIA, GPU3TempMSIA)) : ((#GPUState# = 1) ? GPU0TempMSIA : ((#GPUState# = 2) ? GPU1TempMSIA : ((#GPUState# = 3) ? GPU2TempMSIA : GPU3TempMSIA)))
MinValue=20
MaxValue=140
DynamicVariables=1

[];===============================================================
;--------------------------- VRAM/Proc ---------------------------
;=================================================================
[VRAMProcMSIA]
Measure=Calc
Formula=(#GPUState# = 0) ? (GPU0VRAMMSIA + GPU1VRAMMSIA + GPU2VRAMMSIA + GPU3VRAMMSIA) : ((#GPUState# = 1) ? GPU0VRAMMSIA : ((#GPUState# = 2) ? GPU1VRAMMSIA : ((#GPUState# = 3) ? GPU2VRAMMSIA : GPU3VRAMMSIA)))
DynamicVariables=1

[];===============================================================
;----------------------------- WiFi ------------------------------
;=================================================================
[measureWifiSignal] ;Signal Strength
Measure=WiFiStatus
WiFiInfoType=Quality
UpdateDivider=4

[MeasureSSID] ;SSID
Measure=WiFiStatus
WifiInfoType=SSID
UpdateDivider=4

[MeasurePHY] ;Connection Type
Measure=WiFiStatus
WifiInfoType=PHY
UpdateDivider=4

[MeasureRXRate] ;Current Network Speed
Measure=WiFiStatus
WifiInfoType=RXRate
UpdateDivider=4
