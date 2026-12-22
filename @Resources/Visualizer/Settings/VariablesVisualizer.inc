[Variables]

;=================================================================
;---------------------------- System -----------------------------
;=================================================================
Alpha=((#AlphaUser# / 100) * 255)

;AnalyzerPort=DefaultOutput
Attack=10
;AudioDevice=#AudioDevice#

;BarsGab=0.2
BarSpacingY=5
BarWidth=12
BinWidth=15
BlurRadius=2

CascadesCount=1
Channel=Auto

Decay=150

Gain=((40 * #GainUser#) * #ScaleVis#)

Jump=((#BarSpacingY# * 2))

MaxHeight=100
MinHeight=10

OverlapBoost=6

MaxSensitivity=60
MinSensitivity=1

Threshold=0.01

WindowFunction=Hann

;----------------------------- Calc ------------------------------
UnitWidth=(#BarWidth# * #ScaleVis#)
UnitHeight=((#BarHeight# + #BarSpacingY#) * #ScaleVis#)
UnitRounding=((#BarWidth# / 2) * #ScaleVis#)
UnitStartX=((#BarWidth# + #BarSpacingX#) * #ScaleVis#)
UnitStartY=((#BarHeight# + #BarSpacingY# + #Jump#) * #ScaleVis#)

Visibility=((#BarWidth# + 1) * #ScaleVis#)

SpectrumW=(((#BarWidth# + #BarSpacingX#) * #Bands#) * #ScaleVis#)
SpectrumH=(((#BarHeight# * 2) + #BarSpacingY#) * #ScaleVis#)

;=================================================================
;---------------------------- Styles -----------------------------
;=================================================================
;BarColor, StrokeColor and BGColorRGB live in VariablesUser.defaults.inc,
;so VariablesUser.user.inc can change them.
BGColor=#BGColorRGB#,((#BGOpacity# / 100) * 255)
BGImageAlpha=((#BGOpacity# / 100) * 255)
StrokeWidth=0

;Spectrum Fade
PercentTop=100
SpectrumStart=(0.45 * (#PercentTop# / 100))
SpectrumMid=(0.85 * (#PercentTop# / 100))
SpectrumEnd=(#PercentTop# / 100)

;--------------------------- Background --------------------------
;BGType is what sits behind the visualizer, in every style:
;None, Color (BGColor, shown as Solid Color) or Image (BGImage, shown as
;Picture). Both use BGOpacity. The styles look these up as
;[#BackHidden[#BGType]] and BackFill#BGType#.
BackHiddenNone=1
BackHiddenColor=1
BackHiddenImage=0

;------------------------------ Fill -----------------------------
;FillType is how the bars, the Peaks area and the Spectrogram are colored:
;Solid (BarColor, the Main Color), Gradient (GradientBottom, Middle, Top),
;Picture (FillImage shows through the bars) or Classic (a rainbow).
;The Wave always uses the Main Color. Looked up as [#FillHidden[#FillType]]
;and so on by the generated Spectrum and Peaks files.
FillContainerSolid=
FillContainerGradient=
FillContainerPicture=Spectrum
FillContainerClassic=
FillReflectionContainerSolid=
FillReflectionContainerGradient=
FillReflectionContainerPicture=Reflection
FillReflectionContainerClassic=
FillHiddenSolid=1
FillHiddenGradient=1
FillHiddenPicture=0
FillHiddenClassic=1
;Peaks: in Picture mode the picture fills the area under the line.
PeaksFillContainerSolid=
PeaksFillContainerGradient=
PeaksFillContainerPicture=PeaksFill
PeaksFillContainerClassic=
PeaksFillReflectionContainerSolid=
PeaksFillReflectionContainerGradient=
PeaksFillReflectionContainerPicture=PeaksReflectionFill
PeaksFillReflectionContainerClassic=
;The Classic rainbow for the Spectrum bars and the Peaks area, low to high.
ClassicGradient=90 | 0,90,255,255 ; 0.0 | 0,220,220,255 ; 0.25 | 40,230,60,255 ; 0.45 | 255,230,0,255 ; 0.65 | 255,90,0,255 ; 0.82 | 255,0,60,255 ; 1.0
;Spectrogram colors by loudness, low to high, by FillType. Picture has no
;meaning for the Spectrogram, so it uses Classic.
SpectrogramColorsClassic=0.0: @srgb255 0,0,0,0; 0.15: @srgb255 20,10,90,160; 0.30: @srgb255 0,90,255,255; 0.45: @srgb255 0,220,220,255; 0.60: @srgb255 40,230,60,255; 0.72: @srgb255 255,230,0,255; 0.85: @srgb255 255,90,0,255; 0.95: @srgb255 255,0,60,255; 1.0: @srgb255 255,255,255,255
SpectrogramColorsPicture=#SpectrogramColorsClassic#
SpectrogramColorsGradient=0.0: @srgb255 0,0,0,0; 0.2: @srgb255 #GradientBottom#,140; 0.5: @srgb255 #GradientMiddle#,255; 0.85: @srgb255 #GradientTop#,255; 1.0: @srgb255 #GradientTop#,255
SpectrogramColorsSolid=0.0: @srgb255 0,0,0,0; 0.25: @srgb255 #BarColor#,90; 0.6: @srgb255 #BarColor#,200; 1.0: @srgb255 #BarColor#,255

;Reflection Fade
ReflectionStart=(0.4 * (#PercentBottom# / 100))
ReflectionMid=(0.8 * (#PercentBottom# / 100))
ReflectionEnd=(#PercentBottom# / 100)