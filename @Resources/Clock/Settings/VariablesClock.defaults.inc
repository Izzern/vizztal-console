[Variables]
@includeVarsUser=#@#Clock\Settings\VariablesUser.inc
@IncludeMeasures=#@#Clock\Settings\MeasuresWeather.inc


;---------- Time Formatting -----------
AMPMCompact=%p
DayAnalog=%a
DateAnalog=%d
DateCompact=%A, %B %#d, %Y
; (The Compact layouts use FontDateFmt<font> below instead.)
HourAnalog=%#I
HourCompact=%I
MinuteAnalog=%#M
SecondAnalog=%#S
SecondCompact=%S
TimeCompact=%I %M

;---------- Size & Position -----------
; Settings > Clock > Style > Position: moves the time and date of the
; Compact layouts right (+X) or down (+Y), in pixels at Scale 1.
ClockTextX=0
ClockTextY=0

AnalogD=(60 * #Scale#)
AnalogR=(#AnalogD# / 2)
AnalogR1=(#AnalogR# + (1 * #Scale#))

BGOffset=(2 * #Scale#)

ClockHandY=(-2.5 * #Spacing1#)
CircleX=(#AnalogR# + #Spacing1#)
CircleY=(33.3 * #Scale#)
CircleR=(2 * #Scale#)
CircleStrokeWidth=(1.5 * #Scale#)
CircleButtonR=(5 * #Scale#)

CompactH=(60 * #Scale#)
CompactW=(235 * #Scale#)
CompactR=(8 * #Scale#)
CompactStrokeW=(2 * #Scale#)

ContainerBGW=(#CompactW# + (2 * #Scale#))
ContainerBGH=(#CompactH# + (2 * #Scale#))

DateH=(20 * #Scale#)
DateY=(27 * #Scale#)

DayDateH=(15 * #Scale#)
DayDateW=(10 * #Scale#)
DayDateY=(42 * #Scale#)

DayNightW=(#AnalogD# - (20 * #Scale#))
DayNightH=(#AnalogD# - (20 * #Scale#))
DayNightOffSetX=(11 * #Scale#)
DayNightOffSetY=(11 * #Scale#)
DayNightLineStart=(3 * #Scale#)
DayNightLineLength=(19 * #Scale#)
DayNightStartAngle=(Rad(200))
DayNightRotationAngle=(Rad(140))

GearX=(214 * #Scale#)
GearY=(13 * #Scale#)
GearW=(14 * #Scale#)

HandW=(2 * #Scale#)
HandBGW=(3 * #Scale#)
HandHourRotateY=(16 * #Scale#)
HandMinuteRotateY=(25 * #Scale#)
HandSecondRotateY=(27 * #Scale#)
HandRotateX=(#HandW# / 2)
HandRotateBGX=(#HandBGW# / 2)
HandImgW=(80 * #Scale#)
HandHourImgH=(#AnalogR# / 1.45)
HandMinuteImgH=(#AnalogR# / 1.15)
HandSecondImgH=(#AnalogR# - #CompactStrokeW#)

LineStartY=(33 * #Scale#)
LineSencondEndY=(6 * #Scale#)
LineMinuteEndY=(8 * #Scale#)
LineHourEndY=(17 * #Scale#)

Spacing1=(1 * #Scale#)

TextAMPMY=(15 * #Scale#)
TextHourX=(95 * #Scale#)
TextSecondX=(187 * #Scale#)
TextSecondY=(4 * #Scale#)
TextSecondSpacing=(2.5 * #Scale#)

;======================================
;----------- Fonts & Colors -----------
;======================================
AnalogPrimaryColor=0,0,0
AnalogSecondaryColor=255,255,255

BGAlpha=70
BGColor=0,0,0

; Text colors are R,G,B. Settings > Clock > Style has pickers for them, which
; save to VariablesClock.user.inc. The glow is the outline around the text.
FontColorDate=7,190,184
FontColorSeconds=7,190,184
FontColorTime=0,187,249

FontEffectColorDate=0,0,0
FontEffectColorSeconds=155,93,229
FontEffectColorTime=241,91,181

; How solid the text and its glow are, 0-255
TextAlpha=200
DateGlowAlpha=150

; Fonts. The time font is set for each Compact layout (FontFace<ClockLayout>).
; Square Sans Serif 7 and Roboto ship in @Resources\Fonts.
; Named apart from the Settings window's own FontFace, which this file must not replace.
FontFaceClock=Square Sans Serif 7
FontFaceDate=Segoe UI
FontFaceCompactDigital=Square Sans Serif 7
FontFaceCompactForecast=Square Sans Serif 7
FontFaceAnalog=#FontFaceDate#
FontKeyCompactDigital=SquareSansSerif7
FontKeyCompactForecast=SquareSansSerif7

; ---------- Compact clock fonts ----------
; Each time font has its own hand-tuned layout, in pixels at Scale 1, the
; way the original TR LCD and Square Sans Serif 7 layouts were made. Change
; these numbers to move things (in VariablesClock.user.inc to keep them).
;   TextFace    font of the date and AM/PM
;   Time<...>   size (pt), letter spacing before|after each digit, and the
;               middle (X) and top (Y) of the time; the time is "12 34"
;   Blink<...>  where the blinking colon goes
;   Sec<...>    seconds size (pt), left edge (X) and top (Y)
;   AmPmY       top of AM/PM, under the seconds
;   SecStyle    BOLD or NORMAL for the seconds and AM/PM
;   Date<...>   date size (pt), its bottom (Y) and its format
; The date uses the time's font, except with DSEG. TR LCD and Square Sans Serif 7 are wide,
; so they get the short date.
; TRLCD: Your original Compact + Forecast layout.
FontTextFaceTRLCD=TR LCD
FontTimeSizeTRLCD=28
FontTimeSpaceLTRLCD=4
FontTimeSpaceRTRLCD=2
FontTimeXTRLCD=90
FontTimeYTRLCD=0
FontBlinkXTRLCD=92.25
FontBlinkYTRLCD=-5
FontSecSizeTRLCD=13
FontSecXTRLCD=181
FontSecYTRLCD=3
FontAmPmYTRLCD=20
FontSecStyleTRLCD=BOLD
FontDateSizeTRLCD=11
FontDateYTRLCD=60
FontDateFmtTRLCD=%a, %b %#d, %Y
; SquareSansSerif7: The original Compact layout.
FontTextFaceSquareSansSerif7=Square Sans Serif 7
FontTimeSizeSquareSansSerif7=35
FontTimeSpaceLSquareSansSerif7=1.5
FontTimeSpaceRSquareSansSerif7=-1
FontTimeXSquareSansSerif7=95
FontTimeYSquareSansSerif7=0
FontBlinkXSquareSansSerif7=97.25
FontBlinkYSquareSansSerif7=0
FontSecSizeSquareSansSerif7=13
FontSecXSquareSansSerif7=187
FontSecYSquareSansSerif7=4
FontAmPmYSquareSansSerif7=19
FontSecStyleSquareSansSerif7=BOLD
FontDateSizeSquareSansSerif7=11
FontDateYSquareSansSerif7=57
FontDateFmtSquareSansSerif7=%a, %b %#d, %Y
; DSEG: Matched to the TR LCD layout. Its comma takes a whole digit, so the date has periods and wide gaps.
FontTextFaceDSEG=DSEG14 Classic
FontTimeSizeDSEG=24
FontTimeSpaceLDSEG=4.5
FontTimeSpaceRDSEG=4.5
FontTimeXDSEG=95
FontTimeYDSEG=7
FontBlinkXDSEG=95
FontBlinkYDSEG=7
FontSecSizeDSEG=11
FontSecXDSEG=188
FontSecYDSEG=6
FontAmPmYDSEG=24
FontSecStyleDSEG=BOLD
FontDateSizeDSEG=10
FontDateYDSEG=59
FontDateFmtDSEG=%a.   %b.   %#d.   %Y
; SegoeUI: Matched to the TR LCD layout.
FontTextFaceSegoeUI=Segoe UI
FontTimeSizeSegoeUI=32
FontTimeSpaceLSegoeUI=4
FontTimeSpaceRSegoeUI=4
FontTimeXSegoeUI=97
FontTimeYSegoeUI=-10
FontBlinkXSegoeUI=97
FontBlinkYSegoeUI=-10
FontSecSizeSegoeUI=13
FontSecXSegoeUI=190
FontSecYSegoeUI=-1
FontAmPmYSegoeUI=18
FontSecStyleSegoeUI=NORMAL
FontDateSizeSegoeUI=10
FontDateYSegoeUI=59
FontDateFmtSegoeUI=%A, %B %#d, %Y
; Roboto: Matched to the TR LCD layout.
FontTextFaceRoboto=Roboto
FontTimeSizeRoboto=32
FontTimeSpaceLRoboto=4.5
FontTimeSpaceRRoboto=4.5
FontTimeXRoboto=104
FontTimeYRoboto=-4
FontBlinkXRoboto=104
FontBlinkYRoboto=-4
FontSecSizeRoboto=13
FontSecXRoboto=190
FontSecYRoboto=2
FontAmPmYRoboto=20
FontSecStyleRoboto=NORMAL
FontDateSizeRoboto=10
FontDateYRoboto=59
FontDateFmtRoboto=%A, %B %#d, %Y
FontKeyAnalog=SegoeUI

FontSizeXS=(9 * #Scale#)
FontSizeSm=(10 * #Scale#)
FontSizeMd=(13 * #Scale#)
FontSizeLg=(35 * #Scale#)

GearColor=150,150,150,200

HandAlpha=255
HandBGAlpha=200

StrokeColor=255,255,255

[];====================================
;--------------- Styles ---------------
;======================================
[stringstyleTime] ;Time
FontColor=#FontColorTime#,#TextAlpha#
FontEffectColor=#FontEffectColorTime#,#TextAlpha#
FontFace=#FontFaceClock#
FontSize=#FontSizeLg#
FontWeight=5
InlineSetting=CharacterSpacing | (1.5 * #Scale#)  | (-1 * #Scale#)
StringAlign=CENTERTOP
StringCase=NONE
StringEffect=BORDER
StringStyle=BOLD
AntiAlias=1
ClipString=1

[stringstyleSeconds] ;SecondAMPM
FontColor=#FontColorSeconds#,#TextAlpha#
FontEffectColor=#FontEffectColorSeconds#,#TextAlpha#
FontFace=#FontFaceClock#
FontSize=#FontSizeMd#
InlineSetting=CharacterSpacing | 1 | 1
StringAlign=LEFTTOP
StringCase=NONE
StringEffect=BORDER
StringStyle=BOLD
AntiAlias=1
ClipString=1

[stringstyleDate] ;Date
FontColor=#FontColorDate#,#TextAlpha#
FontEffectColor=#FontEffectColorDate#,#DateGlowAlpha#
FontFace=#FontFaceDate#
FontSize=(11 * #Scale#)
StringAlign=CENTERBOTTOM
StringCase=NONE
StringEffect=BORDER
StringStyle=BOLD
AntiAlias=1
ClipString=1

[stringstyle3] ;conditions
StringAlign=LEFTCENTER
StringCase=PROPER
StringStyle=BOLD
StringEffect=BORDER
FontEffectColor=0,0,0,150
FontColor=0,245,212,200
FontFace=Segoe UI
FontSize=(11 * #scale#)
AntiAlias=1
NumOfDecimals=0
DynamicVariables=1

[stringstyle4] ;temp
StringAlign=LEFTCENTER
StringCase=NONE
StringStyle=BOLD
StringEffect=BORDER
FontEffectColor=0,0,0,150
FontColor=0,245,212,200
FontFace=Segoe UI
FontSize=(12 * #scale#)
AntiAlias=1
NumOfDecimals=0
DynamicVariables=1

[stringstyle5] ;PP
StringAlign=LEFTTOP
StringCase=PROPER
InlineSetting=CharacterSpacing | 0 | 1
StringEffect=BORDER
FontEffectColor=0,0,0,150
FontColor=150,170,255,200
FontFace=Arial
FontSize=(11 * #scale#)
AntiAlias=1
ClipString=1
NumOfDecimals=0
DynamicVariables=1

[stringstyle6] ;TempHi
StringAlign=RIGHTTOP
StringCase=PROPER
InlineSetting=CharacterSpacing | 1 | 0
StringEffect=BORDER
FontEffectColor=0,0,0,150
FontColor=255,144,0,200
FontFace=Arial
FontSize=(11 * #scale#)
AntiAlias=1
ClipString=1
NumOfDecimals=0
DynamicVariables=1

[stringstyle7] ;TempLo
StringAlign=RIGHTTOP
StringCase=PROPER
InlineSetting=CharacterSpacing | 1 | 0
StringEffect=BORDER
FontEffectColor=0,0,0,150
FontColor=0,187,249,200
FontFace=Arial
FontSize=(11 * #scale#)
AntiAlias=1
ClipString=1
NumOfDecimals=0
DynamicVariables=1

;[stringstyle8] ;Date
;StringAlign=CENTER, BOTTOM 
;StringCase=NONE
;StringStyle=BOLD
;StringEffect=BORDER
;FontEffectColor=0,0,0,150
;FontColor=7,190,184,200
;FontFace=Segoe UI
;FontSize=(11 * #scale#)
;AntiAlias=1
;ClipString=1
;DynamicVariables=1

[stringstyle9] ;HideMeterGroup
StringAlign=LEFTTOP
StringCase=PROPER
StringStyle=BOLD
StringEffect=BORDER
FontEffectColor=0,0,0,150
FontColor=0,245,212,200
FontFace=Segoe UI
FontSize=(9 * #scale#)
AntiAlias=1
ClipString=1
NumOfDecimals=0
DynamicVariables=1

[stringstyle10] ;Update
StringAlign=LEFT, BOTTOM
StringCase=Proper
StringStyle=BOLD
StringEffect=BORDER
FontEffectColor=0,0,0,150
FontColor=255,255,255,200
FontFace=Segoe UI
FontSize=(7 * #scale#)
AntiAlias=1
ClipString=1
NumOfDecimals=0
DynamicVariables=1
