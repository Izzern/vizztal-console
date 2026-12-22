[Variables]
@includeUserVars=#@#Gauges\Settings\VariablesUser.inc
@includeClockVars=#@#Clock\Settings\VariablesClock.inc
@includeClockUserVars=#@#Clock\Settings\VariablesUser.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc
; Shared preset color pop-up (Settings\ColorPopup.inc). Each chip sets PickVar
; and PickFile: text colors live in VariablesClock.user.inc, hand colors in
; VariablesUser.user.inc.
PickVar=FontColorTime
PickFile=#@#Clock\Settings\VariablesClock.user.inc
PickRefresh=[!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
; The wash over options that are not in use, for light (0) and dark (1) mode
Wash0=255,255,255,160
Wash1=20,20,20,150

[SelectionFrame]
Meter=Image
ImageName=#@#\Clock\Settings\Panels\Index_3-3.png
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
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Clock\Settings\Panels\ClockSystem" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r
;LeftMouseUpAction=[!WriteKeyValue Variables Selection "Clock\Settings\Panels\ClockStyle" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[];===============================================================
;----------------------------- Mode ------------------------------
;=================================================================
[];===============================================================
;---------------------------- Layout -----------------------------
;=================================================================

[ContainerClockSelection]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(150 * #SettingsScale#) | Extend Even
X=0
Y=(0 * #SettingsScale#)
Even=#Even#

[ClockSelectionText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(10 * #SettingsScale#)
Text="Layout:"
AntiAlias=1

[ClockSelectionInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(13 * #SettingsScale#)
Text="Click a clock to use it. The previews use your colors."
AntiAlias=1

[MeasureLayoutSelection] ;Highlights the layout in use and dims options it does not use
Measure=String
String=#ClockLayout#
UpdateDivider=-1
; Whole names only, so one name never matches part of another.
IfMatch=^Analog$
IfMatchAction=[!SetOption TileAnalog Outline "Stroke Color #ColorTint# | StrokeWidth (2 * #SettingsScale#)"][!SetOption LabelAnalog FontColor "#ColorTint#"][!SetOption TileCompactDigital Outline "Stroke Color #InputBorder#,60 | StrokeWidth 1"][!SetOption LabelCompactDigital FontColor "#FontColor#"][!SetOption TileCompactForecast Outline "Stroke Color #InputBorder#,60 | StrokeWidth 1"][!SetOption LabelCompactForecast FontColor "#FontColor#"][!ShowMeterGroup OffText][!HideMeterGroup OffHands][!UpdateMeter *][!Redraw]
IfMatch2=^CompactDigital$
IfMatchAction2=[!SetOption TileAnalog Outline "Stroke Color #InputBorder#,60 | StrokeWidth 1"][!SetOption LabelAnalog FontColor "#FontColor#"][!SetOption TileCompactDigital Outline "Stroke Color #ColorTint# | StrokeWidth (2 * #SettingsScale#)"][!SetOption LabelCompactDigital FontColor "#ColorTint#"][!SetOption TileCompactForecast Outline "Stroke Color #InputBorder#,60 | StrokeWidth 1"][!SetOption LabelCompactForecast FontColor "#FontColor#"][!HideMeterGroup OffText][!ShowMeterGroup OffHands][!UpdateMeter *][!Redraw]
IfMatch3=^CompactForecast$
IfMatchAction3=[!SetOption TileAnalog Outline "Stroke Color #InputBorder#,60 | StrokeWidth 1"][!SetOption LabelAnalog FontColor "#FontColor#"][!SetOption TileCompactDigital Outline "Stroke Color #InputBorder#,60 | StrokeWidth 1"][!SetOption LabelCompactDigital FontColor "#FontColor#"][!SetOption TileCompactForecast Outline "Stroke Color #ColorTint# | StrokeWidth (2 * #SettingsScale#)"][!SetOption LabelCompactForecast FontColor "#ColorTint#"][!HideMeterGroup OffText][!ShowMeterGroup OffHands][!UpdateMeter *][!Redraw]

; The clock measures for the previews, copied from Clock\Settings\Measures.inc.
; Not included from there: that file loads the Clock's variables again, which
; would replace this window's own font and spacing.

[MeasureAmPm]
Measure=Time
Format=#AMPMCompact#

[MeasureDate]
Measure=Time
Format=#DateCompact#

[MeasureTime]
Measure=Time
Format=#TimeCompact#

[MeasureBlink]
Measure=Calc
Formula=Counter % 4 = 2 ? 200 : 0

[MeasureSeconds]
Measure=Time
Format=#SecondCompact#

[MeasureDateAnalog]
Measure=Time
Format=%d

[MeasureDayAnalog]
Measure=Time
Format=%a

[MeasureSecond]
Measure=Time
Format=%#S

[MeasureSecondAngle]
Measure=Calc
Formula=(MeasureSecond * 6)

[MeasureMinute]
Measure=Time
Format=%#M

[MeasureMinuteAngle]
Measure=Calc
Formula=(MeasureMinute * 6) + (MeasureSecond / 60 * 6)

[MeasureHour]
Measure=Time
Format=%#I

[MeasureHourAngle]
Measure=Calc
Formula=(MeasureHour * 30) + (MeasureMinute / 60 * 30) + (MeasureSecond / 3600 * 30)

[Measure24Hour]
Measure=Time
Format=%#H

[Measure24HourAngle]
Measure=Calc
Formula=(Measure24Hour * 15) + (MeasureMinute / 60 * 15)

[MeasureRotate]
Measure=Calc
Formula=(Measure24HourAngle % 360) + 1
MaxValue=360
MinValue=0

;------------------------- Analog preview --------------------------
; A small copy of Styles\Analog.inc, live, in your colors.

[AnalogPrevBG]
Meter=Shape
X=(#ContainerSelectionX# + (45 * #SettingsScale#) + (1 * 1.13 * #SettingsScale#))
Y=(#ContainerSelectionY# + (40 * #SettingsScale#) + (1 * 1.13 * #SettingsScale#))
Shape=Ellipse (30 * 1.13 * #SettingsScale#),(30 * 1.13 * #SettingsScale#),(30 * 1.13 * #SettingsScale#) | Fill Color #AnalogPrimaryColor#,100 | StrokeWidth (2 * 1.13 * #SettingsScale#) | Stroke Color #AnalogSecondaryColor#,150

[AnalogPrevFace]
Meter=Image
ImageName=#@#Clock\Images\Chronometer-#ModeClock#.png
X=(#ContainerSelectionX# + (45 * #SettingsScale#) + (1 * 1.13 * #SettingsScale#))
Y=(#ContainerSelectionY# + (40 * #SettingsScale#) + (1 * 1.13 * #SettingsScale#))
W=(60 * 1.13 * #SettingsScale#)
H=(60 * 1.13 * #SettingsScale#)

[AnalogPrevDayDate]
Meter=String
MeterStyle=StringStyleDate
MeasureName=MeasureDayAnalog
MeasureName2=MeasureDateAnalog
FontSize=(9 * 1.13 * #SettingsScale#)
StringAlign=CENTERCENTER
X=(#ContainerSelectionX# + (45 * #SettingsScale#) + (30 * 1.13 * #SettingsScale#))
Y=(#ContainerSelectionY# + (40 * #SettingsScale#) + (42 * 1.13 * #SettingsScale#))
Text="%1 %2"
ClipString=0
UpdateDivider=60
DynamicVariables=1

[AnalogPrevDayNight] ;The day/night disc: only the top of it shows
Meter=Roundline
X=(#ContainerSelectionX# + (45 * #SettingsScale#) + (1 * 1.13 * #SettingsScale#))
Y=(#ContainerSelectionY# + (40 * #SettingsScale#) + (1 * 1.13 * #SettingsScale#))
W=(60 * 1.13 * #SettingsScale#)
H=(60 * 1.13 * #SettingsScale#)
LineStart=(3 * 1.13 * #SettingsScale#)
LineLength=(19 * 1.13 * #SettingsScale#)
LineColor=255,255,255,255
Solid=1
StartAngle=#DayNightStartAngle#
RotationAngle=#DayNightRotationAngle#
AntiAlias=1

[AnalogPrevDayNightImage]
Meter=Image
Container=AnalogPrevDayNight
ImageName=#@#Clock\Images\Day-night.png
W=(40 * 1.13 * #SettingsScale#)
H=(40 * 1.13 * #SettingsScale#)
X=(11 * 1.13 * #SettingsScale#)
Y=(11 * 1.13 * #SettingsScale#)
TransformationMatrix=(Cos(Rad([MeasureRotate])));(Sin(Rad([MeasureRotate])));(-Sin(Rad([MeasureRotate])));(Cos(Rad([MeasureRotate])));(([#CURRENTSECTION#:X] + [#CURRENTSECTION#:W] / 2) - ([#CURRENTSECTION#:X] + [#CURRENTSECTION#:W] / 2) * Cos(Rad([MeasureRotate])) + ([#CURRENTSECTION#:Y] + [#CURRENTSECTION#:H] / 2) * Sin(Rad([MeasureRotate])));(([#CURRENTSECTION#:Y] + [#CURRENTSECTION#:H] / 2) - ([#CURRENTSECTION#:X] + [#CURRENTSECTION#:W] / 2) * Sin(Rad([MeasureRotate])) - ([#CURRENTSECTION#:Y] + [#CURRENTSECTION#:H] / 2) * Cos(Rad([MeasureRotate])))
UpdateDivider=60
DynamicVariables=1

[AnalogPrevHands]
Meter=Shape
X=(#ContainerSelectionX# + (45 * #SettingsScale#) + (31 * 1.13 * #SettingsScale#))
Y=(#ContainerSelectionY# + (40 * #SettingsScale#) + (-2.5 * 1.13 * #SettingsScale#))
Shape=Line 0,(33 * 1.13 * #SettingsScale#),0,(8 * 1.13 * #SettingsScale#) | StrokeWidth (3 * 1.13 * #SettingsScale#) | Stroke Color #AnalogSecondaryColor#,#HandBGAlpha# | StrokeStartCap Round | StrokeEndCap Triangle | Rotate [MeasureMinuteAngle],(1.5 * 1.13 * #SettingsScale#),(25 * 1.13 * #SettingsScale#)
Shape2=Line 0,(33 * 1.13 * #SettingsScale#),0,(8 * 1.13 * #SettingsScale#) | StrokeWidth (2 * 1.13 * #SettingsScale#) | Stroke Color #HandColorMinute#,#HandAlpha# | StrokeStartCap Round | StrokeEndCap Triangle | Rotate [MeasureMinuteAngle],(1 * 1.13 * #SettingsScale#),(25 * 1.13 * #SettingsScale#)
Shape3=Line 0,(33 * 1.13 * #SettingsScale#),0,(6 * 1.13 * #SettingsScale#) | StrokeWidth (3 * 1.13 * #SettingsScale#) | Stroke Color #AnalogSecondaryColor#,#HandBGAlpha# | StrokeStartCap Round | StrokeEndCap Triangle | Rotate [MeasureSecondAngle],(1.5 * 1.13 * #SettingsScale#),(27 * 1.13 * #SettingsScale#)
Shape4=Line 0,(33 * 1.13 * #SettingsScale#),0,(6 * 1.13 * #SettingsScale#) | StrokeWidth (2 * 1.13 * #SettingsScale#) | Stroke Color #HandColorSecond#,#HandAlpha# | StrokeStartCap Round | StrokeEndCap Triangle | Rotate [MeasureSecondAngle],(1 * 1.13 * #SettingsScale#),(27 * 1.13 * #SettingsScale#)
Shape5=Line 0,(33 * 1.13 * #SettingsScale#),0,(17 * 1.13 * #SettingsScale#) | StrokeWidth (3 * 1.13 * #SettingsScale#) | Stroke Color #AnalogSecondaryColor#,#HandBGAlpha# | StrokeStartCap Round | StrokeEndCap Triangle | Rotate [MeasureHourAngle],(1.5 * 1.13 * #SettingsScale#),(16 * 1.13 * #SettingsScale#)
Shape6=Line 0,(33 * 1.13 * #SettingsScale#),0,(17 * 1.13 * #SettingsScale#) | StrokeWidth (2 * 1.13 * #SettingsScale#) | Stroke Color #HandColorHour#,#HandAlpha# | StrokeStartCap Round | StrokeEndCap Triangle | Rotate [MeasureHourAngle],(1 * 1.13 * #SettingsScale#),(16 * 1.13 * #SettingsScale#)
Shape7=Ellipse 0,(33.3 * 1.13 * #SettingsScale#),(2 * 1.13 * #SettingsScale#) | Fill Color #AnalogPrimaryColor# | StrokeWidth (1.5 * 1.13 * #SettingsScale#) | Stroke Color #AnalogSecondaryColor#,#HandBGAlpha#
DynamicVariables=1
AntiAlias=1

;------------------------- CompactDigital preview --------------------------
; Placed with the same font-fit numbers as Styles\CompactDigital.inc.

[CompactDigitalPrevBG]
Meter=Shape
X=(#ContainerSelectionX# + (150 * #SettingsScale#) + (2 * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (1 * 0.95 * #SettingsScale#))
Shape=Rectangle 0,0,(235 * 0.95 * #SettingsScale#),(60 * 0.95 * #SettingsScale#),(8 * 0.95 * #SettingsScale#) | Fill Color #AnalogPrimaryColor#,#BGAlpha# | StrokeWidth (2 * 0.95 * #SettingsScale#) | Stroke Color #AnalogSecondaryColor#,50

[CompactDigitalPrevHour]
Meter=String
MeterStyle=stringstyleTime
MeasureName=MeasureTime
StringAlign=CENTERTOP
FontSize=([#FontTimeSize[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#)
InlineSetting=CharacterSpacing | ([#FontTimeSpaceL[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#) | ([#FontTimeSpaceR[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#)
X=(#ContainerSelectionX# + (150 * #SettingsScale#) + ([#FontTimeX[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontTimeY[#FontKeyCompactDigital]] - 1) * 0.95 * #SettingsScale#))
Text="%1"
FontFace=[#FontFaceCompactDigital]
DynamicVariables=1

[CompactDigitalPrevBlink]
Meter=String
MeterStyle=stringstyleTime
FontColor=#FontColorTime#,[MeasureBlink]
FontEffectColor=#FontEffectColorTime#,[MeasureBlink]
StringAlign=CENTERTOP
FontSize=([#FontTimeSize[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#)
InlineSetting=CharacterSpacing | 0 | 0
X=(#ContainerSelectionX# + (150 * #SettingsScale#) + ([#FontBlinkX[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontBlinkY[#FontKeyCompactDigital]] - 1) * 0.95 * #SettingsScale#))
Text=":"
FontFace=[#FontFaceCompactDigital]
DynamicVariables=1

[CompactDigitalPrevSeconds]
Meter=String
MeterStyle=stringstyleSeconds
MeasureName=MeasureSeconds
StringAlign=LEFTTOP
FontSize=([#FontSecSize[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#)
StringStyle=[#FontSecStyle[#FontKeyCompactDigital]]
InlineSetting=CharacterSpacing | (1 * 0.95 * #SettingsScale#) | (2.5 * 0.95 * #SettingsScale#)
X=(#ContainerSelectionX# + (150 * #SettingsScale#) + ([#FontSecX[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontSecY[#FontKeyCompactDigital]] - 1) * 0.95 * #SettingsScale#))
Text="%1"
FontFace=[#FontFaceCompactDigital]
DynamicVariables=1

[CompactDigitalPrevAmPm]
Meter=String
MeterStyle=stringstyleSeconds
MeasureName=MeasureAmPm
StringAlign=LEFTTOP
FontSize=([#FontSecSize[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#)
StringStyle=[#FontSecStyle[#FontKeyCompactDigital]]
InlineSetting=CharacterSpacing | (1 * 0.95 * #SettingsScale#) | (1 * 0.95 * #SettingsScale#)
X=(#ContainerSelectionX# + (150 * #SettingsScale#) + ([#FontSecX[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontAmPmY[#FontKeyCompactDigital]] - 1) * 0.95 * #SettingsScale#))
Text="%1"
UpdateDivider=60
FontFace=[#FontTextFace[#FontKeyCompactDigital]]
DynamicVariables=1

[MeasureDateCompactDigital] ;The date in the format that fits this layout's font
Measure=Time
Format=[#FontDateFmt[#FontKeyCompactDigital]]
DynamicVariables=1

[CompactDigitalPrevDate]
Meter=String
MeterStyle=stringstyleDate
MeasureName=MeasureDateCompactDigital
StringAlign=CENTERBOTTOM
FontSize=([#FontDateSize[#FontKeyCompactDigital]] * 0.95 * #SettingsScale#)
W=(235 * 0.95 * #SettingsScale#)
X=(#ContainerSelectionX# + (150 * #SettingsScale#) + (117.5 * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontDateY[#FontKeyCompactDigital]] - 1) * 0.95 * #SettingsScale#))
Text="%1"
UpdateDivider=60
FontFace=[#FontTextFace[#FontKeyCompactDigital]]
DynamicVariables=1

;------------------------- CompactForecast preview --------------------------
; Placed with the same font-fit numbers as Styles\CompactForecast.inc.

[CompactForecastPrevBG]
Meter=Shape
X=(#ContainerSelectionX# + (400 * #SettingsScale#) + (2 * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (1 * 0.95 * #SettingsScale#))
Shape=Rectangle 0,0,(235 * 0.95 * #SettingsScale#),(60 * 0.95 * #SettingsScale#),(8 * 0.95 * #SettingsScale#) | Fill Color #AnalogPrimaryColor#,#BGAlpha# | StrokeWidth (2 * 0.95 * #SettingsScale#) | Stroke Color #AnalogSecondaryColor#,50

[CompactForecastPrevIcon] ;Today's weather sits behind the time
Meter=Image
ImageName=#@#Clock\Icon\Weather\32.png
ImageAlpha=100
X=(#ContainerSelectionX# + (400 * #SettingsScale#) + (89.5 * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (1 * 0.95 * #SettingsScale#))
W=(60 * 0.95 * #SettingsScale#)
H=(60 * 0.95 * #SettingsScale#)

[CompactForecastPrevHour]
Meter=String
MeterStyle=stringstyleTime
MeasureName=MeasureTime
StringAlign=CENTERTOP
FontSize=([#FontTimeSize[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#)
InlineSetting=CharacterSpacing | ([#FontTimeSpaceL[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#) | ([#FontTimeSpaceR[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#)
X=(#ContainerSelectionX# + (400 * #SettingsScale#) + ([#FontTimeX[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontTimeY[#FontKeyCompactForecast]] - 1) * 0.95 * #SettingsScale#))
Text="%1"
FontFace=[#FontFaceCompactForecast]
DynamicVariables=1

[CompactForecastPrevBlink]
Meter=String
MeterStyle=stringstyleTime
FontColor=#FontColorTime#,[MeasureBlink]
FontEffectColor=#FontEffectColorTime#,[MeasureBlink]
StringAlign=CENTERTOP
FontSize=([#FontTimeSize[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#)
InlineSetting=CharacterSpacing | 0 | 0
X=(#ContainerSelectionX# + (400 * #SettingsScale#) + ([#FontBlinkX[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontBlinkY[#FontKeyCompactForecast]] - 1) * 0.95 * #SettingsScale#))
Text=":"
FontFace=[#FontFaceCompactForecast]
DynamicVariables=1

[CompactForecastPrevSeconds]
Meter=String
MeterStyle=stringstyleSeconds
MeasureName=MeasureSeconds
StringAlign=LEFTTOP
FontSize=([#FontSecSize[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#)
StringStyle=[#FontSecStyle[#FontKeyCompactForecast]]
InlineSetting=CharacterSpacing | (1 * 0.95 * #SettingsScale#) | (2.5 * 0.95 * #SettingsScale#)
X=(#ContainerSelectionX# + (400 * #SettingsScale#) + ([#FontSecX[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontSecY[#FontKeyCompactForecast]] - 1) * 0.95 * #SettingsScale#))
Text="%1"
FontFace=[#FontFaceCompactForecast]
DynamicVariables=1

[CompactForecastPrevAmPm]
Meter=String
MeterStyle=stringstyleSeconds
MeasureName=MeasureAmPm
StringAlign=LEFTTOP
FontSize=([#FontSecSize[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#)
StringStyle=[#FontSecStyle[#FontKeyCompactForecast]]
InlineSetting=CharacterSpacing | (1 * 0.95 * #SettingsScale#) | (1 * 0.95 * #SettingsScale#)
X=(#ContainerSelectionX# + (400 * #SettingsScale#) + ([#FontSecX[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontAmPmY[#FontKeyCompactForecast]] - 1) * 0.95 * #SettingsScale#))
Text="%1"
UpdateDivider=60
FontFace=[#FontTextFace[#FontKeyCompactForecast]]
DynamicVariables=1

[MeasureDateCompactForecast] ;The date in the format that fits this layout's font
Measure=Time
Format=[#FontDateFmt[#FontKeyCompactForecast]]
DynamicVariables=1

[CompactForecastPrevDate]
Meter=String
MeterStyle=stringstyleDate
MeasureName=MeasureDateCompactForecast
StringAlign=CENTERBOTTOM
FontSize=([#FontDateSize[#FontKeyCompactForecast]] * 0.95 * #SettingsScale#)
W=(235 * 0.95 * #SettingsScale#)
X=(#ContainerSelectionX# + (400 * #SettingsScale#) + (117.5 * 0.95 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#) + (([#FontDateY[#FontKeyCompactForecast]] - 1) * 0.95 * #SettingsScale#))
Text="%1"
UpdateDivider=60
FontFace=[#FontTextFace[#FontKeyCompactForecast]]
DynamicVariables=1

;------------------- Layout tiles: outline, click and label -------------------

[TileAnalog]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(41 * #SettingsScale#)
Y=(36 * #SettingsScale#)
Shape=Rectangle 0,0,(78 * #SettingsScale#),(78 * #SettingsScale#),(6 * #SettingsScale#) | Fill Color 0,0,0,1 | Extend Outline
Outline=Stroke Color #InputBorder#,60 | StrokeWidth 1
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables ClockLayout "Analog" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Clock"][!Refresh]
ToolTipType=1
ToolTipText="Analog: a clock face with drawn hands, the day and date, and a day/night disc. Click to use it."

[LabelAnalog]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=TitleStyle
StringAlign=CENTERTOP
X=(80.0 * #SettingsScale#)
Y=(117 * #SettingsScale#)
Text="Analog"
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables ClockLayout "Analog" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Clock"][!Refresh]
ToolTipType=1
ToolTipText="Analog: a clock face with drawn hands, the day and date, and a day/night disc. Click to use it."

[TileCompactDigital]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(146 * #SettingsScale#)
Y=(41 * #SettingsScale#)
Shape=Rectangle 0,0,(233 * #SettingsScale#),(68 * #SettingsScale#),(6 * #SettingsScale#) | Fill Color 0,0,0,1 | Extend Outline
Outline=Stroke Color #InputBorder#,60 | StrokeWidth 1
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables ClockLayout "CompactDigital" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Clock"][!Refresh]
ToolTipType=1
ToolTipText="Compact: large digital time with the date. Click to use it."

[LabelCompactDigital]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=TitleStyle
StringAlign=CENTERTOP
X=(262.5 * #SettingsScale#)
Y=(117 * #SettingsScale#)
Text="Compact"
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables ClockLayout "CompactDigital" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Clock"][!Refresh]
ToolTipType=1
ToolTipText="Compact: large digital time with the date. Click to use it."

[TileCompactForecast]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(396 * #SettingsScale#)
Y=(41 * #SettingsScale#)
Shape=Rectangle 0,0,(233 * #SettingsScale#),(68 * #SettingsScale#),(6 * #SettingsScale#) | Fill Color 0,0,0,1 | Extend Outline
Outline=Stroke Color #InputBorder#,60 | StrokeWidth 1
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables ClockLayout "CompactForecast" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Clock"][!Refresh]
ToolTipType=1
ToolTipText="Compact + Forecast: large digital time with the date, over today's weather. Right-click the clock for the forecast. Click to use it."

[LabelCompactForecast]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=TitleStyle
StringAlign=CENTERTOP
X=(512.5 * #SettingsScale#)
Y=(117 * #SettingsScale#)
Text="Compact + Forecast"
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables ClockLayout "CompactForecast" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh "#ROOTCONFIG#\Clock"][!Refresh]
ToolTipType=1
ToolTipText="Compact + Forecast: large digital time with the date, over today's weather. Right-click the clock for the forecast. Click to use it."

;Light/Dark for the clock face, at the right end of the Layout heading.
[ModeTextClock]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(520 * #SettingsScale#)
Y=(10 * #SettingsScale#)
Text="Mode:"
AntiAlias=1

[MeasureToggleModeClock]
Meter=String
MeasureName=#ModeClock#
UpdateDivider=-1
IfMatch=Light
IfMatchAction=[!SetOption MeterToggleClockLight Text "#Checked#"][!SetOption MeterToggleClockDark Text "#Unchecked#"][!UpdateMeter *][!Refresh][!Refresh "#ROOTCONFIG#\Clock"][!Redraw]
IfNotMatchAction=[!SetOption MeterToggleClockDark Text "#Checked#"][!SetOption MeterToggleClockLight Text "#Unchecked#"][!UpdateMeter *][!Refresh][!Refresh "#ROOTCONFIG#\Clock"][!Redraw]

[ToggleModeClock]
;Track and knob in one meter, so the knob is always centered on the track.
;Everything is drawn 5 px in from the meter's corner so nothing is clipped.
;IndicatorPositionClock is 6 for Light (knob left) and 19 for Dark (knob right).
Meter=Shape
Container=ContainerSelection
X=(570 * #SettingsScale#)
Y=(8 * #SettingsScale#)
Shape=Rectangle (5 * #SettingsScale#),(5 * #SettingsScale#),#ButtonToggleW#,#ButtonToggleH#,#ButtonToggleR# | Fill Color #FontColor#,200 | StrokeColor #FontColor# | StrokeWidth #Spacing1#
Shape2=Ellipse ((5 + #IndicatorPositionClock# + 0.5) * #SettingsScale#),((5 + 6) * #SettingsScale#),(9 * #SettingsScale#) | Fill Color #FontEffectColor#,240 | StrokeColor #FontColor# | StrokeWidth #Spacing2#

[MeterToggleClockLight]
Meter=String
Group=Tips
Container=ContainerSelection
MeasureName=MeasureToggleModeClock
MeterStyle=ButtonStyle
FontColor=0,0,0,0
SolidColor=0,0,0,1
X=(572 * #SettingsScale#)
Y=(4 * #SettingsScale#)
H=(26 * #SettingsScale#)
W=(18 * #SettingsScale#)
Padding=0,0,0,0
;ButtonStyle centers its text; these click areas are placed by their top-left corner
StringAlign=LEFTTOP
LeftMouseUpAction=[!WriteKeyValue Variables ModeClock "Light" "#@#Clock\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables AnalogPrimaryColor "255,255,255" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables AnalogSecondaryColor "0,0,0" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables IndicatorPositionClock "6" "#@#Settings\SettingsVariables.user.inc"][!UpdateMeter MeasureToggleModeClock][!Refresh "#ROOTCONFIG#\Clock"][!Refresh][!Redraw]

ToolTipType=1
ToolTipText="Light clock face"

[MeterToggleClockDark]
Meter=String
Group=Tips
Container=ContainerSelection
MeasureName=MeasureToggleModeClock
MeterStyle=ButtonStyle
FontColor=0,0,0,0
SolidColor=0,0,0,1
X=(590 * #SettingsScale#)
Y=(4 * #SettingsScale#)
H=(26 * #SettingsScale#)
W=(18 * #SettingsScale#)
Padding=0,0,0,0
;ButtonStyle centers its text; these click areas are placed by their top-left corner
StringAlign=LEFTTOP
LeftMouseUpAction=[!WriteKeyValue Variables ModeClock "Dark" "#@#Clock\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables AnalogPrimaryColor "0,0,0" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables AnalogSecondaryColor "255,255,255" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables IndicatorPositionClock "19" "#@#Settings\SettingsVariables.user.inc"][!UpdateMeter MeasureToggleModeClock][!UpdateMeter MeasureToggleModeClock][!Refresh "#ROOTCONFIG#\Clock"][!Refresh][!Redraw]
ToolTipType=1
ToolTipText="Dark clock face"

[];===============================================================
;----------------------------- Text ------------------------------
;=================================================================

[TextContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(210 * #SettingsScale#) | Extend Odd
X=0
Y=(150 * #SettingsScale#)
Odd=#Odd#

[TextTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(160 * #SettingsScale#)
Text="Text:"
AntiAlias=1

[TextInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(163 * #SettingsScale#)
Text="The time, seconds and date. Glow is the outline around the text."
AntiAlias=1

[FontSelectionText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(200 * #SettingsScale#)
Text="Time Font"
AntiAlias=1

[FontDropDown]
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(195 * #SettingsScale#)
Shape=Rectangle 0,0,(170 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The font of the time, seconds and date, for the Compact layout in use. Each font has its own layout made to fill the clock."

[FontDropDownText]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=LEFTCENTER
X=(202 * #SettingsScale#)
Y=(210 * #SettingsScale#)
W=(140 * #SettingsScale#)
ClipString=1
Text="[#FontFace[#ClockLayout]]"
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The font of the time, seconds and date, for the Compact layout in use. Each font has its own layout made to fill the clock."

[FontDropDownCarrot]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=(350 * #SettingsScale#)
Y=(210 * #SettingsScale#)
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The font of the time, seconds and date, for the Compact layout in use. Each font has its own layout made to fill the clock."

[FontColorTimeText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(240 * #SettingsScale#)
Text="Time Color"
AntiAlias=1

[MeterFontColorTime]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(235 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontColorTimeValue]

[ChipFontColorTime] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(240 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontColorTime# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorTime"][!SetVariable PickFile "#@#Clock\Settings\VariablesClock.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (266 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterFontColorTimeValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(240 * #SettingsScale#)
InitialText=#FontColorTime#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontColorTime "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterFontColorTimeValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The time. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[FontEffectColorTimeText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(240 * #SettingsScale#)
Text="Time Glow"
AntiAlias=1

[MeterFontEffectColorTime]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(235 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontEffectColorTimeValue]

[ChipFontEffectColorTime] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(240 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontEffectColorTime# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontEffectColorTime"][!SetVariable PickFile "#@#Clock\Settings\VariablesClock.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (266 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterFontEffectColorTimeValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(240 * #SettingsScale#)
InitialText=#FontEffectColorTime#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontEffectColorTime "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterFontEffectColorTimeValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The glow around the time. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[FontColorSecondsText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(280 * #SettingsScale#)
Text="Seconds Color"
AntiAlias=1

[MeterFontColorSeconds]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(275 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontColorSecondsValue]

[ChipFontColorSeconds] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(280 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontColorSeconds# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorSeconds"][!SetVariable PickFile "#@#Clock\Settings\VariablesClock.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (306 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterFontColorSecondsValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(280 * #SettingsScale#)
InitialText=#FontColorSeconds#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontColorSeconds "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterFontColorSecondsValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The seconds and AM/PM. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[FontEffectColorSecondsText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(280 * #SettingsScale#)
Text="Seconds Glow"
AntiAlias=1

[MeterFontEffectColorSeconds]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(275 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontEffectColorSecondsValue]

[ChipFontEffectColorSeconds] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(280 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontEffectColorSeconds# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontEffectColorSeconds"][!SetVariable PickFile "#@#Clock\Settings\VariablesClock.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (306 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterFontEffectColorSecondsValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(280 * #SettingsScale#)
InitialText=#FontEffectColorSeconds#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontEffectColorSeconds "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterFontEffectColorSecondsValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The glow around the seconds and AM/PM. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[FontColorDateText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(320 * #SettingsScale#)
Text="Date Color"
AntiAlias=1

[MeterFontColorDate]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(315 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontColorDateValue]

[ChipFontColorDate] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(320 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontColorDate# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorDate"][!SetVariable PickFile "#@#Clock\Settings\VariablesClock.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (346 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterFontColorDateValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(320 * #SettingsScale#)
InitialText=#FontColorDate#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontColorDate "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterFontColorDateValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The date, on every layout. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[FontEffectColorDateText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(320 * #SettingsScale#)
Text="Date Glow"
AntiAlias=1

[MeterFontEffectColorDate]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(315 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontEffectColorDateValue]

[ChipFontEffectColorDate] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(320 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontEffectColorDate# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontEffectColorDate"][!SetVariable PickFile "#@#Clock\Settings\VariablesClock.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (346 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterFontEffectColorDateValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(320 * #SettingsScale#)
InitialText=#FontEffectColorDate#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontEffectColorDate "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterFontEffectColorDateValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The glow around the date. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[];===============================================================
;----------------------------- Hands -----------------------------
;=================================================================

[HandsContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(135 * #SettingsScale#) | Extend Even
X=0
Y=(360 * #SettingsScale#)
Even=#Even#

[HandsTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(370 * #SettingsScale#)
Text="Hands:"
AntiAlias=1

[HandsInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(373 * #SettingsScale#)
Text="The Analog clock. Light and Dark above also set the outline."
AntiAlias=1

[HandColorHourText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(410 * #SettingsScale#)
Text="Hour Hand"
AntiAlias=1

[MeterHandColorHour]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(405 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterHandColorHourValue]

[ChipHandColorHour] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(410 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #HandColorHour# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "HandColorHour"][!SetVariable PickFile "#@#Clock\Settings\VariablesUser.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (436 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterHandColorHourValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(410 * #SettingsScale#)
InitialText=#HandColorHour#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables HandColorHour "[$Input]" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterHandColorHourValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The hour hand. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[HandColorMinuteText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(410 * #SettingsScale#)
Text="Minute Hand"
AntiAlias=1

[MeterHandColorMinute]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(405 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterHandColorMinuteValue]

[ChipHandColorMinute] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(410 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #HandColorMinute# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "HandColorMinute"][!SetVariable PickFile "#@#Clock\Settings\VariablesUser.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (436 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterHandColorMinuteValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(410 * #SettingsScale#)
InitialText=#HandColorMinute#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables HandColorMinute "[$Input]" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterHandColorMinuteValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The minute hand. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[HandColorSecondText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(450 * #SettingsScale#)
Text="Second Hand"
AntiAlias=1

[MeterHandColorSecond]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(445 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterHandColorSecondValue]

[ChipHandColorSecond] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(450 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #HandColorSecond# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "HandColorSecond"][!SetVariable PickFile "#@#Clock\Settings\VariablesUser.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (388 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterHandColorSecondValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(450 * #SettingsScale#)
InitialText=#HandColorSecond#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables HandColorSecond "[$Input]" "#@#Clock\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterHandColorSecondValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The second hand. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[AnalogSecondaryColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(450 * #SettingsScale#)
Text="Outline"
AntiAlias=1

[MeterAnalogSecondaryColor]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(445 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterAnalogSecondaryColorValue]

[ChipAnalogSecondaryColor] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(450 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #AnalogSecondaryColor# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "AnalogSecondaryColor"][!SetVariable PickFile "#@#Clock\Settings\VariablesClock.user.inc"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (388 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterAnalogSecondaryColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(450 * #SettingsScale#)
InitialText=#AnalogSecondaryColor#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables AnalogSecondaryColor "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterAnalogSecondaryColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The outline of the hands and the clock's edge, on every layout. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

;=================================================================
;--------------------------- Position ----------------------------
;=================================================================
;Same layout as Position on the Monitor and FPS pages. Same grid as the rest of the page:
;labels at x 40 and 360, boxes at x 190 and 510, rows 40 apart.
[PositionContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle #Spacing1#,0,#ContainerSelectionW#,(80 * #SettingsScale#) | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
Y=(495 * #SettingsScale#)

Odd=#Odd#

[PositionTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(505 * #SettingsScale#)
Text="Position:"
AntiAlias=1

[PositionInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(508 * #SettingsScale#)
Text="Moves the time and date inside the Compact face. Press Enter to save."
AntiAlias=1

;-------------------- Text Offset X ---------------------------
[ClockTextXText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(545 * #SettingsScale#)
Text="Text Offset X"
AntiAlias=1

[MeterClockTextX]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(540 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterClockTextXValue]

[MeterClockTextXValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxInputMdSpacingY#r
InitialText=#ClockTextX#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables ClockTextX "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterClockTextXValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

;-------------------- Text Offset Y ---------------------------
[ClockTextYText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(545 * #SettingsScale#)
Text="Text Offset Y"
AntiAlias=1

[MeterClockTextY]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(540 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterClockTextYValue]

[MeterClockTextYValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxInputMdSpacingY#r
InitialText=#ClockTextY#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables ClockTextY "[$Input]" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"]
OnDismissAction=[!TextEdit:Reset MeterClockTextYValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[OffPosition]
Meter=Shape
Container=ContainerSelection
Group=OffText | Tips
X=(32 * #SettingsScale#)
Y=(533 * #SettingsScale#)
Shape=Rectangle 0,0,(616 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="The Analog clock has no time text to move. Pick a Compact layout to use these."

;------------------- Washes over options not in use -------------------
; Shown by MeasureLayoutSelection.

[OffFont]
Meter=Shape
Container=ContainerSelection
Group=OffText | Tips
X=(32 * #SettingsScale#)
Y=(188 * #SettingsScale#)
Shape=Rectangle 0,0,(616 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="The Analog clock has no time text. Pick a Compact layout to change its font."

[OffTime]
Meter=Shape
Container=ContainerSelection
Group=OffText | Tips
X=(32 * #SettingsScale#)
Y=(228 * #SettingsScale#)
Shape=Rectangle 0,0,(616 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="The Analog clock has no time text."

[OffSeconds]
Meter=Shape
Container=ContainerSelection
Group=OffText | Tips
X=(32 * #SettingsScale#)
Y=(268 * #SettingsScale#)
Shape=Rectangle 0,0,(616 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="The Analog clock has no seconds text."

[OffHands]
Meter=Shape
Container=ContainerSelection
Group=OffHands | Tips
X=(32 * #SettingsScale#)
Y=(398 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(80 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Only the Analog clock has hands."

[OffHandsMinute]
Meter=Shape
Container=ContainerSelection
Group=OffHands | Tips
X=(352 * #SettingsScale#)
Y=(398 * #SettingsScale#)
Shape=Rectangle 0,0,(300 * #SettingsScale#),(40 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color [#Wash[#Mode]] | StrokeWidth 0
Hidden=1
LeftMouseUpAction=#CloseDropDowns#
ToolTipType=1
ToolTipText="Only the Analog clock has hands."

;------------------------ Font list ------------------------

[FontDropDownBox]
Meter=Shape
Group=FontDrop
X=(#ContainerSelectionX# + (190 * #SettingsScale#))
Y=(#ContainerSelectionY# + (227 * #SettingsScale#))
Shape=Rectangle 0,0,(170 * #SettingsScale#),(150 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[FontDropTRLCD]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontDrop
W=(146 * #SettingsScale#)
X=([FontDropDownBox:X])
Y=([FontDropDownBox:Y] + (15 * #SettingsScale#))
Text="TR LCD (not included)"
FontSize=(9 * #SettingsScale#)
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables "FontFace#ClockLayout#" "TR LCD" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables "FontKey#ClockLayout#" "TRLCD" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"][!HideMeterGroup "FontDrop"]
ToolTipType=1
ToolTipText="A digital LCD look. Not included: install it yourself."

[FontDropDSEG]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontDrop
W=(146 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="DSEG"
FontFace=DSEG14 Classic
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables "FontFace#ClockLayout#" "DSEG7 Classic" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables "FontKey#ClockLayout#" "DSEG" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"][!HideMeterGroup "FontDrop"]
ToolTipType=1
ToolTipText="An LCD look, like a digital watch."

[FontDropSquareSansSerif7]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontDrop
W=(146 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Square Sans Serif 7"
FontFace=Square Sans Serif 7
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables "FontFace#ClockLayout#" "Square Sans Serif 7" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables "FontKey#ClockLayout#" "SquareSansSerif7" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"][!HideMeterGroup "FontDrop"]
ToolTipType=1
ToolTipText="A wide, square digital look."

[FontDropSegoeUI]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontDrop
W=(146 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Segoe UI"
FontFace=Segoe UI
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables "FontFace#ClockLayout#" "Segoe UI" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables "FontKey#ClockLayout#" "SegoeUI" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"][!HideMeterGroup "FontDrop"]
ToolTipType=1
ToolTipText="The Windows font. Even, bold numbers."

[FontDropRoboto]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontDrop
W=(146 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Roboto"
FontFace=Roboto
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables "FontFace#ClockLayout#" "Roboto" "#@#Clock\Settings\VariablesClock.user.inc"][!WriteKeyValue Variables "FontKey#ClockLayout#" "Roboto" "#@#Clock\Settings\VariablesClock.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Clock"][!HideMeterGroup "FontDrop"]
ToolTipType=1
ToolTipText="A clean modern font."

[ColorPopupInclude]
@IncludeColorPopup=#@#Settings\ColorPopup.inc
