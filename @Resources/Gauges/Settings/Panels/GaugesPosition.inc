; The Position settings now sit at the bottom of the Style page.
; This file stays only so a Settings window last left on the old Position
; tab opens on Style instead of a blank page.
[MeasurePositionMoved]
Measure=Calc
Formula=0
UpdateDivider=-1
OnUpdateAction=[!WriteKeyValue Variables Selection "Gauges\Settings\Panels\GaugesStyle" "#@#Settings\Selection.user.inc"][!Refresh]
