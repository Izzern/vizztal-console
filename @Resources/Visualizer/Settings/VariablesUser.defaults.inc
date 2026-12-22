[Variables]
;=================================================================
;---------------------------- System -----------------------------
;=================================================================
Scale=1
ScaleVis=1
Bands=26
FreqMin=300
FreqMax=13000
GainUser=5
Selection=Spectrum
FillType=Picture
BGType=None
BGImage=#@#Visualizer\Backgrounds\record-player.png
FillImage=#@#Visualizer\Backgrounds\radio-volume-gradient.png

;=================================================================
;---------------------------- Styles -----------------------------
;=================================================================
AlphaUser=50

;Colors are R,G,B (0-255). Settings > Visualizer > Style has pickers for
;them, which save to VariablesUser.user.inc next to this file.
;FillType: how the visualizer is colored. Solid, Gradient, Picture or Classic.
;BGType: what sits behind it. None, Color or Image.
;BGImage: the background picture. Put your own in Visualizer\Backgrounds.
;FillImage: the picture the bars show with the Picture fill (Spectrum and Peaks).
;#BGImage# here uses the background picture.
;BarColor: the Main Color. Bars and the Peaks area (Solid fill) and the Wave.
;StrokeColor: the Peak Line, the line on top of the Peaks area, and the settings gear.
;BGColorRGB: the background color, when BGType is Color.
;BGOpacity: how solid the background color or picture is, 0 (clear) to 100.
;ReflectionColor: the reflection. #BarColor# keeps it the same as the bars.
;GradientBottom/Middle/Top: the Gradient fill, from bottom to top.
BarColor=255,0,0
StrokeColor=255,255,255
ReflectionColor=#BarColor#
GradientBottom=0,255,0
GradientMiddle=255,255,0
GradientTop=255,0,0
BarWidth=12
BarHeight=120
BarSpacingX=2

BGColorRGB=50,50,50
BGOpacity=50

SpectrogramW=300

;-------------------------- Reflection ---------------------------
;Reflection: 1 shows the mirror image under Spectrum and Peaks, 0 hides it.
Reflection=1
PercentBottom=80
