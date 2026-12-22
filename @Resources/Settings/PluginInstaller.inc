;Copies a plugin that comes with the suite (@Resources\Plugins\64bit\<name>.dll)
;into Rainmeter's Plugins folder, then runs the skin's PluginInstalledAction.
;It never replaces a copy that is already there. Rainmeter looks for a
;plugin's DLL each time a skin loads, so a refresh is enough afterwards.
;
;To use it, set these in the skin's [Variables], include this file, and start
;it with [!CommandMeasure PluginInstaller "Run"]:
;  InstallPlugin=AppVolume
;  PluginInstalledAction=[!Refresh]
[PluginInstaller]
Measure=RunCommand
Program=powershell.exe
Parameter=-NoProfile -NonInteractive -ExecutionPolicy Bypass -Command "$d='#SETTINGSPATH#Plugins'; New-Item -ItemType Directory -Force -Path $d | Out-Null; if (-not (Test-Path (Join-Path $d '#InstallPlugin#.dll'))) { Copy-Item -LiteralPath '#@#Plugins\64bit\#InstallPlugin#.dll' -Destination $d -ErrorAction Stop }; 'ok'"
State=Hide
OutputType=ANSI
Timeout=20000
FinishAction=#PluginInstalledAction#
