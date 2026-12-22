[MeterSunPath]
Meter=Shape
Container=Clip
Group=DropDown
X=(#scale#*5)
Y=(#scale#*90)
Shape=Arc (#scale#*11.25),0,(#scale#*200),0,(#scale#*100),(#scale#*100) | Extend MyModifiers1
MyModifiers1=StrokeWidth 2 | Stroke Color 185,185,185,170 | StrokeDashes 3,3
UpdateDivider=-1
Hidden=1

[MeterMoon]
Meter=Shape
Container=Clip
Group=DropDown
X=(#scale#*5)
Y=(#scale#*90)
Shape=Ellipse ((#scale#*105.625) + (#scale#*100) * Cos(2.8040 - 2.4664 * #WxMoonProgress#)), ((#WxMoonProgress# < 0 || #WxMoonProgress# > 1) ? 999 : ((#scale#*33.07) - (#scale#*100) * Sin(2.8040 - 2.4664 * #WxMoonProgress#))), (#scale#*12.5) | StrokeWidth (#scale#*3) | Stroke Color 255,255,255,50 | Fill RadialGradient MyGradient1
MyGradient1=3,2 | 192,192,192 ; 0.0 | 60,60,60 ; 1.0
DynamicVariables=1
Hidden=1

[MeterSun]
Meter=Shape
Container=Clip
Group=DropDown
X=(#scale#*5)
Y=(#scale#*90)
Shape=Ellipse ((#scale#*105.625) + (#scale#*100) * Cos(2.8040 - 2.4664 * #WxSunProgress#)), ((#WxSunProgress# < 0 || #WxSunProgress# > 1) ? 999 : ((#scale#*33.07) - (#scale#*100) * Sin(2.8040 - 2.4664 * #WxSunProgress#))), (#scale#*12) | StrokeWidth (#scale#*1) | Stroke Color 255,120,0 | Fill RadialGradient MyGradient1
MyGradient1=3,2 | 255,140,0 ; 0.0 | 255,215,0 ; 1.0
DynamicVariables=1
Hidden=1

[MeterIcon]
Meter=IMAGE
ImageName=#@#Clock\Icon\#WxIcon#.png
Group=DropDown
X=(#scale#*2)
Y=(#scale#*0)r
W=(#scale#*45)
H=(#scale#*45)
ToolTipTitle=#WxPlace#
ToolTipType=1
ToolTipWidth=250
ToolTipText="#WxUpdated# #WxTimeZone##CRLF##CRLF#Feels Like #WxFeelsLike#[\x00B0]#CRLF#Wind #WxWindDir# #WxWindSpeed# #WxSpeedUnit##CRLF#Humidity #WxHumidity#%#CRLF#Pressure #WxPressure# #WxPressureUnit##CRLF#Visibility #WxVisibility# #WxVisibilityUnit##CRLF##CRLF# [\x263C][\x2191]  #WxSunrise#     [\x263C][\x2193]  #WxSunset##CRLF# [\x263E] [\x2191]  #WxMoonrise#      [\x263E] [\x2193]  #WxMoonset#"
DynamicVariables=1
Hidden=1

[MeterConditions]
Meter=String
MeterStyle=stringstyle3
Group=DropDown
ClipString=1
X=(#scale#*50)
Y=(#scale#*12)r
W=(#scale#*145)
H=(#scale#*20)
Text="#WxCondition#"
Hidden=1

[MeterTEMPHi]
Meter=String
MeterStyle=stringstyle6
Group=DropDown
X=(#scale#*230)
Y=([MeterConditions:X] - (#scale#*-14))
W=(#scale#*45)
H=(#scale#*20)
Text="[\x2191]#WxHigh1#[\x00B0]"
Hidden=1

[MeterTEMP]
Meter=String
MeterStyle=stringstyle4
Group=DropDown
X=(#scale#*50)
Y=(#scale#*25)r
W=(#scale#*35)
H=(#scale#*50)
Text="#WxTemp#[\x00B0]"
Hidden=1

[drop]
Meter=IMAGE
ImageName=#@#Clock\Icon\#WxRainIcon#.png
Greyscale=#WxSmallIconGrey#
ImageTint=#WxRainTint#
DynamicVariables=1
Group=DropDown
X=(#scale#*30)r
Y=(#scale#*-7)r
W=(#scale#*18)
H=(#scale#*16)
Hidden=1

[MeterPP]
Meter=String
MeterStyle=stringstyle5
FontColor=120,170,255,200
FontEffectColor=30,0,75,255
Group=DropDown
X=(#scale#*17)r
Y=(#scale#*-1)r
W=(#scale#*50)
H=(#scale#*20)
Text="#WxRain1#%"
Hidden=1

[Humidity]
Meter=IMAGE
ImageName=#@#Clock\Icon\#WxHumidityIcon#.png
Greyscale=#WxSmallIconGrey#
ImageTint=#WxHumidityTint#
DynamicVariables=1
Group=DropDown
X=(#scale#*40)r
Y=(#scale#*1)r
W=(#scale#*14)
H=(#scale#*17)
Hidden=1

[MeterHumidity]
Meter=String
MeterStyle=stringstyle5
FontColor=180,200,0,200
Group=DropDown
X=(#scale#*17)r
Y=(#scale#*-1)r
W=(#scale#*55)
H=(#scale#*20)
Text="#WxHumidity#%"
Hidden=1

[MeterTEMPLo]
Meter=String
MeterStyle=stringstyle7
Group=DropDown
X=(#scale#*230)
Y=(#scale#*0)r
W=(#scale#*45)
H=(#scale#*20)
Text="[\x2193]#WxLow1#[\x00B0]"
Hidden=1

[ForecastIcon1]
Meter=IMAGE
ImageName=#@#Clock\Icon\#WxDayIcon2#.png
Group=DropDown
X=(#scale#*10)
Y=(#scale#*97)
;W=(#scale#*45)
H=(#scale#*50)
ToolTipText="#WxDayCondition2#"
DynamicVariables=1
Hidden=1

[ForecastTempHi1]
Meter=String
MeterStyle=stringstyle6
StringAlign=CENTERCENTER
Group=DropDown
X=(#scale#*25)r
Y=(#scale#*60)r
W=(#scale#*72)
H=(#scale#*60)
Text="#WxHigh2#[\x00B0]"
Hidden=1

[ForecastTempLo1]
Meter=String
MeterStyle=stringstyle7
StringAlign=CENTERCENTER
Group=DropDown
X=(#scale#*0)r
Y=(#scale#*20)r
W=(#scale#*72)
H=(#scale#*60)
Text="#WxLow2#[\x00B0]"
Hidden=1

[Forecast1]
Meter=String
Group=DropDown
MeterStyle=stringstyle3
StringAlign=CENTERCENTER
X=(#scale#*0)r
Y=(#scale#*30)r
W=(#scale#*81)
H=(#scale#*70)
Text=#WxDayName2#
Hidden=1
ClipString=1

[ForecastIcon2]
Meter=IMAGE
ImageName=#@#Clock\Icon\#WxDayIcon3#.png
Group=DropDown
X=(#scale#*90)
Y=(#scale#*97)
;W=(#scale#*45)
H=(#scale#*50)
ToolTipText="#WxDayCondition3#"
DynamicVariables=1
Hidden=1

[ForecastTempHi2]
Meter=String
MeterStyle=stringstyle6
StringAlign=CENTERCENTER
Group=DropDown
X=(#scale#*25)r
Y=(#scale#*60)r
W=(#scale#*72)
H=(#scale#*60)
Text="#WxHigh3#[\x00B0]"
Hidden=1

[ForecastTempLo2]
Meter=String
MeterStyle=stringstyle7
StringAlign=CENTERCENTER
Group=DropDown
X=(#scale#*0)r
Y=(#scale#*20)r
W=(#scale#*72)
H=(#scale#*60)
Text="#WxLow3#[\x00B0]"
Hidden=1

[Forecast2]
Meter=String
Group=DropDown
MeterStyle=stringstyle3
StringAlign=CENTERCENTER
X=(#scale#*0)r
Y=(#scale#*30)r
W=(#scale#*81)
H=(#scale#*70)
Text=#WxDayName3#
Hidden=1
ClipString=1

[ForecastIcon3]
Meter=IMAGE
ImageName=#@#Clock\Icon\#WxDayIcon4#.png
Group=DropDown
X=(#scale#*165)
Y=(#scale#*97)
;W=(#scale#*45)
H=(#scale#*50)
ToolTipText="#WxDayCondition4#"
DynamicVariables=1
Hidden=1

[ForecastTempHi3]
Meter=String
MeterStyle=stringstyle6
StringAlign=CENTERCENTER
Group=DropDown
X=(#scale#*25)r
Y=(#scale#*60)r
W=(#scale#*72)
H=(#scale#*60)
Text="#WxHigh4#[\x00B0]"
Hidden=1

[ForecastTempLo3]
Meter=String
MeterStyle=stringstyle7
StringAlign=CENTERCENTER
Group=DropDown
X=(#scale#*0)r
Y=(#scale#*20)r
W=(#scale#*72)
H=(#scale#*60)
Text="#WxLow4#[\x00B0]"
Hidden=1

[Forecast3]
Meter=String
Group=DropDown
MeterStyle=stringstyle3
StringAlign=CENTERCENTER
X=(#scale#*0)r
Y=(#scale#*30)r
W=(#scale#*81)
H=(#scale#*70)
Text=#WxDayName4#
Hidden=1
ClipString=1