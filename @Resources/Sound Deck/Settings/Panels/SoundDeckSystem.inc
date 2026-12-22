[Variables]
; Shared preset color pop-up (Settings\ColorPopup.inc): which setting it
; writes (set by the color chips), where it saves and what it refreshes.
PickVar=AccentColor
PickFile=#@#Sound Deck\Settings\VariablesUser.user.inc
PickRefresh=[!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
@includeHardware=#@#Gauges\Settings\VariablesHardware.inc
@includeUserVars=#@#Sound Deck\Settings\VariablesUser.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc

[SelectionFrame]
Meter=Image
ImageName=#@#Sound Deck\Settings\Panels\Index_5-1.png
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


SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Sound Deck\Settings\Panels\SoundDeckStyle" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[];===============================================================
;----------------------------- Scale -----------------------------
;=================================================================
; Same place and layout as the Scale row on the Gauges, FPS, Clock and Visualizer pages.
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
InitialText=#Scale#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables Scale "[$Input]" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
OnDismissAction=[!TextEdit:Reset MeterScaleValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Size of the Sound Deck. 1 is normal. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;----------------------------App Rows---------------------------
;=================================================================
[AppRowsContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(70 * #SettingsScale#) | Extend Even
X=0
Y=(70 * #SettingsScale#)
Even=#Even#

[AppRowsTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(80 * #SettingsScale#)
Text="App Rows:"
AntiAlias=1

[AppRowsInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(83 * #SettingsScale#)
Text="The most apps to show at once."
AntiAlias=1

[RowsDropDown]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=(#ContainerSelectionX# + (495 * #SettingsScale#))
Y=(#ContainerSelectionY# + (90 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "SDFontDrop"][!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "SDRowsDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How many app rows the Sound Deck shows at most. Apps past this are left out until one closes."

[RowsDropDownText]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=LEFTCENTER
X=([RowsDropDown:X] + (12 * #SettingsScale#))
Y=([RowsDropDown:Y] + (15 * #SettingsScale#))
W=(85 * #SettingsScale#)
ClipString=1
Text="#MaxApps# apps"
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "SDFontDrop"][!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "SDRowsDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How many app rows the Sound Deck shows at most. Apps past this are left out until one closes."

[RowsDropDownCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([RowsDropDown:X] + (105 * #SettingsScale#))
Y=([RowsDropDown:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "SDFontDrop"][!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "SDRowsDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="How many app rows the Sound Deck shows at most. Apps past this are left out until one closes."

[];===============================================================
;--------------------------Hidden Apps--------------------------
;=================================================================
[HiddenAppsContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(110 * #SettingsScale#) | Extend Odd
X=0
Y=(140 * #SettingsScale#)
Odd=#Odd#

[HiddenAppsTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(150 * #SettingsScale#)
Text="Hidden Apps:"
AntiAlias=1

[HiddenAppsInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(153 * #SettingsScale#)
Text="Apps to leave out of the mixer, separated by commas,#CRLF#for example: discord, steam"
AntiAlias=1

[MeterHiddenApps]
Meter=Shape
Container=ContainerSelection
X=(40 * #SettingsScale#)
Y=(195 * #SettingsScale#)
Shape=Rectangle 0,0,(570 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterHiddenAppsValue]

[MeterHiddenAppsValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(325 * #SettingsScale#)
Y=(200 * #SettingsScale#)
InitialText=#HiddenApps#
W=(550 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables HiddenApps "[$Input]" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
OnDismissAction=[!TextEdit:Reset MeterHiddenAppsValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Apps that never get a row. Type their names, separated by commas. .exe is added for you. Click to edit. Press Enter to save, or click away to cancel."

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
ToolTipText="Reset all Sound Deck settings (scale, rows, hidden apps, look and colors) to their defaults."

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
Text="You are about to reset the Sound Deck to its default settings.#CRLF#TO ACCEPT CLICK RESET."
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
LeftMouseDownAction=[!CommandMeasure ResetSoundDeck "Reset()"][!Refresh "#ROOTCONFIG#\Sound Deck"][!Refresh]
LeftMouseUpAction=#ShowTips#[!HideMeterGroup Reset][!UpdateMeterGroup Reset][!Redraw]
MouseLeaveAction=[!ShowMeter ResetButton][!HideMeter ResetButtonActive][!Redraw]

[ResetSoundDeck] ;Empties the Sound Deck's user.inc file so the shipped defaults apply
Measure=Script
ScriptFile=#@#Scripts\ResetUserFiles.lua
Files=Sound Deck\Settings\VariablesUser.user.inc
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


;------------------------ Rows list ------------------------
[RowsDropBox]
Meter=Shape
Group=SDRowsDrop
X=([RowsDropDown:X])
Y=([RowsDropDown:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,#BoxValueLgW#,(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[RowsDrop4apps]
Meter=String
MeterStyle=DropDownItemStyle
Group=SDRowsDrop
W=(91 * #SettingsScale#)
X=([RowsDropBox:X])
Y=([RowsDropBox:Y] + (15 * #SettingsScale#))
Text="4 apps"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables MaxApps "4" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!HideMeterGroup "SDRowsDrop"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
ToolTipType=1
ToolTipText="Show up to 4 apps."

[RowsDrop6apps]
Meter=String
MeterStyle=DropDownItemStyle
Group=SDRowsDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="6 apps"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables MaxApps "6" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!HideMeterGroup "SDRowsDrop"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
ToolTipType=1
ToolTipText="Show up to 6 apps."

[RowsDrop8apps]
Meter=String
MeterStyle=DropDownItemStyle
Group=SDRowsDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="8 apps"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables MaxApps "8" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!HideMeterGroup "SDRowsDrop"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
ToolTipType=1
ToolTipText="Show up to 8 apps."
