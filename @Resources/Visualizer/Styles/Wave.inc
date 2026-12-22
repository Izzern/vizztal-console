[Variables]
@includeVariablesUser=#@#Visualizer\Settings\VariablesUser.inc
@includeVariablesVisualizer=#@#Visualizer\Settings\VariablesVisualizer.inc

; The background (BGType): None, a solid color or the picture, both at BGOpacity
[BGFill]
Meter=Shape
Shape=Rectangle 0,0,#SpectrogramW#,#BarHeight# | StrokeWidth 0 | Extend BGFill#BGType#
BGFillNone=Fill Color 0,0,0,0
BGFillColor=Fill Color #BGColor#
BGFillImage=Fill Color 0,0,0,0
UpdateDivider=-1

[BGImage]
Meter=Image
ImageName=#BGImage#
Hidden=[#BackHidden[#BGType]]
ImageAlpha=#BGImageAlpha#
W=#SpectrogramW#
H=#BarHeight#
PreserveAspectRatio=2
UpdateDivider=-1

[MeasureWaveform]
Measure=Plugin
Plugin=AudioAnalyzer
Type=child
Parent=WaveAnalyzer
StringValue=Info
InfoRequest=HandlerInfo, Channel Auto | HandlerName Waveform | Data File

[Wave]
Meter=Image
MeasureName=MeasureWaveform

[SettingsGear]
Meter=Image
ImageName=#@#Visualizer\Icons\Gears
GrayScale=1
ImageTint=#StrokeColor#
H=(20 * #ScaleVis#)
X=0
Y=(#BarHeight# - (22 * #ScaleVis#))
LeftMouseUpAction=[!ToggleConfig "#ROOTCONFIG#\Settings" "Settings.ini"]
