;=================================================================
;-------------------- Data Source: HWiNFO -----------------------
;=================================================================
;Reads HWiNFO's "Report value in Gadget" values from the registry, which
;works with free HWiNFO and needs no plugin. Setup:
;  1. In HWiNFO's Sensors window, click Configure Sensors (the gear), open the
;     HWiNFO Gadget tab and tick "Enable reporting to Gadget".
;  2. On the same tab, click each reading below in the list and tick
;     "Report value in Gadget" under the list: Total CPU Usage, Core Clocks or Core 0 Clock,
;     CPU Package Power, CPU (Tctl/Tdie) or CPU Package, GPU Temperature,
;     GPU Core Load, GPU Clock, GPU Power, GPU Fan [%], GPU Memory Allocated,
;     and Framerate (from the RTSS sensor and/or HWiNFO's own PresentMon).
;  3. Pick HWiNFO in Data Source, even if it is already picked (or click
;     "Detect Hardware"). HWiNFO.ps1 finds each reading and writes its number to
;     VariablesHWiNFO.user.inc. When the ticks change, HWiNFOWatch.lua
;     does this again by itself within about 20 seconds.
;A reading left at -1 was not found. Its gauge shows "--".

[Variables]
;Name shown in the gauges' tooltips
SourceName=HWiNFO
;The list HWiNFOWatch sees now, for HWiNFOAutoSearch
HWiListNow=
@IncludeHWiNFO=#@#Gauges\Settings\VariablesHWiNFO.inc

[HWiNFOWatch] ;Searches again by itself when HWiNFO's list changes, or after an update
Measure=Script
ScriptFile=#@#Gauges\Scripts\HWiNFOWatch.lua
UpdateDivider=8

[HWiNFOList] ;Names of all values HWiNFO reports. Only updated by HWiNFOWatch.
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
OutputType=ValueList
UpdateDivider=-1
DynamicVariables=1

[HWiNFOProbe] ;One value, picked by HWiNFOWatch
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=Label0
UpdateDivider=-1
DynamicVariables=1

[HWiNFOAutoSearch] ;Run by HWiNFOWatch. Refreshes the gauges only when the numbers were saved.
Measure=RunCommand
Program=PowerShell
Parameter=-NoProfile -ExecutionPolicy Bypass -Command "& '#@#Gauges\Scripts\HWiNFO.ps1' -List '#HWiListNow#'"
OutputType=ANSI
UpdateDivider=-1
DynamicVariables=1
FinishAction=[!UpdateMeasure HWiNFOAutoSearch]
IfMatch=Saved
IfMatchAction=[!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\fps Counter"]

[HWiNFOFound] ;1 once any CPU or GPU load or temperature was found. Settings > System shows a hint at 0.
Measure=Calc
Formula=(Max(Max(Max(#HWiCPULoad#, #HWiCPUTemp#), Max(#HWiGPU0Load#, #HWiGPU0Temp#)), Max(Max(#HWiGPU1Load#, #HWiGPU1Temp#), Max(Max(#HWiGPU2Load#, #HWiGPU2Temp#), Max(#HWiGPU3Load#, #HWiGPU3Temp#)))) >= 0) ? 1 : 0
UpdateDivider=-1

[MeasureFPSRTSS] ;Framerate from RivaTuner, through HWiNFO
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiFPSRTSS#
Disabled=(#HWiFPSRTSS# < 0)
UpdateDivider=4

[MeasureFPSHWiNFO] ;HWiNFO's own framerate (PresentMon), used when RivaTuner shows none
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiFPSHWiNFO#
Disabled=(#HWiFPSHWiNFO# < 0)
UpdateDivider=4

[MeasureFPS] ;RivaTuner first, HWiNFO otherwise
Measure=Calc
Formula=(MeasureFPSRTSS > 0) ? MeasureFPSRTSS : MeasureFPSHWiNFO
MinValue=0
MaxValue=244
UpdateDivider=4

[MeasureFPSSource] ;Shown in Settings > System
Measure=Calc
Formula=(MeasureFPSRTSS > 0) ? 1 : ((MeasureFPSHWiNFO > 0) ? 2 : 0)
RegExpSubstitute=1
Substitute="^1$":"RivaTuner (through HWiNFO)","^2$":"HWiNFO (PresentMon)","^0$":"waiting for a game (RivaTuner first, then HWiNFO)"
UpdateDivider=4

[CPUCoreLoadMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiCPULoad#
Disabled=(#HWiCPULoad# < 0)
UpdateDivider=4

[CPUClockMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiCPUClock#
Disabled=(#HWiCPUClock# < 0)
UpdateDivider=4

[CPUPowerMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiCPUPower#
Disabled=(#HWiCPUPower# < 0)
UpdateDivider=4

[CPUCoreTempMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiCPUTemp#
Disabled=(#HWiCPUTemp# < 0)
UpdateDivider=4
MinValue=20
MaxValue=140

[GPU0LoadMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU0Load#
Disabled=(#HWiGPU0Load# < 0)
UpdateDivider=4

[GPU0ClockMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU0Clock#
Disabled=(#HWiGPU0Clock# < 0)
UpdateDivider=4

[GPU0PowerMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU0Power#
Disabled=(#HWiGPU0Power# < 0)
UpdateDivider=4

[GPU0FanMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU0Fan#
Disabled=(#HWiGPU0Fan# < 0)
UpdateDivider=4

[GPU0TempMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU0Temp#
Disabled=(#HWiGPU0Temp# < 0)
UpdateDivider=4
MinValue=20
MaxValue=140

[GPU0VRAMMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU0VRAM#
Disabled=(#HWiGPU0VRAM# < 0)
UpdateDivider=4

[GPU1LoadMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU1Load#
Disabled=(#HWiGPU1Load# < 0)
UpdateDivider=4

[GPU1ClockMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU1Clock#
Disabled=(#HWiGPU1Clock# < 0)
UpdateDivider=4

[GPU1PowerMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU1Power#
Disabled=(#HWiGPU1Power# < 0)
UpdateDivider=4

[GPU1FanMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU1Fan#
Disabled=(#HWiGPU1Fan# < 0)
UpdateDivider=4

[GPU1TempMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU1Temp#
Disabled=(#HWiGPU1Temp# < 0)
UpdateDivider=4
MinValue=20
MaxValue=140

[GPU1VRAMMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU1VRAM#
Disabled=(#HWiGPU1VRAM# < 0)
UpdateDivider=4

[GPU2LoadMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU2Load#
Disabled=(#HWiGPU2Load# < 0)
UpdateDivider=4

[GPU2ClockMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU2Clock#
Disabled=(#HWiGPU2Clock# < 0)
UpdateDivider=4

[GPU2PowerMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU2Power#
Disabled=(#HWiGPU2Power# < 0)
UpdateDivider=4

[GPU2FanMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU2Fan#
Disabled=(#HWiGPU2Fan# < 0)
UpdateDivider=4

[GPU2TempMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU2Temp#
Disabled=(#HWiGPU2Temp# < 0)
UpdateDivider=4
MinValue=20
MaxValue=140

[GPU2VRAMMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU2VRAM#
Disabled=(#HWiGPU2VRAM# < 0)
UpdateDivider=4

[GPU3LoadMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU3Load#
Disabled=(#HWiGPU3Load# < 0)
UpdateDivider=4

[GPU3ClockMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU3Clock#
Disabled=(#HWiGPU3Clock# < 0)
UpdateDivider=4

[GPU3PowerMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU3Power#
Disabled=(#HWiGPU3Power# < 0)
UpdateDivider=4

[GPU3FanMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU3Fan#
Disabled=(#HWiGPU3Fan# < 0)
UpdateDivider=4

[GPU3TempMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU3Temp#
Disabled=(#HWiGPU3Temp# < 0)
UpdateDivider=4
MinValue=20
MaxValue=140

[GPU3VRAMMSIA]
Measure=Registry
RegHKey=#HWiRegHKey#
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=ValueRaw#HWiGPU3VRAM#
Disabled=(#HWiGPU3VRAM# < 0)
UpdateDivider=4
