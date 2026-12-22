[Variables]
@includeHardware=#@#Gauges\Settings\VariablesHardware.inc
@includeUserVars=#@#Visualizer\Settings\VariablesUser.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc
@includeDefaults=#SKINSPATH##ROOTCONFIG#\Settings\Defaults\Default.inc

[SelectionFrame]
Meter=Image
ImageName=#@#Visualizer\Settings\Panels\Index_4-1.png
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
;LeftMouseUpAction=[!WriteKeyValue Variables Selection "Visualizer\Settings\Panels\VisualizerSystem" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Visualizer\Settings\Panels\VisualizerStyle" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[];===============================================================
;----------------------------- Scale -----------------------------
;=================================================================
; Same place and layout as the Scale row on the Gauges, FPS and Clock pages.
[ScaleContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH# | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
X=0
Y=0

Odd=#Odd#

[ScaleText] ;Scale Title
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=#TitleY#r
Text="Scale:"
AntiAlias=1

[InstructionScale] ;Instruction Text
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=(55 * #SettingsScale#)r
Y=#Spacing3#r
Text="Type a value and press Enter. Use a leading zero#CRLF#for values under 1, e.g. 0.5."
AntiAlias=1

[MeterScale] ;Input Box
Meter=Shape
Container=ContainerSelection
X=(480 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterScaleValue]

[MeterScaleValue] ;Current Scale
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
InitialText=#ScaleVis#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables ScaleVis "[$Input]" "#@#\Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\visualizer"]
OnDismissAction=[!TextEdit:Reset MeterScaleValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Size of the Visualizer. 1 is normal. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;---------------------- Visualizer Selection ---------------------
;=================================================================
[VisualizerContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH# | Fill Color 100,100,255,255 | Stroke Color 0,0,0,0 | Extend Even
Y=#ContainerScaleH#
Even=#Even#

[VisualizerSelectionText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(#ContainerScaleH# + (24 * #SettingsScale#))
Text="Visualizer Selection:"
AntiAlias=1

[VisDropDown]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,(180 * #SettingsScale#),(30 * #SettingsScale#),#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=([VisualizerSelectionText:X] + (200 * #SettingsScale#))
Y=[VisualizerSelectionText:Y]
DynamicVariables=1
LeftMouseUpAction=#HideTips#[!ToggleMeterGroup "VisDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How the music is drawn. Hover an option to see what it looks like."

[VisDropDownText]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
X=([VisualizerSelectionText:X] + (280 * #SettingsScale#))
Y=(15 * #SettingsScale#)r
W=(130 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="#Selection#"
ClipString=1
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=#HideTips#[!ToggleMeterGroup "VisDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How the music is drawn. Hover an option to see what it looks like."

[VisDropDownCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([VisDropDown:X] + (168 * #SettingsScale#))
Y=([VisDropDown:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=#HideTips#[!ToggleMeterGroup "VisDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How the music is drawn. Hover an option to see what it looks like."

[SpectrumScript]
Measure=Script
ScriptFile=#@#Visualizer\Scripts\CreateSpectrum.lua
BandsCount=#Bands#
UpdateDivider=-1
DynamicVariables=1

[PeaksScript]
Measure=Script
ScriptFile=#@#Visualizer\Scripts\CreatePeaks.lua
BandsCount=#Bands#
UpdateDivider=-1
DynamicVariables=1

[];===============================================================
;----------------------------- Bands -----------------------------
;=================================================================
[BandsContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH# | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
X=0
Y=(#ContainerScaleH# * 2)

Odd=#Odd#

[BandsText] ;Bands Title
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=((#ContainerScaleH# * 2) + (24 * #SettingsScale#))
Text="Bands (1-64):"
AntiAlias=1

[MeterBands] ;Input Box
Meter=Shape
Container=ContainerSelection
X=(200 * #SettingsScale#)r
Y=(-5 * #SettingsScale#)r
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBandsValue]

[MeterBandsValue] ;Current Bands
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
InitialText=#Bands#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables Bands "[$Input]" "#@#\Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\visualizer"]
OnDismissAction=[!TextEdit:Reset MeterBandsValue]
AntiAlias=1
ToolTipType=1
ToolTipText="How many bars or points to draw, 1 to 64. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;----------------------------- FqMin -----------------------------
;=================================================================
[FreqMinContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH# | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Even
X=0
Y=(#ContainerScaleH# * 3)

Even=#Even#

[FreqMinText] ;FreqMin Title
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=((#ContainerScaleH# * 3) + (24 * #SettingsScale#))
Text="Min Frequency (Hz):"
AntiAlias=1

[MeterFreqMin] ;Input Box
Meter=Shape
Container=ContainerSelection
X=(200 * #SettingsScale#)r
Y=(-5 * #SettingsScale#)r
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFreqMinValue]

[MeterFreqMinValue] ;Current FreqMin
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
InitialText=#FreqMin#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables FreqMin "[$Input]" "#@#\Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\visualizer"]
OnDismissAction=[!TextEdit:Reset MeterFreqMinValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Lowest pitch shown, in Hz. 20 is the deepest bass you can hear. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;----------------------------- FqMax -----------------------------
;=================================================================
[FreqMaxContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH# | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
X=0
Y=(#ContainerScaleH# * 4)

Odd=#Odd#

[FreqMaxText] ;FreqMax Title
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=((#ContainerScaleH# * 4) + (24 * #SettingsScale#))
Text="Max Frequency (Hz):"
AntiAlias=1

[MeterFreqMax] ;Input Box
Meter=Shape
Container=ContainerSelection
X=(200 * #SettingsScale#)r
Y=(-5 * #SettingsScale#)r
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFreqMaxValue]

[MeterFreqMaxValue] ;Current FreqMax
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
InitialText=#FreqMax#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables FreqMax "[$Input]" "#@#\Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\visualizer"]
OnDismissAction=[!TextEdit:Reset MeterFreqMaxValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Highest pitch shown, in Hz. 20000 is the top of human hearing. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;----------------------------- Gain ------------------------------
;=================================================================
[GainUserContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH# | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Even
X=0
Y=(#ContainerScaleH# * 5)

Even=#Even#

[GainUserText] ;GainUser Title
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=((#ContainerScaleH# * 5) + (24 * #SettingsScale#))
Text="Gain (1-10):"
AntiAlias=1

[MeterGainUser] ;Input Box
Meter=Shape
Container=ContainerSelection
X=(200 * #SettingsScale#)r
Y=(-5 * #SettingsScale#)r
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterGainUserValue]

[MeterGainUserValue] ;Current GainUser
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
InitialText=#GainUser#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables GainUser "[$Input]" "#@#\Visualizer\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\visualizer"]
OnDismissAction=[!TextEdit:Reset MeterGainUserValue]
AntiAlias=1
ToolTipType=1
ToolTipText="How strongly bars react to sound, 1 to 10. Raise it if bars stay low. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;----------------------- Button Container ------------------------
;=================================================================
[ButtonContainer]
Meter=Image
SolidColor=#ColorTint#,12
X=#ContainerSelectionX#
Y=(685 * #SettingsScale#)
W=#ContainerSelectionW#
H=#ContainerScaleH#

;------------------------ Default Button -------------------------
[ContainerDefault]
Meter=Shape
Shape=Rectangle 0,0,#ButtonBottomW#,#ButtonBottomH#,#BoxValueMdR# | Fill Color 204,0,0,255 | Stroke Color 0,0,0,0
X=((#ContainerSelectionW# - #ButtonBottomW#) / 2)r
Y=(([ButtonContainer:H] - #ButtonBottomH#) / 2)r

[DefaultButton]
Meter=String
Container=ContainerDefault
FontColor=255,255,255
FontEffectColor=0,0,0
FontSize=#FontSizeTitle#
StringAlign=CENTERCENTER
StringEffect=BORDER
SolidColor=204,0,0
X=(#ButtonBottomW# / 2)r
Y=#Spacing15#r
W=#ButtonBottomW#
H=#ButtonBottomH#
Text="Restore Default Settings"
AntiAlias=1
MouseOverAction=[!ShowMeter DefaultButtonActive][!HideMeter DefaultButton][!Redraw]

[DefaultButtonActive]
Meter=String
Group=Tips
Container=ContainerDefault
FontColor=255,255,255
FontEffectColor=0,0,0
FontSize=#FontSizeButton#
StringAlign=CENTERCENTER
StringStyle=BOLD
StringEffect=BORDER
SolidColor=204,0,0
X=r
Y=r
W=#ButtonBottomW#
H=(33 * #SettingsScale#)
Text="Restore Default Settings"
AntiAlias=1
Hidden=1
ToolTipType=1
ToolTipText="Reset all Visualizer settings (style, colors, scale, bands) to their defaults."

LeftMouseDownAction=#HideTips#[!ToggleMeterGroup Reset][!ShowMeter ResetButton][!UpdateMeterGroup Reset][!Redraw]
LeftMouseUpAction=[!ShowMeter "DefaultButton"][!HideMeter "DefaultButtonActive"][!Redraw]
MouseLeaveAction=[!ShowMeter "DefaultButton"][!HideMeter "DefaultButtonActive"][!Redraw]

;------------------------- Reset Window --------------------------
;=================================================================
[ContainerResetBG]
Meter=Shape
Group=Reset
Shape=Rectangle 0,1,#BGW#,#BGH#,(25 * #SettingsScale#) | FillColor 0,0,0,255
X=0
Y=0
Hidden=1

[ResetBG]
Meter=Image
Group=Reset
ImageName=#@#\Settings\Images\ResetBG.png
W=(500 * #SettingsScale#)
H=(215 * #SettingsScale#)
X=((#BGW#-(500 * #SettingsScale#)) / 2)
Y=((#BGH#-(215 * #SettingsScale#)) / 2)
Hidden=1

[InstructionReset] ;Instruction Text
Meter=String
Group=Reset
StringAlign=CENTER
StringStyle=BOLD
StringEffect=BORDER
StringEffectColor=255,0,0,255
StringCase=UPPER
FontFace=#FontFace#
FontColor=#fff
FontSize=(11 * #SettingsScale#)
X=((#BGW#-[ResetBG:W]) / 2)
Y=(80 * #SettingsScale#)r
Text="You are about to reset the Visualizer to its default settings.#CRLF#TO ACCEPT CLICK RESET."
AntiAlias=1
Hidden=1

;------------------------- Reset Button --------------------------
[ContainerResetButton]
Meter=Shape
Group=Reset
Shape=Rectangle 0,0,#ButtonBottomW#,(#ButtonBottomH# * 2),#BoxValueMdR# | StrokeWidth 0 | FillColor 204,0,0
X=(((#BGW# - #ButtonBottomW#) / 2))
Y=(60 * #SettingsScale#)r
Hidden=1

[ResetButton]
Meter=String
Container=ContainerResetButton
FontColor=255,255,255
FontSize=(24 * #SettingsScale#)
StringAlign=CENTERCENTER
StringEffect=BORDER
StringEffectColor=0,0,0,255
SolidColor=204,0,0
X=(#ButtonBottomW# / 2)r
Y=(#Spacing15# * 2)r
W=#ButtonBottomW#
H=(#ButtonBottomH# * 2)
Text="Reset"
AntiAlias=1
MouseOverAction=[!ShowMeter ResetButtonActive][!HideMeter ResetButton][!Redraw]
Hidden=1

[ResetButtonActive]
Meter=String
Container=ContainerResetButton
FontColor=255,255,255
FontSize=(30 * #SettingsScale#)
StringAlign=CENTERCENTER
StringEffect=BORDER
StringEffectColor=0,0,0,255
StringStyle=BOLD
SolidColor=204,0,0
X=r
Y=#ButtonBottomH#
W=#ButtonBottomW#
H=(#ButtonBottomH# * 2)
Text="Reset"
AntiAlias=1
Hidden=1
LeftMouseDownAction=[!CommandMeasure ResetVisualizer "Reset()"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh]
LeftMouseUpAction=#ShowTips#[!HideMeterGroup Reset][!UpdateMeterGroup Reset][!Redraw]
MouseLeaveAction=[!ShowMeter ResetButton][!HideMeter ResetButtonActive][!Redraw]

[ResetVisualizer] ;Empties the Visualizer's user.inc file so the shipped defaults apply
Measure=Script
ScriptFile=#@#Scripts\ResetUserFiles.lua
Files=Visualizer\Settings\VariablesUser.user.inc
UpdateDivider=-1

;------------------------- Close Button --------------------------
[ContainerResetClose]
Meter=Shape
Group=Reset
Shape=Rectangle 0,0,#ButtonCloseSize#,#ButtonCloseSize#,#ButtonCloseR# | StrokeWidth 0 | FillColor 204,0,0
X=(615 * #SettingsScale#)
Y=(280 * #SettingsScale#)
Hidden=1

[CloseButtonReset]
Meter=String
Container=ContainerResetClose
StringAlign=Centercenter
FontColor=#fff
FontSize=#FontSizeText#
X=#Spacing10#r
Y=#Spacing10#r
W=#ButtonCloseSize#
H=#ButtonCloseSize#
Text="X"
SolidColor=204,0,0
AntiAlias=1
MouseOverAction=[!ShowMeter CloseButtonResetActive][!HideMeter CloseButtonReset][!Redraw]

[CloseButtonResetActive]
Meter=String
Group=Tips
Container=ContainerResetClose
StringAlign=CenterTop
FontColor=255,255,255
FontSize=#FontSizeButton#
StringStyle=BOLD
StringAlign=CENTERCENTER
X=0r
Y=#Spacing-10#r
W=#ButtonCloseSize#
H=#ButtonCloseSize#
Text="X"
SolidColor=204,0,0
AntiAlias=1
Hidden=1
ToolTipText="Close"
LeftMouseUpAction=#ShowTips#[!HideMeterGroup Reset][!UpdateMeterGroup Reset][!Redraw]
MouseLeaveAction=[!ShowMeter CloseButtonReset][!HideMeter CloseButtonResetActive][!Redraw]

;------------------------ Vis drop-down list ------------------------
; Kept at the end so the open list draws on top of the rows below it.
[VisDropDownBox]
Meter=Shape
Group=VisDrop
X=([VisualizerSelectionText:X] + (200 * #SettingsScale#))
Y=([VisualizerSelectionText:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,(250 * #SettingsScale#),(120 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[VisDropSpectrum]
Meter=String
MeterStyle=DropDownItemStyle
Group=VisDrop
W=(180 * #SettingsScale#)
X=([VisDropDownBox:X])
Y=([VisDropDownBox:Y] + (15 * #SettingsScale#))
Text="Spectrum"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!CommandMeasure SpectrumScript "Initialize()"][!WriteKeyValue Variables Selection "Spectrum" "#@#Visualizer\Settings\VariablesUser.user.inc"][!ActivateConfig "#ROOTCONFIG#\Visualizer" "Visualizer.ini"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "VisDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Bars that rise with each frequency band."

[VisDropSpectrogram]
Meter=String
MeterStyle=DropDownItemStyle
Group=VisDrop
W=(180 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Spectrogram"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Spectrogram" "#@#Visualizer\Settings\VariablesUser.user.inc"][!ActivateConfig "#ROOTCONFIG#\Visualizer" "Visualizer.ini"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "VisDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="A scrolling picture of the music: color shows loudness."

[VisDropWave]
Meter=String
MeterStyle=DropDownItemStyle
Group=VisDrop
W=(180 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Wave"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Wave" "#@#Visualizer\Settings\VariablesUser.user.inc"][!ActivateConfig "#ROOTCONFIG#\Visualizer" "Visualizer.ini"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "VisDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="A line that follows the sound wave."

[VisDropPeaks]
Meter=String
MeterStyle=DropDownItemStyle
Group=VisDrop
W=(180 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Peaks"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!CommandMeasure PeaksScript "Initialize()"][!WriteKeyValue Variables Selection "Peaks" "#@#Visualizer\Settings\VariablesUser.user.inc"][!ActivateConfig "#ROOTCONFIG#\Visualizer" "Visualizer.ini"][!Refresh "#ROOTCONFIG#\Visualizer"][!Refresh][!HideMeterGroup "VisDrop"][!UpdateMeter *][!Redraw]

;=================================================================
;------------------------ Loading Window -------------------------
;=================================================================
ToolTipType=1
ToolTipText="A filled line through the top of each band."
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
IfEqualAction=[!HideMeterGroup LoadingAnimation][!Refresh "#ROOTCONFIG#\visualizer"][!Refresh]
DynamicVariables=1

[ContainerLoadingBG]
Meter=Shape
Group=LoadingAnimation
Shape=Rectangle 0,1,#BGW#,#BGH#,(25 * #SettingsScale#) | FillColor 0,0,0,255
X=0
Y=0
DynamicVariables=1
Hidden=1

[LoadingBG]
Meter=Image
Group=LoadingAnimation
Container=ContainerLoadingBG
H=#BGH#
W=#BGW#
SolidColor=0,0,0,250
X=0r
Y=0r

[MeterRoundline]
Meter=Roundline
Container=ContainerLoadingBG
X=0
Y=0
W=#BGW#
H=#BGH#
LineColor=196,218,135,255
Solid=1
LineStart=15
LineLength=30
StartAngle=(Rad(0))
RotationAngle=(Rad([MeasureCountdown]))
AntiAlias=1
DynamicVariables=1
