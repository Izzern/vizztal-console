;=================================================================
;------------------- Data Source: Built-in ----------------------
;=================================================================
;Uses only what ships with Rainmeter 5.0. Nothing else to install.
;Not available here: GPU temperature, clock, power and fan, CPU power, FPS.
;Those read 0. CPU temperature works if the free Core Temp app is running.
;GPU load and VRAM come from Windows' own GPU counters and cover all GPUs
;together, so they are reported on whichever GPU is picked in Settings
;(and once, on GPU 0, for Combined).

[Variables]
;Name shown in the gauges' tooltips
SourceName=Built-in

[MeasureFPSSource] ;Shown in Settings > System
Measure=String
String=not available with Built-in
UpdateDivider=-1

[MeasureFPS]
Measure=Calc
Formula=0
MinValue=0
MaxValue=244
UpdateDivider=-1

[CPUCoreLoadMSIA]
Measure=CPU
Processor=0
UpdateDivider=4

[CPUPerformanceBI] ;Current speed as a percentage of base speed
Measure=Plugin
Plugin=UsageMonitor
Category=Processor Information
Counter=% Processor Performance
Name=_Total
UpdateDivider=4

[CPUClockMSIA] ;MHz
Measure=Calc
Formula=CPUPerformanceBI / 100 * #CPUSpeed#
DynamicVariables=1
UpdateDivider=4

[CPUPowerMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[CPUCoreTempMSIA] ;Needs the Core Temp app running, otherwise 0
Measure=Plugin
Plugin=CoreTemp
CoreTempType=MaxTemperature
MinValue=20
MaxValue=140
UpdateDivider=4

[GPUUsageBI] ;All GPU engines, all processes
Measure=Plugin
Plugin=UsageMonitor
Alias=GPU
Index=0
UpdateDivider=4

[GPU0LoadMSIA] ;Combined averages over #GPUCount#, so GPU 0 carries the whole total there
Measure=Calc
Formula=(#GPUState# = 0) ? (Clamp(GPUUsageBI, 0, 100) * #GPUCount#) : ((#GPUState# = 1) ? Clamp(GPUUsageBI, 0, 100) : 0)
DynamicVariables=1
UpdateDivider=4

[GPUVRAMBI] ;Dedicated video memory in bytes
Measure=Plugin
Plugin=UsageMonitor
Alias=VRAM
Index=0
UpdateDivider=4

[GPU0VRAMMSIA] ;MB, to match Afterburner
Measure=Calc
Formula=(#GPUState# <= 1) ? (GPUVRAMBI / 1000000) : 0
DynamicVariables=1
UpdateDivider=4

;----- Not available from built-in measures -----
[GPU0ClockMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU0PowerMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU0FanMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU0TempMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU1LoadMSIA]
Measure=Calc
Formula=(#GPUState# = 2) ? Clamp(GPUUsageBI, 0, 100) : 0
DynamicVariables=1
UpdateDivider=-1

[GPU1VRAMMSIA]
Measure=Calc
Formula=(#GPUState# = 2) ? (GPUVRAMBI / 1000000) : 0
DynamicVariables=1
UpdateDivider=-1

[GPU1ClockMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU1PowerMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU1FanMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU1TempMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU2LoadMSIA]
Measure=Calc
Formula=(#GPUState# = 3) ? Clamp(GPUUsageBI, 0, 100) : 0
DynamicVariables=1
UpdateDivider=-1

[GPU2VRAMMSIA]
Measure=Calc
Formula=(#GPUState# = 3) ? (GPUVRAMBI / 1000000) : 0
DynamicVariables=1
UpdateDivider=-1

[GPU2ClockMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU2PowerMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU2FanMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU2TempMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU3LoadMSIA]
Measure=Calc
Formula=(#GPUState# = 4) ? Clamp(GPUUsageBI, 0, 100) : 0
DynamicVariables=1
UpdateDivider=-1

[GPU3VRAMMSIA]
Measure=Calc
Formula=(#GPUState# = 4) ? (GPUVRAMBI / 1000000) : 0
DynamicVariables=1
UpdateDivider=-1

[GPU3ClockMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU3PowerMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU3FanMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1

[GPU3TempMSIA]
Measure=Calc
Formula=0
UpdateDivider=-1
