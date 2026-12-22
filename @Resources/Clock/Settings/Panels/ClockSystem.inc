[Variables]
@includeUserVars=#@#Gauges\Settings\VariablesUser.inc
@includeClockVars=#@#Clock\Settings\VariablesClock.inc
@includeClockUserVars=#@#Clock\Settings\VariablesUser.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc
@includeVarsWeather=#@#Clock\Settings\VariablesWeather.inc

SearchQuery=

[SelectionFrame]
Meter=Image
ImageName=#@#\Clock\Settings\Panels\Index_3-1.png
GrayScale=1
ImageTint=#ColorTint#,#FrameAlpha#
Y=#SelectionFrameY#
H=#SelectionFrameH#
W=#SelectionFrameW#

[TabSystem] 
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=#SideTabX#
Y=#SideTabY#
;LeftMouseUpAction=[!WriteKeyValue Variables Selection "Clock\Settings\Panels\ClockSystem" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Clock\Settings\Panels\ClockStyle" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[];===============================================================
;----------------------------- Scale -----------------------------
;=================================================================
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
OnSubmitAction=[!WriteKeyValue Variables Scale "[$Input]" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterScaleValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;---------------------------- Location ---------------------------
;=================================================================
[LocationContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH#*1.5 | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
X=0
Y=(#ContainerScaleH#/1.5)r
Odd=#Even#

[LocationText] ;Section Title
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=#TitleY#r
Text="Location:"
AntiAlias=1

[InstructionLocation] ;Instruction Text
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=(80 * #SettingsScale#)r
Y=#Spacing3#r
Text="Type your latitude and longitude and press Enter.#CRLF#Use a leading zero for values under 1, e.g. 0.5."
AntiAlias=1

[MeterLat] ;Latitude Input Box
Meter=Shape
Container=ContainerSelection
X=(100 * #SettingsScale#)
Y=(#ContainerScaleH#/1.5)r
Shape=Rectangle 0,0,(#BoxValueMdW#*1.8),#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterLatValue]

[MeterLatLabel] ;Lat Label
Meter=String
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=RIGHT
X=(-12 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
Text="Lat:"
AntiAlias=1

[MeterLatValue] ;Current Latitude
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=((#BoxValueMdW#*0.9) + (12 * #SettingsScale#))r
Y=0r
InitialText=#Latitude#
W=#TextEditLocW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables Latitude "[$Input]" "#@#Clock\Settings\VariablesWeather.user.inc"][!WriteKeyValue Variables LocationName "" "#@#Clock\Settings\VariablesWeather.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterLatValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[MeterLong] ;Longitude Input Box
Meter=Shape
Container=ContainerSelection
X=(285 * #SettingsScale#)
Y=(-#BoxValueMdSpacingY#)r
Shape=Rectangle 0,0,(#BoxValueMdW#*1.8),#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterLongValue]

[MeterLongLabel] ;Long Label
Meter=String
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=RIGHT
X=(-12 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
Text="Long:"
AntiAlias=1

[MeterLongValue] ;Current Longitude
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=((#BoxValueMdW#*0.9) + (12 * #SettingsScale#))r
Y=0r
InitialText=#Longitude#
W=#TextEditLocW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables Longitude "[$Input]" "#@#Clock\Settings\VariablesWeather.user.inc"][!WriteKeyValue Variables LocationName "" "#@#Clock\Settings\VariablesWeather.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterLongValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[MeterSearchCityBox] ;Live Search Popup Button Shape
Meter=Shape
Container=ContainerSelection
X=(425 * #SettingsScale#)
Y=(-#BoxValueMdSpacingY#)r
Shape=Rectangle 0,0,(115 * #SettingsScale#),#BoxValueMdH#,#BoxValueMdR# | Fill Color #Highlight# | StrokeWidth 1 | Stroke Color #Highlight#
LeftMouseUpAction=[!CommandMeasure MeasureLocationPopup "Run"]

[MeterSearchCityText] ;Live Search Popup Button Label
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
X=(57.5 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
FontColor=#HighlightText#
StringStyle=#StringStyleBold#
Text="Search City"
AntiAlias=1
ToolTipType=1
ToolTipText="Open live city & ZIP code search window"

[MeasureLocationPopup]
Measure=RunCommand
Program=PowerShell
Parameter=-NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "#@#Clock\Scripts\LocationSearch.ps1"
ShowWindow=1
OutputType=ANSI
UpdateDivider=-1
FinishAction=[!Refresh][!Refresh "#ROOTCONFIG#\Clock"]

[];===============================================================
;-------------------------- Weather Icons ------------------------
;=================================================================
[IconsContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH# | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
; Right under Location: 40.33 = Location's height (105) less the offsets from its top
; to the Search City label (10 + 3 + 46.67 + 5).
X=0
Y=(40.33 * #SettingsScale#)r
Odd=#Odd#

[IconsText] ;Section Title
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=#TitleY#r
Text="Weather Icons:"
AntiAlias=1

[IconsChoiceWeatherBox]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(3 * #SettingsScale#)r
Shape=Rectangle 0,0,(150 * #SettingsScale#),(44 * #SettingsScale#),#BoxValueMdR# | Extend ChipLook
ChipLook=Fill Color #InputFill# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables WeatherIcons "Weather" "#@#Clock\Settings\VariablesWeather.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
ToolTipType=1
ToolTipText="Izzern's own weather icons"

[IconsChoiceWeatherPreview]
Meter=Image
Container=ContainerSelection
ImageName=#@#Clock\Icon\Weather\32.png
X=(6 * #SettingsScale#)r
Y=(4 * #SettingsScale#)r
W=(36 * #SettingsScale#)
H=(36 * #SettingsScale#)

[IconsChoiceWeatherText]
Meter=String
Container=ContainerSelection
MeterStyle=DisplayStyle
; DisplayStyle centers text; this label starts just right of the icon.
StringAlign=LEFT
X=(42 * #SettingsScale#)r
Y=(9 * #SettingsScale#)r
Text="Classic"
AntiAlias=1

[IconsChoiceMeteoconsBox]
Meter=Shape
Container=ContainerSelection
X=(360 * #SettingsScale#)
Y=(-13 * #SettingsScale#)r
Shape=Rectangle 0,0,(150 * #SettingsScale#),(44 * #SettingsScale#),#BoxValueMdR# | Extend ChipLook
ChipLook=Fill Color #InputFill# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables WeatherIcons "Meteocons" "#@#Clock\Settings\VariablesWeather.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
ToolTipType=1
ToolTipText="Meteocons by Bas Milius (MIT licence)"

[IconsChoiceMeteoconsPreview]
Meter=Image
Container=ContainerSelection
ImageName=#@#Clock\Icon\Meteocons\clear-day.png
X=(6 * #SettingsScale#)r
Y=(4 * #SettingsScale#)r
W=(36 * #SettingsScale#)
H=(36 * #SettingsScale#)

[IconsChoiceMeteoconsText]
Meter=String
Container=ContainerSelection
MeterStyle=DisplayStyle
; DisplayStyle centers text; this label starts just right of the icon.
StringAlign=LEFT
X=(42 * #SettingsScale#)r
Y=(9 * #SettingsScale#)r
Text="Meteocons"
AntiAlias=1

; Highlights the icon set in use.
[MeasureIconsChoice]
Measure=String
String=#WeatherIcons#
IfMatch=^Meteocons$
IfMatchAction=[!SetOption IconsChoiceMeteoconsBox ChipLook "Fill Color #Highlight# | StrokeWidth 1 | Stroke Color #Highlight#"][!SetOption IconsChoiceMeteoconsText FontColor "#HighlightText#"][!UpdateMeter IconsChoiceMeteoconsBox][!UpdateMeter IconsChoiceMeteoconsText][!Redraw]
IfNotMatchAction=[!SetOption IconsChoiceWeatherBox ChipLook "Fill Color #Highlight# | StrokeWidth 1 | Stroke Color #Highlight#"][!SetOption IconsChoiceWeatherText FontColor "#HighlightText#"][!UpdateMeter IconsChoiceWeatherBox][!UpdateMeter IconsChoiceWeatherText][!Redraw]
UpdateDivider=-1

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
ToolTipText="Reset all Clock settings (style, scale, location) to their defaults."

LeftMouseDownAction=#HideTips#[!ToggleMeterGroup Reset][!ShowMeter ResetButton][!UpdateMeterGroup Reset][!Redraw]
LeftMouseUpAction=[!ShowMeter "DefaultButton"][!HideMeter "DefaultButtonActive"][!Redraw]
MouseLeaveAction=[!ShowMeter "DefaultButton"][!HideMeter "DefaultButtonActive"][!Redraw]

;=================================================================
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
Text="You are about to reset the Clock to its default settings.#CRLF#TO ACCEPT CLICK RESET."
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
LeftMouseDownAction=[!CommandMeasure ResetClock "Reset()"][!Refresh "#ROOTCONFIG#\Clock"][!Refresh]
LeftMouseUpAction=#ShowTips#[!HideMeterGroup Reset][!UpdateMeterGroup Reset][!Redraw]
MouseLeaveAction=[!ShowMeter ResetButton][!HideMeter ResetButtonActive][!Redraw]

[ResetClock] ;Empties the Clock's *.user.inc files so the shipped defaults apply
Measure=Script
ScriptFile=#@#Scripts\ResetUserFiles.lua
Files=Clock\Settings\VariablesUser.user.inc|Clock\Settings\VariablesClock.user.inc|Clock\Settings\VariablesWeather.user.inc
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
