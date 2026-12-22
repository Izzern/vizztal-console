;=================================================================
;------------------ Shared preset color pop-up ------------------
;=================================================================
; Included at the end of each Style panel that has color boxes, so it draws
; on top. Clicking a color chip sets PickVar to that setting, moves this
; pop-up under (or above) the chip and shows it. The panel's [Variables] sets
; PickFile (where to save) and PickRefresh (what to refresh). The Auto row is
; only shown for settings that can follow the gauge level ([MeasureColor]).

[ColorPopBG]
Meter=Shape
Group=ColorPop
X=0
Y=0
Shape=Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1

[ColorPop1]
Meter=Shape
Group=ColorPop
X=(6 * #SettingsScale#)r
Y=(6 * #SettingsScale#)r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 255,0,0 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "255,0,0" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="Red (255,0,0)"

[ColorPop2]
Meter=Shape
Group=ColorPop
X=(24 * #SettingsScale#)r
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 255,140,0 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "255,140,0" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="Orange (255,140,0)"

[ColorPop3]
Meter=Shape
Group=ColorPop
X=(24 * #SettingsScale#)r
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 255,220,0 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "255,220,0" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="Yellow (255,220,0)"

[ColorPop4]
Meter=Shape
Group=ColorPop
X=(24 * #SettingsScale#)r
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 0,200,80 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "0,200,80" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="Green (0,200,80)"

[ColorPop5]
Meter=Shape
Group=ColorPop
X=(-72 * #SettingsScale#)r
Y=(24 * #SettingsScale#)r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 0,200,255 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "0,200,255" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="Cyan (0,200,255)"

[ColorPop6]
Meter=Shape
Group=ColorPop
X=(24 * #SettingsScale#)r
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 40,80,255 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "40,80,255" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="Blue (40,80,255)"

[ColorPop7]
Meter=Shape
Group=ColorPop
X=(24 * #SettingsScale#)r
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 160,60,255 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "160,60,255" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="Purple (160,60,255)"

[ColorPop8]
Meter=Shape
Group=ColorPop
X=(24 * #SettingsScale#)r
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 255,255,255 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "255,255,255" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="White (255,255,255)"

;Auto: follow the gauge's level colors, as the shipped defaults do.
;The Auto chips set this icon's four colors to their own level colors.
[ColorPopAuto]
Meter=Shape
Group=ColorPop | ColorPopAuto
X=(-72 * #SettingsScale#)r
Y=(24 * #SettingsScale#)r
Shape=Rectangle 0,0,(92 * #SettingsScale#),(22 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #InputFill# | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "[*MeasureColor*]" "#PickFile#"]#PickRefresh#
ToolTipType=1
ToolTipText="Auto: the color follows the gauge level"

[ColorPopAutoIcon]
Meter=Shape
Group=ColorPop | ColorPopAuto
X=(4 * #SettingsScale#)r
Y=(4 * #SettingsScale#)r
Shape=Rectangle 0,0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color 0,200,80 | StrokeWidth 0
Shape2=Rectangle (7 * #SettingsScale#),0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color 255,220,0 | StrokeWidth 0
Shape3=Rectangle 0,(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color 255,140,0 | StrokeWidth 0
Shape4=Rectangle (7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color 255,0,0 | StrokeWidth 0
Shape5=Rectangle 0,0,(14 * #SettingsScale#),(14 * #SettingsScale#),(3 * #SettingsScale#) | Fill Color 0,0,0,0 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "[*MeasureColor*]" "#PickFile#"]#PickRefresh#

[ColorPopAutoText]
Meter=String
Group=ColorPop | ColorPopAuto
FontColor=#ListText#
FontFace=#FontFace#
FontSize=(9 * #SettingsScale#)
StringAlign=LEFTCENTER
StringStyle=BOLD
AntiAlias=1
X=(20 * #SettingsScale#)r
Y=(7 * #SettingsScale#)r
Text="Auto (level)"
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup ColorPop][!WriteKeyValue Variables "#PickVar#" "[*MeasureColor*]" "#PickFile#"]#PickRefresh#
