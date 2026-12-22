;=================================================================
;------------- Data Source: MSI Afterburner + RTSS --------------
;=================================================================
;Needs MSI Afterburner running, RivaTuner Statistics Server for FPS,
;and the 64-bit MSIAfterburner.dll plugin in Rainmeter's Plugins folder.

[Variables]
;Name shown in the gauges' tooltips
SourceName=MSI Afterburner

[MeasureFPSSource] ;Shown in Settings > System
Measure=String
String=RivaTuner (through Afterburner)
UpdateDivider=-1

[MeasureFPS] ;Only with Riva Statistics Tuner
Measure=Plugin
Plugin=MSIAfterburner
GPU=-1
SourceId=80
MinValue=0
MaxValue=244

[CPUCoreLoadMSIA] ;CPU
Measure=Plugin
Plugin=MSIAfterburner
SourceId=144
UpdateDivider=4

[CPUClockMSIA]
Measure=Plugin
Plugin=MSIAfterburner
SourceId=160
UpdateDivider=4

[CPUPowerMSIA]
Measure=Plugin
Plugin=MSIAfterburner
DataSource=CPU power
AverageSize=4
UpdateDivider=4

[GPU0LoadMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=0
SourceId=48
UpdateDivider=4

[GPU1LoadMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=1
SourceId=48
UpdateDivider=4

[GPU2LoadMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=2
SourceId=48
UpdateDivider=4

[GPU3LoadMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=3
SourceId=48
UpdateDivider=4

[GPU0ClockMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=0
SourceId=32
UpdateDivider=4

[GPU1ClockMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=1
SourceId=32
UpdateDivider=4

[GPU2ClockMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=2
SourceId=32
UpdateDivider=4

[GPU3ClockMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=3
SourceId=32
UpdateDivider=4

[GPU0PowerMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=0
SourceId=65
UpdateDivider=4

[GPU1PowerMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=1
SourceId=65
UpdateDivider=4

[GPU2PowerMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=2
SourceId=65
UpdateDivider=4

[GPU3PowerMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=3
SourceId=65
UpdateDivider=4

[GPU0FanMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=0
SourceId=16
UpdateDivider=4

[GPU1FanMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=1
SourceId=16
UpdateDivider=4

[GPU2FanMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=2
SourceId=16
UpdateDivider=4

[GPU3FanMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=3
SourceId=16
UpdateDivider=4

[CPUCoreTempMSIA] ;CPU
Measure=Plugin
Plugin=MSIAfterburner
SourceId=128
MinValue=20
MaxValue=140
UpdateDivider=4

[GPU0TempMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=0
SourceId=0
MinValue=20
MaxValue=140
UpdateDivider=4

[GPU1TempMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=1
SourceId=0
MinValue=20
MaxValue=140
UpdateDivider=4

[GPU2TempMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=2
SourceId=0
MinValue=20
MaxValue=140
UpdateDivider=4

[GPU3TempMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=3
SourceId=0
MinValue=20
MaxValue=140
UpdateDivider=4

[GPU0VRAMMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=0
SourceId=49
UpdateDivider=4

[GPU1VRAMMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=1
SourceId=49
UpdateDivider=4

[GPU2VRAMMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=2
SourceId=49
UpdateDivider=4

[GPU3VRAMMSIA]
Measure=Plugin
Plugin=MSIAfterburner
GPU=3
SourceId=49
UpdateDivider=4
