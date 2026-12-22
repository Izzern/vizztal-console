[Variables]
; Shared preset color pop-up (Settings\ColorPopup.inc): which setting it
; writes (set by the color chips), where it saves and what it refreshes.
PickVar=BarColor
PickFile=#@#Visualizer\Settings\VariablesUser.user.inc
PickRefresh=[!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
; Your own background pictures go in this folder (Open Folder button below)
BGFolder=#@#Visualizer\Backgrounds\
; Defaults for settings files written before these existed
BGType=Image
FillType=Classic
; The wash over options that are not in use, for light (0) and dark (1) mode
Wash0=255,255,255,160
Wash1=20,20,20,150
@includeHardware=#@#Gauges\Settings\VariablesHardware.inc
@includeUserVars=#@#Visualizer\Settings\VariablesUser.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc
@includeDefaults=#SKINSPATH##ROOTCONFIG#\Settings\Defaults\Default.inc

[SelectionFrame]
Meter=Image
ImageName=#@#Visualizer\Settings\Panels\Index_4-3.png
GrayScale=1
ImageTint=#ColorTint#,#FrameAlpha#
Y=#SelectionFrameY#
H=#SelectionFrameH#
W=#SelectionFrameW#
AntiAlias=1

[TabSystem] 
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=#SideTabX#
Y=#SideTabY#
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Visualizer\Settings\Panels\VisualizerSystem" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r
;LeftMouseUpAction=[!WriteKeyValue Variables Selection "Visualizer\Settings\Panels\VisualizerStyle" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

;=================================================================
; Three sections, each one band with a heading, like the other Style pages:
; Background, Fill & Bars and Reflection. Everything saves to VariablesUser.user.inc.
; Options that are not in use are dimmed by a wash (the Off group) that
; BGPicker.lua shows; hover it to see why.
;=================================================================

[];===============================================================
;-------------------------- Background ---------------------------
;=================================================================

[BackgroundContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(215 * #SettingsScale#) | Extend Odd
X=0
Y=(0 * #SettingsScale#)
Odd=#Odd#

[BackgroundTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(10 * #SettingsScale#)
Text="Background:"
AntiAlias=1

[BackgroundInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(13 * #SettingsScale#)
Text="What sits behind the Visualizer, at the Opacity you set."
AntiAlias=1

[BGSelectionText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(50 * #SettingsScale#)
Text="Type"
AntiAlias=1

[BGTypeLabel] ;The background type as shown: Color reads Solid Color, Image reads Picture
Measure=String
String=#BGType#
RegExpSubstitute=1
Substitute="^Color$":"Solid Color","^Image$":"Picture"
UpdateDivider=-1

[BGDropDown]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=(#ContainerSelectionX# + (190 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"][!HideMeterGroup "FillDrop"]#HideTips#[!ToggleMeterGroup "BGDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="What sits behind the Visualizer: nothing, one color or a picture."

[BGDropDownText]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=LEFTCENTER
X=([BGDropDown:X] + (12 * #SettingsScale#))
Y=([BGDropDown:Y] + (15 * #SettingsScale#))
MeasureName=BGTypeLabel
Text="%1"
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"][!HideMeterGroup "FillDrop"]#HideTips#[!ToggleMeterGroup "BGDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="What sits behind the Visualizer: nothing, one color or a picture."

[BGDropDownCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([BGDropDown:X] + (105 * #SettingsScale#))
Y=([BGDropDown:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"][!HideMeterGroup "FillDrop"]#HideTips#[!ToggleMeterGroup "BGDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="What sits behind the Visualizer: nothing, one color or a picture."

[BGOpacityText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(50 * #SettingsScale#)
Text="Opacity (%)"
AntiAlias=1

[MeterBGOpacity]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(45 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBGOpacityValue]

[MeterBGOpacityValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(567 * #SettingsScale#)
Y=(50 * #SettingsScale#)
InitialText=#BGOpacity#
W=(80 * #SettingsScale#)
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables BGOpacity "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterBGOpacityValue]
AntiAlias=1
ToolTipType=1
ToolTipText="How solid the background color or picture is: 0 is clear, 100 is solid. Click to edit. Press Enter to save, or click away to cancel."

[BGPictureText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(93 * #SettingsScale#)
Text="Picture"
AntiAlias=1

[PicTargetBG]
Meter=Shape
Container=ContainerSelection
Group=PicSwitch | Tips
X=(40 * #SettingsScale#)
Y=(121 * #SettingsScale#)
Shape=Rectangle 0,0,(84 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
Hidden=1
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGPicker "Target('BG')"]
ToolTipType=1
ToolTipText="Edit the background picture. Both the background and the fill use a picture."

[PicTargetBGText]
Meter=String
Container=ContainerSelection
Group=PicSwitch | Tips
MeterStyle=DisplayStyle
StringAlign=CENTERCENTER
X=(82.0 * #SettingsScale#)
Y=(136 * #SettingsScale#)
Text="Background"
Hidden=1
AntiAlias=1
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGPicker "Target('BG')"]
ToolTipType=1
ToolTipText="Edit the background picture. Both the background and the fill use a picture."

[PicTargetFill]
Meter=Shape
Container=ContainerSelection
Group=PicSwitch | Tips
X=(128 * #SettingsScale#)
Y=(121 * #SettingsScale#)
Shape=Rectangle 0,0,(50 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
Hidden=1
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGPicker "Target('Fill')"]
ToolTipType=1
ToolTipText="Edit the picture the bars show (Picture fill). Both the background and the fill use a picture."

[PicTargetFillText]
Meter=String
Container=ContainerSelection
Group=PicSwitch | Tips
MeterStyle=DisplayStyle
StringAlign=CENTERCENTER
X=(153.0 * #SettingsScale#)
Y=(136 * #SettingsScale#)
Text="Fill"
Hidden=1
AntiAlias=1
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGPicker "Target('Fill')"]
ToolTipType=1
ToolTipText="Edit the picture the bars show (Picture fill). Both the background and the fill use a picture."

; Lists the Backgrounds folder, and shows the Windows file picker. RunCommand ships with Rainmeter.

[BGListCmd]
Measure=Plugin
Plugin=RunCommand
Program=powershell.exe
Parameter=-NoProfile -NonInteractive -Command Get-ChildItem -LiteralPath '#BGFolder#' -File | Where-Object { $_.Extension -match '^[.](png|jpe?g|bmp)$' } | Sort-Object Name | ForEach-Object { $_.Name }
State=Hide
OutputType=UTF8
Timeout=10000
FinishAction=[!CommandMeasure BGPicker "SetList()"]

[BGBrowseCmd]
Measure=Plugin
Plugin=RunCommand
Program=powershell.exe
Parameter=-NoProfile -STA -Command Add-Type -AssemblyName System.Windows.Forms; $f = New-Object System.Windows.Forms.Form -Property @{TopMost = $true}; $d = New-Object System.Windows.Forms.OpenFileDialog; $d.Title = 'Pick a Visualizer background picture'; $d.Filter = 'Pictures|*.png;*.jpg;*.jpeg;*.bmp'; $d.InitialDirectory = '#BGFolder#'; if ($d.ShowDialog($f) -eq 'OK') { $d.FileName }
State=Hide
OutputType=UTF8
FinishAction=[!CommandMeasure BGPicker "Browsed()"]

[BGPicker] ;Steps through the folder, handles Browse, shows the preview and name, dims options not in use
Measure=Script
ScriptFile=#@#Visualizer\Scripts\BGPicker.lua
UpdateDivider=-1

[BGPrev]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(105 * #SettingsScale#)
Shape=Rectangle 0,0,(24 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGPicker "Step(-1)"]
ToolTipType=1
ToolTipText="Previous picture in the Backgrounds folder"

[BGPrevText]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=CENTERCENTER
X=(202.0 * #SettingsScale#)
Y=(120 * #SettingsScale#)
Text="[\x25C2]"
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGPicker "Step(-1)"]
AntiAlias=1
ToolTipType=1
ToolTipText="Previous picture in the Backgrounds folder"

[BGPreview]
Meter=Image
Group=Tips
Container=ContainerSelection
ImageName=#BGImage#
X=(218 * #SettingsScale#)
Y=(88 * #SettingsScale#)
W=(112 * #SettingsScale#)
H=(63 * #SettingsScale#)
PreserveAspectRatio=2
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGBrowseCmd "Run"]
ToolTipType=1
ToolTipText="The picture in use. Click to browse for another."

[BGPreviewFrame]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(218 * #SettingsScale#)
Y=(88 * #SettingsScale#)
Shape=Rectangle 0,0,(112 * #SettingsScale#),(63 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 1 | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGBrowseCmd "Run"]
ToolTipType=1
ToolTipText="The picture in use. Click to browse for another."

[BGNext]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(334 * #SettingsScale#)
Y=(105 * #SettingsScale#)
Shape=Rectangle 0,0,(24 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGPicker "Step(1)"]
ToolTipType=1
ToolTipText="Next picture in the Backgrounds folder"

[BGNextText]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=CENTERCENTER
X=(346.0 * #SettingsScale#)
Y=(120 * #SettingsScale#)
Text="[\x25B8]"
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGPicker "Step(1)"]
AntiAlias=1
ToolTipType=1
ToolTipText="Next picture in the Backgrounds folder"

[BGPictureName] ;Up to 40 characters; the full path is in the tooltip
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=LEFT
X=(368 * #SettingsScale#)
Y=(92 * #SettingsScale#)
W=(272 * #SettingsScale#)
ClipString=1
Text=""
AntiAlias=1
DynamicVariables=1
ToolTipType=1
ToolTipText=""

[BGBrowse]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(368 * #SettingsScale#)
Y=(121 * #SettingsScale#)
Shape=Rectangle 0,0,(90 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGBrowseCmd "Run"]
ToolTipType=1
ToolTipText="Pick a picture from anywhere on your PC."

[BGBrowseText]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=CENTERCENTER
X=(413.0 * #SettingsScale#)
Y=(136 * #SettingsScale#)
Text="Browse..."
LeftMouseUpAction=#CloseDropDowns#[!CommandMeasure BGBrowseCmd "Run"]
AntiAlias=1
ToolTipType=1
ToolTipText="Pick a picture from anywhere on your PC."

[BGOpenFolder]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(464 * #SettingsScale#)
Y=(121 * #SettingsScale#)
Shape=Rectangle 0,0,(70 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#["#BGFolder#"]
ToolTipType=1
ToolTipText="Open the Backgrounds folder. Pictures you add there show up with the arrows."

[BGOpenFolderText]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=CENTERCENTER
X=(499.0 * #SettingsScale#)
Y=(136 * #SettingsScale#)
Text="Folder"
LeftMouseUpAction=#CloseDropDowns#["#BGFolder#"]
AntiAlias=1
ToolTipType=1
ToolTipText="Open the Backgrounds folder. Pictures you add there show up with the arrows."

[BGColorRGBText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(170 * #SettingsScale#)
Text="Solid Color"
AntiAlias=1

[MeterBGColorRGB]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(165 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBGColorRGBValue]

[ChipBGColorRGB] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(170 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #BGColorRGB# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "BGColorRGB"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (196 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterBGColorRGBValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(170 * #SettingsScale#)
InitialText=#BGColorRGB#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables BGColorRGB "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterBGColorRGBValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The background color, when the Type is Solid Color. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[];===============================================================
;-------------------------- Fill & Bars --------------------------
;=================================================================

[BarsContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(255 * #SettingsScale#) | Extend Even
X=0
Y=(215 * #SettingsScale#)
Even=#Even#

[BarsTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(225 * #SettingsScale#)
Text="Fill & Bars:"
AntiAlias=1

[BarsInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(228 * #SettingsScale#)
Text="How it is colored, and its size. Press Enter to save a value."
AntiAlias=1

[FillSelectionText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(265 * #SettingsScale#)
Text="Fill"
AntiAlias=1

[FillTypeLabel] ;The fill as shown
Measure=String
String=#FillType#
UpdateDivider=-1

[FillDropDown]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=(#ContainerSelectionX# + (190 * #SettingsScale#))
Y=(#ContainerSelectionY# + (260 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"][!HideMeterGroup "BGDrop"]#HideTips#[!ToggleMeterGroup "FillDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How the Visualizer is colored: one color, the gradient, the picture or a rainbow."

[FillDropDownText]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=LEFTCENTER
X=([FillDropDown:X] + (12 * #SettingsScale#))
Y=([FillDropDown:Y] + (15 * #SettingsScale#))
MeasureName=FillTypeLabel
Text="%1"
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"][!HideMeterGroup "BGDrop"]#HideTips#[!ToggleMeterGroup "FillDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How the Visualizer is colored: one color, the gradient, the picture or a rainbow."

[FillDropDownCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([FillDropDown:X] + (105 * #SettingsScale#))
Y=([FillDropDown:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"][!HideMeterGroup "BGDrop"]#HideTips#[!ToggleMeterGroup "FillDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How the Visualizer is colored: one color, the gradient, the picture or a rainbow."

[BarColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(265 * #SettingsScale#)
Text="Main Color"
AntiAlias=1

[MeterBarColor]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(260 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBarColorValue]

[ChipBarColor] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(265 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #BarColor# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "BarColor"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (291 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterBarColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(265 * #SettingsScale#)
InitialText=#BarColor#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables BarColor "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterBarColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The bars and the Peaks area with the Solid fill, and the Wave. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[GradientTopText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(305 * #SettingsScale#)
Text="Gradient Top"
AntiAlias=1

[MeterGradientTop]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(300 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterGradientTopValue]

[ChipGradientTop] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(305 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #GradientTop# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "GradientTop"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (331 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterGradientTopValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(305 * #SettingsScale#)
InitialText=#GradientTop#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables GradientTop "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterGradientTopValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Top of the Gradient fill (loudest, on the Spectrogram). Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[GradientMiddleText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(305 * #SettingsScale#)
Text="Gradient Middle"
AntiAlias=1

[MeterGradientMiddle]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(300 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterGradientMiddleValue]

[ChipGradientMiddle] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(305 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #GradientMiddle# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "GradientMiddle"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (331 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterGradientMiddleValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(305 * #SettingsScale#)
InitialText=#GradientMiddle#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables GradientMiddle "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterGradientMiddleValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Middle of the Gradient fill. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[GradientBottomText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(345 * #SettingsScale#)
Text="Gradient Bottom"
AntiAlias=1

[MeterGradientBottom]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(340 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterGradientBottomValue]

[ChipGradientBottom] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(345 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #GradientBottom# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "GradientBottom"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (371 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterGradientBottomValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(345 * #SettingsScale#)
InitialText=#GradientBottom#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables GradientBottom "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterGradientBottomValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Bottom of the Gradient fill (quietest, on the Spectrogram). Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[StrokeColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(345 * #SettingsScale#)
Text="Peak Line"
AntiAlias=1

[MeterStrokeColor]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(340 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterStrokeColorValue]

[ChipStrokeColor] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(345 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #StrokeColor# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "StrokeColor"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (371 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterStrokeColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(345 * #SettingsScale#)
InitialText=#StrokeColor#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables StrokeColor "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterStrokeColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The line along the top of the Peaks style, and the settings gear. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[BarWidthText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(385 * #SettingsScale#)
Text="Width"
AntiAlias=1

[MeterBarWidth]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(380 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBarWidthValue]

[MeterBarWidthValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(247 * #SettingsScale#)
Y=(385 * #SettingsScale#)
InitialText=#BarWidth#
W=(80 * #SettingsScale#)
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables BarWidth "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterBarWidthValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Width of each bar. Click to edit. Press Enter to save, or click away to cancel."

[BarHeightText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(385 * #SettingsScale#)
Text="Height"
AntiAlias=1

[MeterBarHeight]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(380 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBarHeightValue]

[MeterBarHeightValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(567 * #SettingsScale#)
Y=(385 * #SettingsScale#)
InitialText=#BarHeight#
W=(80 * #SettingsScale#)
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables BarHeight "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterBarHeightValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Height of the Visualizer. Click to edit. Press Enter to save, or click away to cancel."

[BarSpacingXText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(425 * #SettingsScale#)
Text="Spacing"
AntiAlias=1

[MeterBarSpacingX]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(420 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBarSpacingXValue]

[MeterBarSpacingXValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(247 * #SettingsScale#)
Y=(425 * #SettingsScale#)
InitialText=#BarSpacingX#
W=(80 * #SettingsScale#)
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables BarSpacingX "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterBarSpacingXValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Gap between bars. Click to edit. Press Enter to save, or click away to cancel."

[AlphaUserText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(425 * #SettingsScale#)
Text="Alpha (0-100)"
AntiAlias=1

[MeterAlphaUser]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(420 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterAlphaUserValue]

[MeterAlphaUserValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(567 * #SettingsScale#)
Y=(425 * #SettingsScale#)
InitialText=#AlphaUser#
W=(80 * #SettingsScale#)
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables AlphaUser "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterAlphaUserValue]
AntiAlias=1
ToolTipType=1
ToolTipText="How solid the reflection and the Wave are. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;--------------------------- Reflection --------------------------
;=================================================================

[ReflectionContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(135 * #SettingsScale#) | Extend Odd
X=0
Y=(470 * #SettingsScale#)
Odd=#Odd#

[ReflectionTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(480 * #SettingsScale#)
Text="Reflection:"
AntiAlias=1

[ReflectionInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(483 * #SettingsScale#)
Text="The mirror image under Spectrum and Peaks."
AntiAlias=1

[ReflectionShowText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(520 * #SettingsScale#)
Text="Show"
AntiAlias=1

[ReflectionBox]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(515 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgH#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
ToolTipType=1
ToolTipText="Show the mirror image under Spectrum and Peaks. Click to turn it on or off."

[ReflectionOn] ;Shown when the reflection is on; click turns it off
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=CENTERCENTER
X=(205 * #SettingsScale#)
Y=(530 * #SettingsScale#)
Text="[\x2713]"
W=#BoxValueLgH#
H=#BoxValueLgH#
Hidden=(1 - #Reflection#)
AntiAlias=1
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables Reflection "0" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
ToolTipType=1
ToolTipText="Show the mirror image under Spectrum and Peaks. Click to turn it on or off."

[ReflectionOff] ;Shown when the reflection is off; click turns it on
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(515 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgH#,#BoxValueLgH# | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=#Reflection#
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables Reflection "1" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
ToolTipType=1
ToolTipText="Show the mirror image under Spectrum and Peaks. Click to turn it on or off."

[PercentBottomText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(520 * #SettingsScale#)
Text="Amount (%)"
AntiAlias=1

[MeterPercentBottom]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(515 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterPercentBottomValue]

[MeterPercentBottomValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(567 * #SettingsScale#)
Y=(520 * #SettingsScale#)
InitialText=#PercentBottom#
W=(80 * #SettingsScale#)
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables PercentBottom "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterPercentBottomValue]
AntiAlias=1
ToolTipType=1
ToolTipText="How much of the reflection shows. Click to edit. Press Enter to save, or click away to cancel."

[ReflectionColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(560 * #SettingsScale#)
Text="Color"
AntiAlias=1

[MeterReflectionColor]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(555 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterReflectionColorValue]

[ChipReflectionColor] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(560 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #ReflectionColor# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "ReflectionColor"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (498 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterReflectionColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(560 * #SettingsScale#)
InitialText=#ReflectionColor#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables ReflectionColor "[$Input]" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
OnDismissAction=[!TextEdit:Reset MeterReflectionColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The reflection's color, with the Solid and Picture fills. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[ReflectionColorSame]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(360 * #SettingsScale#)
Y=(555 * #SettingsScale#)
Shape=Rectangle 0,0,(115 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables ReflectionColor "#*BarColor*#" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
ToolTipType=1
ToolTipText="Make the reflection the same color as the bars."

[ReflectionColorSameText]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=CENTERCENTER
X=(417.5 * #SettingsScale#)
Y=(570 * #SettingsScale#)
Text="Same as Bars"
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables ReflectionColor "#*BarColor*#" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Visualizer"]
AntiAlias=1
ToolTipType=1
ToolTipText="Make the reflection the same color as the bars."

;------------------- Washes over options not in use -------------------
; Drawn over the rows above. BGPicker.lua shows the ones that apply.

[OffOpacity]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(352 * #SettingsScale#)
Y=(38 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Not in use. Pick a background Type first."

[OffPicture]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(32 * #SettingsScale#)
Y=(84 * #SettingsScale#)
Shape=Rectangle 0,0,(616 * #SettingsScale#),(71 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Not in use. Set the background Type to Picture, or Fill to Picture (Spectrum and Peaks), to use a picture."

[OffSolidColor]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(32 * #SettingsScale#)
Y=(158 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Not in use. Set the background Type to Solid Color."

[OffFill]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(32 * #SettingsScale#)
Y=(253 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="The Wave always uses the Main Color."

[OffGradientTop]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(32 * #SettingsScale#)
Y=(293 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Not in use. Set Fill to Gradient."

[OffGradientMiddle]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(352 * #SettingsScale#)
Y=(293 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Not in use. Set Fill to Gradient."

[OffGradientBottom]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(32 * #SettingsScale#)
Y=(333 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Not in use. Set Fill to Gradient."

[OffPeakLine]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(352 * #SettingsScale#)
Y=(333 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Only the Peaks style draws a line. Pick Peaks on the System tab to use it."

[OffReflection]
Meter=Shape
Container=ContainerSelection
Group=Off | Tips
X=(32 * #SettingsScale#)
Y=(508 * #SettingsScale#)
Shape=Rectangle 0,0,(616 * #SettingsScale#),(90 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Only Spectrum and Peaks have a reflection."

;------------------------ BG list ------------------------

[BGDropDownBox]
Meter=Shape
Group=BGDrop
X=([BGDropDown:X])
Y=([BGDropDown:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,#BoxValueLgW#,(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[BGDropNone]
Meter=String
MeterStyle=DropDownItemStyle
Group=BGDrop
W=(91 * #SettingsScale#)
X=([BGDropDownBox:X])
Y=([BGDropDownBox:Y] + (15 * #SettingsScale#))
Text="None"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables BGType "None" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "BGDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Nothing behind the Visualizer."

[BGDropColor]
Meter=String
MeterStyle=DropDownItemStyle
Group=BGDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Solid Color"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables BGType "Color" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "BGDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="One color behind the Visualizer, at the Opacity you set."

[BGDropImage]
Meter=String
MeterStyle=DropDownItemStyle
Group=BGDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Picture"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables BGType "Image" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "BGDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="A picture behind the Visualizer, at the Opacity you set."

;------------------------ Fill list ------------------------

[FillDropDownBox]
Meter=Shape
Group=FillDrop
X=([FillDropDown:X])
Y=([FillDropDown:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,#BoxValueLgW#,(120 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[FillDropSolid]
Meter=String
MeterStyle=DropDownItemStyle
Group=FillDrop
W=(91 * #SettingsScale#)
X=([FillDropDownBox:X])
Y=([FillDropDownBox:Y] + (15 * #SettingsScale#))
Text="Solid"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FillType "Solid" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "FillDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The Main Color."

[FillDropGradient]
Meter=String
MeterStyle=DropDownItemStyle
Group=FillDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Gradient"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FillType "Gradient" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "FillDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The three gradient colors, bottom to top. The Spectrogram uses them from quiet to loud."

[FillDropPicture]
Meter=String
MeterStyle=DropDownItemStyle
Group=FillDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Picture"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FillType "Picture" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "FillDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="A picture shows through the bars. Spectrum and Peaks only."

[FillDropClassic]
Meter=String
MeterStyle=DropDownItemStyle
Group=FillDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Classic"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FillType "Classic" "#@#Visualizer\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "FillDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="A rainbow, blue for quiet to red for loud."

[ColorPopupInclude]
@IncludeColorPopup=#@#Settings\ColorPopup.inc
