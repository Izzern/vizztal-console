; Compact Digital Clock Style

[];===============================================================
;-------------------------- Containers ---------------------------
;=================================================================
[ContainerBG]
Meter=Shape
Shape=Rectangle 0,0,#ContainerBGW#,#ContainerBGH#,#CompactR# | Fill color #AnalogPrimaryColor#,255 | StrokeWidth #CompactStrokeW# | Stroke Color #AnalogSecondaryColor#,255
X=0
Y=0

[BG]
Meter=Shape
Container=ContainerBG
Shape=Rectangle 0,0,#CompactW#,#CompactH#,#CompactR# | Fill color #AnalogPrimaryColor#,#BGAlpha# | StrokeWidth #CompactStrokeW# | Stroke Color #AnalogSecondaryColor#,50
X=#BGOffset#
Y=#BGOffset#

[];==================================
;------------- METERS ---------------
;====================================
; The time, seconds, AM/PM and date are placed by the time font's own layout
; (Compact clock fonts in VariablesClock.defaults.inc).
[MeterHour]
Meter=STRING
MeterStyle=stringstyleTime
FontFace=#FontFaceCompactDigital#
MeasureName=MeasureTime
StringAlign=CENTERTOP
FontSize=([#FontTimeSize[#FontKeyCompactDigital]] * #Scale#)
InlineSetting=CharacterSpacing | ([#FontTimeSpaceL[#FontKeyCompactDigital]] * #Scale#) | ([#FontTimeSpaceR[#FontKeyCompactDigital]] * #Scale#)
X=([#FontTimeX[#FontKeyCompactDigital]] * #Scale# + #ClockTextX# * #Scale#)
Y=([#FontTimeY[#FontKeyCompactDigital]] * #Scale# + #ClockTextY# * #Scale#)
Text="%1"
DynamicVariables=1

[MeterBlink]
Meter=STRING
MeterStyle=stringstyleTime
FontFace=#FontFaceCompactDigital#
FontColor=#FontColorTime#,[MeasureBlink]
FontEffectColor=#FontEffectColorTime#,[MeasureBlink]
StringAlign=CENTERTOP
FontSize=([#FontTimeSize[#FontKeyCompactDigital]] * #Scale#)
InlineSetting=CharacterSpacing | 0 | 0
X=([#FontBlinkX[#FontKeyCompactDigital]] * #Scale# + #ClockTextX# * #Scale#)
Y=([#FontBlinkY[#FontKeyCompactDigital]] * #Scale# + #ClockTextY# * #Scale#)
Text=":"
DynamicVariables=1

[MeterSeconds]
Meter=String
MeterStyle=stringstyleSeconds
FontFace=#FontFaceCompactDigital#
MeasureName=MeasureSeconds
StringAlign=LEFTTOP
FontSize=([#FontSecSize[#FontKeyCompactDigital]] * #Scale#)
StringStyle=[#FontSecStyle[#FontKeyCompactDigital]]
InlineSetting=CharacterSpacing | #Spacing1# | #TextSecondSpacing#
X=([#FontSecX[#FontKeyCompactDigital]] * #Scale# + #ClockTextX# * #Scale#)
Y=([#FontSecY[#FontKeyCompactDigital]] * #Scale# + #ClockTextY# * #Scale#)
Text="%1"
DynamicVariables=1

[MeterAmPm]
Meter=STRING
MeterStyle=stringstyleSeconds
FontFace=[#FontTextFace[#FontKeyCompactDigital]]
MeasureName=MeasureAmPm
StringAlign=LEFTTOP
FontSize=([#FontSecSize[#FontKeyCompactDigital]] * #Scale#)
StringStyle=[#FontSecStyle[#FontKeyCompactDigital]]
X=([#FontSecX[#FontKeyCompactDigital]] * #Scale# + #ClockTextX# * #Scale#)
Y=([#FontAmPmY[#FontKeyCompactDigital]] * #Scale# + #ClockTextY# * #Scale#)
Text="%1"
DynamicVariables=1
UpdateDivider=60
[MeterSettings]
Meter=Image
ImageName=#@#Clock\Icon\Gears.png
GrayScale=1
ImageTint=#AnalogSecondaryColor#
; Bottom right corner of the clock.
X=(#BGOffset# + #CompactW# - #GearW# - (3 * #Scale#))
Y=(#BGOffset# + #CompactH# - #GearW# - (3 * #Scale#))
W=#GearW#
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Clock\Settings\Panels\ClockSystem" "#@#Settings\Selection.user.inc"][!ToggleConfig "#ROOTCONFIG#\Settings" "Settings.ini"]
ToolTipType=1
ToolTipTitle="#WxPlace# [\x2014] #WxTemp#[\x00B0] (#WxCondition#)"
ToolTipWidth=280
ToolTipText="Feels Like: #WxFeelsLike#[\x00B0] | Humidity: #WxHumidity#% | Wind: #WxWindDir# #WxWindSpeed# #WxSpeedUnit##CRLF#[\x263C][\x2191] #WxSunrise#   [\x263C][\x2193] #WxSunset##CRLF#[\x263E][\x2191] #WxMoonrise#   [\x263E][\x2193] #WxMoonset# (#WxMoonPhase#)#CRLF##CRLF##WxSummary##CRLF##CRLF#Left-click: Settings | Right-click: Forecast Dropdown"
DynamicVariables=1

[MeterDate]
Meter=STRING
MeterStyle=stringstyleDate
FontFace=[#FontTextFace[#FontKeyCompactDigital]]
MeasureName=MeasureDate
StringAlign=CENTERBOTTOM
FontSize=([#FontDateSize[#FontKeyCompactDigital]] * #Scale#)
W=#CompactW#
X=(#CompactW# / 2 + #ClockTextX# * #Scale#)
Y=([#FontDateY[#FontKeyCompactDigital]] * #Scale# + #ClockTextY# * #Scale#)
Text="%1"
DynamicVariables=1
UpdateDivider=60
