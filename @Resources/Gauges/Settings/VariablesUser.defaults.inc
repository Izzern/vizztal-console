;=================================================================
;--------------- Gauges User Variables Config File ---------------
;=================================================================
;To customize or restore defaults click on any of the Izzern Gauge Icons (CPU, GPU, RAM, etc.).

[Variables]
;======================================
;---------- User Selections -----------
;======================================
NetAdapterNameSelection=#Net1Name#
NetAdapterIPSelection=#Net1IP#
NetAdapterConnSelection=#Net1Conn#
NetAdapterDNSSelection=#Net1DNS#
MaxAdapterSpeed=300

NetState=1
NetInterface=#Net1Index#

GPUSelection=#GPU1Name#
VRAMSelection=#VRAM1#

GPUState=1

;Drives the Disk gauge steps through when clicked (letters only, e.g. CDE)
DiskDrives=C
;The one it shows now
DiskDrive=C

;Hardware data source: BuiltIn, Afterburner or HWiNFO
DataSource=BuiltIn

StyleSelection=#@#Gauges\Styles\DefaultStyle.inc
;Add settings entry for switching
ActiveStyle=Gauge

;======================================
;--------------- Gauges ---------------
;======================================
;---------- Position & Scale ----------
ScaleGauge=1

TextGaugeX=30
TextGaugeY=24

;--------------- Fonts ----------------
FontFacePerct=Segoe UI
FontFaceTemp=Segoe UI

;--------------- Colors ---------------
FontColorPerct=[MeasureColor]

PercentLevel1=0,245,212
PercentLevel2=0,187,249
PercentLevel3=155,93,229
PercentLevel4=241,91,181

FontEffectPerct=0,0,0

FontColorTemp=[MeasureColor]

TempLevel1=7,190,184
TempLevel2=252,186,4
TempLevel3=255,144,0
TempLevel4=148,43,59

FontEffectTemp=0,0,0

FontColorDn=50,200,0
FontColorUp=155,93,229
FontColorPing=[MeasureColor]

FontEffectColor=0,0,0
FontEffectColor1=0,0,0

BGColor=255,255,255

CPUIconTint=237,28,36

GPUIconTint=118,185,0

RAMIconTint=236,232,26

NetIconTint=50,255,10

DiskIconTint=30,144,255

BatteryIconTint=255,170,0


;======================================
;---------------- FPS -----------------
;======================================
;---------- Position & Scale ----------
ScaleFPS=1

TextFPSX=30
TextFPSY=22
OverlayW=80
OverlayH=25

;--------------- Fonts ----------------
FontFaceFPS=Segoe UI

;--------------- Colors ---------------
PercentLevel1FPS=241,91,181
PercentLevel2FPS=155,93,229
PercentLevel3FPS=0,187,249
PercentLevel4FPS=0,245,212

BGColorFPS=255,255,255
GearTintFPS=155,155,155
FPSIconTint=255,0,0
BorderColorFPS=0,0,0

;======================================
;---------------- Clock ---------------
;======================================
ClockLayout=CompactForecast
GPUIndex=0
