;A clickable line that installs a plugin that comes with the suite, shown
;only when Rainmeter can't find it. For skins with no place of their own
;for this line (the Sound Deck has its own).
;
;Set these in the skin's [Variables], then at the end of the skin include
;Settings\PluginInstaller.inc and this file straight from the skin's own .ini
;(Rainmeter skips an @Include written above the first section of an
;included file):
;  InstallPlugin=AudioAnalyzer
;  PluginHintText=The Visualizer needs the AudioAnalyzer plugin. Click here to install it.
;  PluginInstalledAction=[!CommandMeasure PluginHintCheck "Finished()"]

[PluginHintCheck]
Measure=Script
ScriptFile=#@#Scripts\PluginHint.lua
Plugin=#InstallPlugin#
; About once a second, to notice an install that never finishes.
UpdateDivider=30

[PluginHint]
Meter=String
X=0
Y=0
W=320
Padding=10,8,10,8
SolidColor=20,20,20,200
FontFace=Segoe UI
FontSize=10
FontColor=255,255,255,220
ClipString=2
Text=#PluginHintText#
AntiAlias=1
Hidden=1
MouseOverAction=[!SetOption PluginHint FontColor "255,255,255,255"][!UpdateMeter PluginHint][!Redraw]
MouseLeaveAction=[!SetOption PluginHint FontColor "255,255,255,220"][!UpdateMeter PluginHint][!Redraw]
LeftMouseUpAction=[!CommandMeasure PluginHintCheck "Install()"]
