;=================================================================
;------------------ Settings > Monitor > System ------------------
;=================================================================
; Included by Settings\Rings\Window.inc. The window frame, colors and
; shared text styles are there. SettingsPage.lua marks the picked options.

[Variables]
@includeGaugeVars=#@#Gauges\Settings\VariablesGauges.inc
@includeHardware=#@#Gauges\Settings\VariablesHardware.inc
@includeUserVars=#@#Gauges\Settings\VariablesUser.inc
@includeMeasures=#@#Gauges\Settings\Measures.inc
UiSkin=Monitor
UiTab=System
UiSkinAccent=0,187,249
@includeUiAccent=#@#Settings\Rings\Accent-#UiTheme#.inc
UiSystemPage=Gauges\Settings\Panels\GaugesSystem
UiStylePage=Gauges\Settings\Panels\GaugesStyle
UiResetText=Every Monitor setting goes back to how it shipped.
UiResetAction=[!CommandMeasure Defaults "Execute 1"]

;------------------------- Title and tabs ------------------------

[PageTitle]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(38 * #SettingsScale#)
FontSize=(18.75 * #SettingsScale#)
StringStyle=BOLD
Text="Monitor"

[TabSystem]
Meter=Shape
X=(358 * #SettingsScale#)
Y=(18 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(98 * #SettingsScale#),(40 * #SettingsScale#),(Min(20, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiAccent# | StrokeWidth 0

[TabSystemText]
Meter=String
MeterStyle=UiText
X=(407 * #SettingsScale#)
Y=(38 * #SettingsScale#)
FontSize=(12 * #SettingsScale#)
FontColor=#UiOnAccent#
StringAlign=CENTERCENTER
StringStyle=BOLD
Text="System"

[TabStyle]
Meter=Shape
X=(460 * #SettingsScale#)
Y=(18 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(80 * #SettingsScale#),(40 * #SettingsScale#),(Min(20, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!WriteKeyValue Variables Selection "#UiStylePage#" "#@#Settings\Selection.user.inc"][!Refresh]

[TabStyleText]
Meter=String
MeterStyle=UiText
X=(500 * #SettingsScale#)
Y=(38 * #SettingsScale#)
FontSize=(12 * #SettingsScale#)
FontColor=#UiDim#
StringAlign=CENTERCENTER
Text="Style"

;---------------------------- Preview ----------------------------

[PreviewStrip]
Meter=Shape
X=(238 * #SettingsScale#)
Y=(76 * #SettingsScale#)
Shape=Rectangle 0,0,(816 * #SettingsScale#),(158 * #SettingsScale#),(Min(20, #UiRoundCard#) * #SettingsScale#) | Fill Color #UiStrip# | StrokeWidth 0

[PagePreview]
@includePreview=#@#Settings\Rings\Preview-Monitor-#ActiveStyle#.inc

;--- Show on desktop: MeterSwitches.lua turns these on and off ---

[LabelShow]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(273 * #SettingsScale#)
Text="Show on desktop"

[ShowCPU]
Meter=Shape
X=(376 * #SettingsScale#)
Y=(259 * #SettingsScale#)
Shape=Rectangle 0,0,(117 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('CPU')"]
ToolTipType=1
ToolTipText="Turn CPU usage on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowCPUText]
Meter=String
MeterStyle=UiText
X=(424 * #SettingsScale#)
Y=(273 * #SettingsScale#)
Text="CPU usage"

[ShowRAM]
Meter=Shape
X=(514 * #SettingsScale#)
Y=(259 * #SettingsScale#)
Shape=Rectangle 0,0,(94 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('RAM')"]
ToolTipType=1
ToolTipText="Turn memory on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowRAMText]
Meter=String
MeterStyle=UiText
X=(562 * #SettingsScale#)
Y=(273 * #SettingsScale#)
Text="Memory"

[ShowGPU]
Meter=Shape
X=(652 * #SettingsScale#)
Y=(259 * #SettingsScale#)
Shape=Rectangle 0,0,(117 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('GPU')"]
ToolTipType=1
ToolTipText="Turn GPU usage on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowGPUText]
Meter=String
MeterStyle=UiText
X=(700 * #SettingsScale#)
Y=(273 * #SettingsScale#)
Text="GPU usage"

[ShowVRAM]
Meter=Shape
X=(790 * #SettingsScale#)
Y=(259 * #SettingsScale#)
Shape=Rectangle 0,0,(79 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('VRAM')"]
ToolTipType=1
ToolTipText="Turn VRAM on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowVRAMText]
Meter=String
MeterStyle=UiText
X=(838 * #SettingsScale#)
Y=(273 * #SettingsScale#)
Text="VRAM"

[ShowDisk]
Meter=Shape
X=(928 * #SettingsScale#)
Y=(259 * #SettingsScale#)
Shape=Rectangle 0,0,(79 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('Disk')"]
ToolTipType=1
ToolTipText="Turn the disk gauge on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowDiskText]
Meter=String
MeterStyle=UiText
X=(976 * #SettingsScale#)
Y=(273 * #SettingsScale#)
Text="Disk"

[ShowCPUTemp]
Meter=Shape
X=(376 * #SettingsScale#)
Y=(301 * #SettingsScale#)
Shape=Rectangle 0,0,(110 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('CPUTemp')"]
ToolTipType=1
ToolTipText="Turn CPU temperature on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowCPUTempText]
Meter=String
MeterStyle=UiText
X=(424 * #SettingsScale#)
Y=(315 * #SettingsScale#)
Text="CPU temp"

[ShowGPUTemp]
Meter=Shape
X=(514 * #SettingsScale#)
Y=(301 * #SettingsScale#)
Shape=Rectangle 0,0,(110 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('GPUTemp')"]
ToolTipType=1
ToolTipText="Turn GPU temperature on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowGPUTempText]
Meter=String
MeterStyle=UiText
X=(562 * #SettingsScale#)
Y=(315 * #SettingsScale#)
Text="GPU temp"

[ShowNetwork]
Meter=Shape
X=(652 * #SettingsScale#)
Y=(301 * #SettingsScale#)
Shape=Rectangle 0,0,(102 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('Network')"]
ToolTipType=1
ToolTipText="Turn the network gauge on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowNetworkText]
Meter=String
MeterStyle=UiText
X=(700 * #SettingsScale#)
Y=(315 * #SettingsScale#)
Text="Network"

[ShowBattery]
Meter=Shape
X=(790 * #SettingsScale#)
Y=(301 * #SettingsScale#)
Shape=Rectangle 0,0,(102 * #SettingsScale#),(28 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,(3 * #SettingsScale#),(40 * #SettingsScale#),(22 * #SettingsScale#),(Min(11, #UiRound#) * #SettingsScale#) | Extend Track
Shape3=#UiDot11_14_8# | Extend KnobOff
Shape4=#UiDot29_14_8# | Extend KnobOn
Track=Fill Color #UiTrack# | StrokeWidth 0
KnobOff=Fill Color 255,255,255 | StrokeWidth 0
KnobOn=Fill Color 0,0,0,0 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure MeterSwitches "Toggle('Battery')"]
ToolTipType=1
ToolTipText="Turn the battery gauge on or off. Off only hides it: it keeps its settings and its place."
Hex11_14_8=(11 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (18.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (11 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (3.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1
Hex29_14_8=(29 * #SettingsScale#),(5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(9.5 * #SettingsScale#) | LineTo (36.79 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (29 * #SettingsScale#),(23 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(18.5 * #SettingsScale#) | LineTo (21.21 * #SettingsScale#),(9.5 * #SettingsScale#) | ClosePath 1

[ShowBatteryText]
Meter=String
MeterStyle=UiText
X=(838 * #SettingsScale#)
Y=(315 * #SettingsScale#)
Text="Battery"

; Auto text colors point here
[MeasureColor]
Measure=String
String=#UiText#
UpdateDivider=-1

;-------------------------- Gauge style --------------------------

[LabelStyle]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(357 * #SettingsScale#)
Text="Gauge style"

[SegStyleTrack]
Meter=Shape
X=(881 * #SettingsScale#)
Y=(339 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(173 * #SettingsScale#),(36 * #SettingsScale#),(Min(18, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiField# | StrokeWidth 1 | Stroke Color #UiBorder#

[SegStyle1]
Meter=Shape
X=(883 * #SettingsScale#)
Y=(341 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(68 * #SettingsScale#),(32 * #SettingsScale#),(Min(16, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!WriteKeyValue Variables ActiveStyle "Gauge" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextGaugeX "30" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextGaugeY "24" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables FontColorPerct "[*MeasureColor*]" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables FontColorTemp "[*MeasureColor*]" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Round gauges with a filling arc."

[SegStyle1Text]
Meter=String
MeterStyle=UiText
X=(917 * #SettingsScale#)
Y=(357 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="Gauge"

[SegStyle2]
Meter=Shape
X=(951 * #SettingsScale#)
Y=(341 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(101 * #SettingsScale#),(32 * #SettingsScale#),(Min(16, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!WriteKeyValue Variables ActiveStyle "Honeycomb" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextGaugeX "25" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextGaugeY "20" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables FontColorPerct "255,255,255,240" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables FontColorTemp "255,255,255,240" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Hexagon tiles that fill with color."

[SegStyle2Text]
Meter=String
MeterStyle=UiText
X=(1001.5 * #SettingsScale#)
Y=(357 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="Honeycomb"

;-------------------------- Data source --------------------------

[LabelSource]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(399 * #SettingsScale#)
Text="Data source"

[SegSourceTrack]
Meter=Shape
X=(765 * #SettingsScale#)
Y=(381 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(289 * #SettingsScale#),(36 * #SettingsScale#),(Min(18, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiField# | StrokeWidth 1 | Stroke Color #UiBorder#

[SegSource1]
Meter=Shape
X=(767 * #SettingsScale#)
Y=(383 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(92 * #SettingsScale#),(32 * #SettingsScale#),(Min(16, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!WriteKeyValue Variables DataSource "BuiltIn" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
ToolTipType=1
ToolTipTitle=Built-in
ToolTipText="Rainmeter only. No extra apps.#CRLF#No GPU temperature, clock, power, fan or FPS."

[SegSource1Text]
Meter=String
MeterStyle=UiText
X=(813 * #SettingsScale#)
Y=(399 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="Built-in"

[SegSource2]
Meter=Shape
X=(859 * #SettingsScale#)
Y=(383 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(117 * #SettingsScale#),(32 * #SettingsScale#),(Min(16, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!WriteKeyValue Variables DataSource "Afterburner" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
ToolTipType=1
ToolTipTitle=Afterburner
ToolTipText="MSI Afterburner + RivaTuner (for FPS)#CRLF#and the 64-bit MSIAfterburner plugin."

[SegSource2Text]
Meter=String
MeterStyle=UiText
X=(917.5 * #SettingsScale#)
Y=(399 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="Afterburner"

[SegSource3]
Meter=Shape
X=(976 * #SettingsScale#)
Y=(383 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(76 * #SettingsScale#),(32 * #SettingsScale#),(Min(16, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!WriteKeyValue Variables DataSource "HWiNFO" "#@#Gauges\Settings\VariablesUser.user.inc"][!CommandMeasure HWiNFOScript "Run"]
ToolTipType=1
ToolTipTitle=HWiNFO
ToolTipText="1. In HWiNFO's Sensors window, click Configure Sensors (the gear).#CRLF#2. On the HWiNFO Gadget tab, tick Enable reporting to Gadget.#CRLF#3. Click a reading in the list, then tick Report value in Gadget below the list.#CRLF#    Its Sidebar column changes to Yes. Repeat for each reading named in the ReadMe.#CRLF#4. In HWiNFO's main Settings, tick Show Sensors on Startup, Minimize Sensors#CRLF#    on Startup and Minimize Sensors instead of closing. The gauges are blank#CRLF#    unless the Sensors window is open or minimized.#CRLF#5. Click OK, keep HWiNFO running, then pick HWiNFO here again."

[SegSource3Text]
Meter=String
MeterStyle=UiText
X=(1014 * #SettingsScale#)
Y=(399 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="HWiNFO"

[MeasureDataSourceNote] ;Where FPS comes from, or a hint when HWiNFO is picked but gives no readings
Measure=String
String=#DataSource#:[HWiNFOFound:0]~FPS from: [MeasureFPSSource]
RegExpSubstitute=1
Substitute="^HWiNFO:0~.*$":"No readings found. Hover HWiNFO for the steps.","^[^~]*~":""
DynamicVariables=1

[SourceNote]
Meter=String
MeterStyle=UiText
MeasureName=MeasureDataSourceNote
X=(345 * #SettingsScale#)
Y=(399 * #SettingsScale#)
W=(425 * #SettingsScale#)
H=(22 * #SettingsScale#)
ClipString=1
FontSize=(10.5 * #SettingsScale#)
FontColor=#UiDim#
Text=%1
DynamicVariables=1

;------------------------ Network adapter ------------------------

[LabelNetwork]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(441 * #SettingsScale#)
Text="Network adapter"

[StepNetworkTrack]
Meter=Shape
X=(754 * #SettingsScale#)
Y=(423 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(300 * #SettingsScale#),(36 * #SettingsScale#),(Min(18, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiField# | StrokeWidth 1 | Stroke Color #UiBorder#

[StepNetworkValue]
Meter=String
MeterStyle=UiText
X=(904 * #SettingsScale#)
Y=(441 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="#NetAdapterNameSelection#"
W=(210 * #SettingsScale#)
H=(22 * #SettingsScale#)
ClipString=1
ToolTipType=1
ToolTipText="#NetAdapterNameSelection#"

[StepNetworkPrev]
Meter=Shape
X=(758 * #SettingsScale#)
Y=(425 * #SettingsScale#)
Shape=#UiDot16_16_15# | Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure SettingsPage "Step('Network', -1)"]
ToolTipType=1
ToolTipText="Previous network adapter"
Hex16_16_15=(16 * #SettingsScale#),(-0.8 * #SettingsScale#) | LineTo (30.55 * #SettingsScale#),(7.6 * #SettingsScale#) | LineTo (30.55 * #SettingsScale#),(24.4 * #SettingsScale#) | LineTo (16 * #SettingsScale#),(32.8 * #SettingsScale#) | LineTo (1.45 * #SettingsScale#),(24.4 * #SettingsScale#) | LineTo (1.45 * #SettingsScale#),(7.6 * #SettingsScale#) | ClosePath 1

[StepNetworkPrevIcon]
Meter=Image
ImageName=#UiImages#left.png
ImageTint=#UiText#
X=(766 * #SettingsScale#)
Y=(433 * #SettingsScale#)
W=(16 * #SettingsScale#)
H=(16 * #SettingsScale#)

[StepNetworkNext]
Meter=Shape
X=(1018 * #SettingsScale#)
Y=(425 * #SettingsScale#)
Shape=#UiDot16_16_15# | Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure SettingsPage "Step('Network', 1)"]
ToolTipType=1
ToolTipText="Next network adapter"
Hex16_16_15=(16 * #SettingsScale#),(-0.8 * #SettingsScale#) | LineTo (30.55 * #SettingsScale#),(7.6 * #SettingsScale#) | LineTo (30.55 * #SettingsScale#),(24.4 * #SettingsScale#) | LineTo (16 * #SettingsScale#),(32.8 * #SettingsScale#) | LineTo (1.45 * #SettingsScale#),(24.4 * #SettingsScale#) | LineTo (1.45 * #SettingsScale#),(7.6 * #SettingsScale#) | ClosePath 1

[StepNetworkNextIcon]
Meter=Image
ImageName=#UiImages#right.png
ImageTint=#UiText#
X=(1026 * #SettingsScale#)
Y=(433 * #SettingsScale#)
W=(16 * #SettingsScale#)
H=(16 * #SettingsScale#)

;------------------------- Adapter speed -------------------------

[LabelSpeed]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(483 * #SettingsScale#)
Text="Adapter speed"

[UnitSpeed]
Meter=String
MeterStyle=UiText
X=(968 * #SettingsScale#)
Y=(483 * #SettingsScale#)
FontSize=(10.5 * #SettingsScale#)
FontColor=#UiDim#
StringAlign=RIGHTCENTER
Text="Mbps"

[BoxSpeed]
Meter=Shape
X=(978 * #SettingsScale#)
Y=(465 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(76 * #SettingsScale#),(36 * #SettingsScale#),(Min(18, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiField# | StrokeWidth 1 | Stroke Color #UiBorder#
LeftMouseUpAction=[!TextEdit:Focus InputSpeed]

[InputSpeed]
Meter=TextEdit
MeterStyle=UiInput
X=(1016 * #SettingsScale#)
Y=(473 * #SettingsScale#)
W=(56 * #SettingsScale#)
InitialText=#MaxAdapterSpeed#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables MaxAdapterSpeed "[$Input]" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset InputSpeed]
ToolTipType=1
ToolTipText="Your connection's top speed in Mbps. The Network gauge is full at this speed. Press Enter to save, or click away to cancel."

;------------------------------ GPU ------------------------------

[LabelGPU]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(525 * #SettingsScale#)
Text="GPU"

[StepGPUTrack]
Meter=Shape
X=(754 * #SettingsScale#)
Y=(507 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(300 * #SettingsScale#),(36 * #SettingsScale#),(Min(18, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiField# | StrokeWidth 1 | Stroke Color #UiBorder#

[StepGPUValue]
Meter=String
MeterStyle=UiText
X=(904 * #SettingsScale#)
Y=(525 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="#GPUSelection#"
W=(210 * #SettingsScale#)
H=(22 * #SettingsScale#)
ClipString=1
ToolTipType=1
ToolTipText="#GPUSelection#"

[StepGPUPrev]
Meter=Shape
X=(758 * #SettingsScale#)
Y=(509 * #SettingsScale#)
Shape=#UiDot16_16_15# | Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure SettingsPage "Step('GPU', -1)"]
ToolTipType=1
ToolTipText="Previous gpu"
Hex16_16_15=(16 * #SettingsScale#),(-0.8 * #SettingsScale#) | LineTo (30.55 * #SettingsScale#),(7.6 * #SettingsScale#) | LineTo (30.55 * #SettingsScale#),(24.4 * #SettingsScale#) | LineTo (16 * #SettingsScale#),(32.8 * #SettingsScale#) | LineTo (1.45 * #SettingsScale#),(24.4 * #SettingsScale#) | LineTo (1.45 * #SettingsScale#),(7.6 * #SettingsScale#) | ClosePath 1

[StepGPUPrevIcon]
Meter=Image
ImageName=#UiImages#left.png
ImageTint=#UiText#
X=(766 * #SettingsScale#)
Y=(517 * #SettingsScale#)
W=(16 * #SettingsScale#)
H=(16 * #SettingsScale#)

[StepGPUNext]
Meter=Shape
X=(1018 * #SettingsScale#)
Y=(509 * #SettingsScale#)
Shape=#UiDot16_16_15# | Fill Color 0,0,0,1 | StrokeWidth 0
LeftMouseUpAction=[!CommandMeasure SettingsPage "Step('GPU', 1)"]
ToolTipType=1
ToolTipText="Next gpu"
Hex16_16_15=(16 * #SettingsScale#),(-0.8 * #SettingsScale#) | LineTo (30.55 * #SettingsScale#),(7.6 * #SettingsScale#) | LineTo (30.55 * #SettingsScale#),(24.4 * #SettingsScale#) | LineTo (16 * #SettingsScale#),(32.8 * #SettingsScale#) | LineTo (1.45 * #SettingsScale#),(24.4 * #SettingsScale#) | LineTo (1.45 * #SettingsScale#),(7.6 * #SettingsScale#) | ClosePath 1

[StepGPUNextIcon]
Meter=Image
ImageName=#UiImages#right.png
ImageTint=#UiText#
X=(1026 * #SettingsScale#)
Y=(517 * #SettingsScale#)
W=(16 * #SettingsScale#)
H=(16 * #SettingsScale#)

;-------------------------- Disk drives --------------------------

[LabelDrives]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(567 * #SettingsScale#)
Text="Disk drives"

[BoxDrives]
Meter=Shape
X=(924 * #SettingsScale#)
Y=(549 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(130 * #SettingsScale#),(36 * #SettingsScale#),(Min(18, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiField# | StrokeWidth 1 | Stroke Color #UiBorder#
LeftMouseUpAction=[!TextEdit:Focus InputDrives]

[InputDrives]
Meter=TextEdit
MeterStyle=UiInput
X=(989 * #SettingsScale#)
Y=(557 * #SettingsScale#)
W=(110 * #SettingsScale#)
InitialText=#DiskDrives#
MaxLength=12
InputFilter=RegExp
InputRegExp=[A-Za-z]*
InputCase=Upper
OnSubmitAction=[!WriteKeyValue Variables DiskDrives "[$Input]" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\disk usage"]
OnDismissAction=[!TextEdit:Reset InputDrives]
ToolTipType=1
ToolTipText="The drives the Disk gauge steps through, by letter: CDE for C:, D: and E:. Click the gauge, or scroll on it, for the next drive. Press Enter to save, or click away to cancel."

;----------------------------- Scale -----------------------------

[LabelScale]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(609 * #SettingsScale#)
Text="Scale"

[BoxScale]
Meter=Shape
X=(978 * #SettingsScale#)
Y=(591 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(76 * #SettingsScale#),(36 * #SettingsScale#),(Min(18, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiField# | StrokeWidth 1 | Stroke Color #UiBorder#
LeftMouseUpAction=[!TextEdit:Focus InputScale]

[InputScale]
Meter=TextEdit
MeterStyle=UiInput
X=(1016 * #SettingsScale#)
Y=(599 * #SettingsScale#)
W=(56 * #SettingsScale#)
InitialText=#ScaleGauge#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables ScaleGauge "[$Input]" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset InputScale]
ToolTipType=1
ToolTipText="Size of every gauge. 1 is normal, 0.5 is half, 2 is double. Press Enter to save, or click away to cancel."

;------------------------ Find my hardware -----------------------

[LabelHardware]
Meter=String
MeterStyle=UiText
X=(238 * #SettingsScale#)
Y=(651 * #SettingsScale#)
Text="Missing a device?"

[ScriptButton]
Meter=Shape
X=(904 * #SettingsScale#)
Y=(633 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(150 * #SettingsScale#),(36 * #SettingsScale#),(Min(18, #UiRound#) * #SettingsScale#) | Extend Look
Look=Fill Color #UiField# | StrokeWidth 1 | Stroke Color #UiBorder#
LeftMouseUpAction=[!CommandMeasure HardwareScript "Run"][!EnableMeasure "MeasureCountdown"][!ShowMeterGroup LoadingAnimation][!Redraw]
ToolTipType=1
ToolTipText="Finds your CPU, GPU, RAM and network adapters again.#CRLF#Use it if a device is missing or you moved or renamed the skin folder."

[ScriptButtonText]
Meter=String
MeterStyle=UiText
X=(979 * #SettingsScale#)
Y=(651 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="Detect Hardware"

;-------------- What the adapter and GPU arrows pick -------------

[NetworkPick]
Measure=ActionTimer
ActionList1=Pick1
Pick1=[!WriteKeyValue Variables NetState "1" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net1Index#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net1Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net1IP#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net1Conn#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net1DNS#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
ActionList2=Pick2
Pick2=[!WriteKeyValue Variables NetState "2" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net2Index#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net2Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net2IP#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net2Conn#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net2DNS#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
ActionList3=Pick3
Pick3=[!WriteKeyValue Variables NetState "3" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net3Index#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net3Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net3IP#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net3Conn#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net3DNS#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
ActionList4=Pick4
Pick4=[!WriteKeyValue Variables NetState "4" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net4Index#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net4Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net4IP#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net4Conn#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net4DNS#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
ActionList5=Pick5
Pick5=[!WriteKeyValue Variables NetState "5" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net5Index#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net5Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net5IP#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net5Conn#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net5DNS#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
ActionList6=Pick6
Pick6=[!WriteKeyValue Variables NetState "6" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net6Index#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net6Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net6IP#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net6Conn#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net6DNS#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
DynamicVariables=1

[GPUPick]
Measure=ActionTimer
ActionList1=Pick1
Pick1=[!WriteKeyValue Variables GPUState "0" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "Combined GPUs" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#TotalVRAM#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]
ActionList2=Pick2
Pick2=[!WriteKeyValue Variables GPUState "1" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "#GPU1Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#VRAM1#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]
ActionList3=Pick3
Pick3=[!WriteKeyValue Variables GPUState "2" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "#GPU2Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#VRAM2#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]
ActionList4=Pick4
Pick4=[!WriteKeyValue Variables GPUState "3" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "#GPU3Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#VRAM3#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]
ActionList5=Pick5
Pick5=[!WriteKeyValue Variables GPUState "4" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "#GPU4Name#" "#@#Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#VRAM4#" "#@#Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]
DynamicVariables=1

;------ Shown while Detect Hardware looks for your hardware ------

[MeasureCountdown]
Measure=Loop
StartValue=9
EndValue=360
Increment=9
LoopCount=1
DynamicVariables=1
Disabled=1
;UpdateRate=25

[MeasureVisibility]
Measure=Calc
Formula=MeasureCountdown
IfEqualValue=360
IfEqualAction=[!HideMeterGroup LoadingAnimation][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\vram usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"][!Refresh]
DynamicVariables=1

[LoadingCard]
Meter=Shape
Group=LoadingAnimation
Hidden=1
X=(446 * #SettingsScale#)
Y=(300 * #SettingsScale#)
Shape=Rectangle 0.5,0.5,(400 * #SettingsScale#),(220 * #SettingsScale#),(Min(22, #UiRoundCard#) * #SettingsScale#) | Fill Color #UiCard# | StrokeWidth 1 | Stroke Color #UiBorder#
LeftMouseUpAction=[!Redraw]

[LoadingRing]
Meter=Shape
Group=LoadingAnimation
Hidden=1
X=(446 * #SettingsScale#)
Y=(300 * #SettingsScale#)
Shape=Path TrackPath | Fill Color 0,0,0,0 | StrokeWidth (9 * #SettingsScale#) | Stroke Color #UiTrack# | StrokeStartCap Round | StrokeEndCap Round
Shape2=Arc (158 * #SettingsScale#),(128 * #SettingsScale#),((200 * #SettingsScale#) + (48 * #SettingsScale#) * Sin(Rad(-119 + 238 * [MeasureCountdown] / 360))),((105 * #SettingsScale#) - (48 * #SettingsScale#) * Cos(Rad(-119 + 238 * [MeasureCountdown] / 360))),(48 * #SettingsScale#),(48 * #SettingsScale#),0,0,([MeasureCountdown] > 272 ? 1 : 0),1 | Fill Color 0,0,0,0 | StrokeWidth (9 * #SettingsScale#) | Stroke Color #UiAccent# | StrokeStartCap Round | StrokeEndCap Round
TrackPath=(158.02 * #SettingsScale#),(128.27 * #SettingsScale#) | ArcTo (241.98 * #SettingsScale#),(128.27 * #SettingsScale#),(48 * #SettingsScale#),(48 * #SettingsScale#),0,0,1
DynamicVariables=1

[LoadingText]
Meter=String
MeterStyle=UiText
X=(646 * #SettingsScale#)
Y=(482 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="Finding your hardware..."
Group=LoadingAnimation
Hidden=1

;------------------------ The page script ------------------------

; Choice: control|variable|values. Color: variable|name|skins to refresh|file|Auto kind.
[SettingsPage]
Measure=Script
ScriptFile=#@#Scripts\SettingsPage.lua
UpdateDivider=-1
Choice1=Style|ActiveStyle|Gauge|Honeycomb
Choice2=Source|DataSource|BuiltIn|Afterburner|HWiNFO
Step1=Network|NetState|1|#NetCount#|NetworkPick
Step2=GPU|GPUState|0|#GPUCount#|GPUPick
AutoText1=PvPercent1|FontColorPerct|PercentLevel1
AutoText2=PvPercent2|FontColorPerct|PercentLevel2
AutoText3=PvPercent3|FontColorPerct|PercentLevel3
AutoText4=PvPercent4|FontColorPerct|PercentLevel4
AutoText5=PvPercent5|FontColorPerct|PercentLevel1
AutoText6=PvTemp|FontColorTemp|TempLevel2
AutoText7=PvNetPing|FontColorPing|TempLevel1|ActiveStyle|Honeycomb
AutoTint1=PvCPUArcImage|RingColorPerct|PercentLevel1|ActiveStyle|Gauge
AutoTint2=PvCPUBack|RingColorPerct|PercentLevel1|ActiveStyle|Honeycomb
AutoTint3=PvRAMArcImage|RingColorPerct|PercentLevel2|ActiveStyle|Gauge
AutoTint4=PvRAMBack|RingColorPerct|PercentLevel2|ActiveStyle|Honeycomb
AutoTint5=PvGPUArcImage|RingColorPerct|PercentLevel3|ActiveStyle|Gauge
AutoTint6=PvGPUBack|RingColorPerct|PercentLevel3|ActiveStyle|Honeycomb
AutoTint7=PvDiskArcImage|RingColorPerct|PercentLevel4|ActiveStyle|Gauge
AutoTint8=PvDiskBack|RingColorPerct|PercentLevel4|ActiveStyle|Honeycomb
AutoTint9=PvBatteryArcImage|RingColorPerct|PercentLevel1|ActiveStyle|Gauge
AutoTint10=PvBatteryBack|RingColorPerct|PercentLevel1|ActiveStyle|Honeycomb
AutoTint11=PvCPUTempArcImage|RingColorTemp|TempLevel2|ActiveStyle|Gauge
AutoTint12=PvCPUTempBack|RingColorTemp|TempLevel2|ActiveStyle|Honeycomb
AutoTint13=PvNetBack|RingColorTemp|TempLevel1|ActiveStyle|Honeycomb

;------------------------ Restore defaults -----------------------

[PageDefaults]
@includeDefaults=#SKINSPATH##ROOTCONFIG#\Settings\Defaults\Default.inc
