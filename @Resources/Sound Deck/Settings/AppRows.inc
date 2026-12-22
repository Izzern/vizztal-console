;App rows 1 to 8. Each row is filled by the app at that place in the AppVolume
;list, so nothing is tied to a particular program. SoundDeck.lua hides the rows
;that have no app, and the ones past MaxApps.

;================================ App 1 ================================
[App1]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=1
NumberType=Volume
StringType=FilePath
Group=App1
UpdateDivider=2

[Peak1]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=1
NumberType=Peak
AverageSize=3

[Vol1]
Measure=Calc
Formula=(App1 < 0 ? Vol1 : App1)
Group=App1
UpdateDivider=2

[Pct1]
Measure=Calc
Formula=Round(Vol1 * 100)
Group=App1
UpdateDivider=2

[Level1]
Measure=Calc
Formula=Clamp(Peak1 * #LevelGain#, 0, 1)

;The app's own icon, or a music note when its icon can't be read
[Icon1]
Meter=Image
MeterStyle=StyleIcon
ImageName=#IconApp#
Y=((#AppsY# + #RowH# * 0) + (#RowH# - #IconSz#) / 2)
Group=Row1
Hidden=1
LeftMouseUpAction=[!CommandMeasure App1 "ToggleMute"][!UpdateMeasureGroup App1][!CommandMeasure SoundDeckScript "Refresh()"]

[Slider1]
Meter=Shape
MeterStyle=StyleSlider
Y=(#AppsY# + #RowH# * 0)
Shape=Rectangle 0,0,#SliderW#,#RowH# | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,#TrackY#,#SliderW#,#TrackH#,(#TrackH# / 2) | Fill Color #TrackColor# | StrokeWidth 0
Shape3=Rectangle 0,#TrackY#,(#KnobR# + [Vol1:] * #KnobRun#),#TrackH#,(#TrackH# / 2) | Fill Color #Fill1# | StrokeWidth 0
Shape4=Rectangle 0,#LevelY#,(Max([Level1:] * #SliderW#, #LevelH#)),#LevelH#,(#LevelH# / 2) | Fill Color #LevelColor# | StrokeWidth 0
Shape5=Ellipse (#KnobR# + [Vol1:] * #KnobRun#),(#RowH# / 2),#KnobR# | Fill Color #Knob1# | StrokeWidth (1 * #Scale#) | Stroke Color 0,0,0,120
Group=Row1
Hidden=1
LeftMouseDownAction=[!CommandMeasure SoundDeckScript "StartDrag(1, $MouseX$)"]
MouseScrollUpAction=[!CommandMeasure App1 "SetVolume +#ScrollStep#"][!UpdateMeasureGroup App1]
MouseScrollDownAction=[!CommandMeasure App1 "SetVolume -#ScrollStep#"][!UpdateMeasureGroup App1]

[Value1]
Meter=String
MeterStyle=StyleValue
MeasureName=Pct1
Y=((#AppsY# + #RowH# * 0) + #RowH# / 2)
Text=%1
Group=Row1
Hidden=1

;================================ App 2 ================================
[App2]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=2
NumberType=Volume
StringType=FilePath
Group=App2
UpdateDivider=2

[Peak2]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=2
NumberType=Peak
AverageSize=3

[Vol2]
Measure=Calc
Formula=(App2 < 0 ? Vol2 : App2)
Group=App2
UpdateDivider=2

[Pct2]
Measure=Calc
Formula=Round(Vol2 * 100)
Group=App2
UpdateDivider=2

[Level2]
Measure=Calc
Formula=Clamp(Peak2 * #LevelGain#, 0, 1)

;The app's own icon, or a music note when its icon can't be read
[Icon2]
Meter=Image
MeterStyle=StyleIcon
ImageName=#IconApp#
Y=((#AppsY# + #RowH# * 1) + (#RowH# - #IconSz#) / 2)
Group=Row2
Hidden=1
LeftMouseUpAction=[!CommandMeasure App2 "ToggleMute"][!UpdateMeasureGroup App2][!CommandMeasure SoundDeckScript "Refresh()"]

[Slider2]
Meter=Shape
MeterStyle=StyleSlider
Y=(#AppsY# + #RowH# * 1)
Shape=Rectangle 0,0,#SliderW#,#RowH# | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,#TrackY#,#SliderW#,#TrackH#,(#TrackH# / 2) | Fill Color #TrackColor# | StrokeWidth 0
Shape3=Rectangle 0,#TrackY#,(#KnobR# + [Vol2:] * #KnobRun#),#TrackH#,(#TrackH# / 2) | Fill Color #Fill2# | StrokeWidth 0
Shape4=Rectangle 0,#LevelY#,(Max([Level2:] * #SliderW#, #LevelH#)),#LevelH#,(#LevelH# / 2) | Fill Color #LevelColor# | StrokeWidth 0
Shape5=Ellipse (#KnobR# + [Vol2:] * #KnobRun#),(#RowH# / 2),#KnobR# | Fill Color #Knob2# | StrokeWidth (1 * #Scale#) | Stroke Color 0,0,0,120
Group=Row2
Hidden=1
LeftMouseDownAction=[!CommandMeasure SoundDeckScript "StartDrag(2, $MouseX$)"]
MouseScrollUpAction=[!CommandMeasure App2 "SetVolume +#ScrollStep#"][!UpdateMeasureGroup App2]
MouseScrollDownAction=[!CommandMeasure App2 "SetVolume -#ScrollStep#"][!UpdateMeasureGroup App2]

[Value2]
Meter=String
MeterStyle=StyleValue
MeasureName=Pct2
Y=((#AppsY# + #RowH# * 1) + #RowH# / 2)
Text=%1
Group=Row2
Hidden=1

;================================ App 3 ================================
[App3]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=3
NumberType=Volume
StringType=FilePath
Group=App3
UpdateDivider=2

[Peak3]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=3
NumberType=Peak
AverageSize=3

[Vol3]
Measure=Calc
Formula=(App3 < 0 ? Vol3 : App3)
Group=App3
UpdateDivider=2

[Pct3]
Measure=Calc
Formula=Round(Vol3 * 100)
Group=App3
UpdateDivider=2

[Level3]
Measure=Calc
Formula=Clamp(Peak3 * #LevelGain#, 0, 1)

;The app's own icon, or a music note when its icon can't be read
[Icon3]
Meter=Image
MeterStyle=StyleIcon
ImageName=#IconApp#
Y=((#AppsY# + #RowH# * 2) + (#RowH# - #IconSz#) / 2)
Group=Row3
Hidden=1
LeftMouseUpAction=[!CommandMeasure App3 "ToggleMute"][!UpdateMeasureGroup App3][!CommandMeasure SoundDeckScript "Refresh()"]

[Slider3]
Meter=Shape
MeterStyle=StyleSlider
Y=(#AppsY# + #RowH# * 2)
Shape=Rectangle 0,0,#SliderW#,#RowH# | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,#TrackY#,#SliderW#,#TrackH#,(#TrackH# / 2) | Fill Color #TrackColor# | StrokeWidth 0
Shape3=Rectangle 0,#TrackY#,(#KnobR# + [Vol3:] * #KnobRun#),#TrackH#,(#TrackH# / 2) | Fill Color #Fill3# | StrokeWidth 0
Shape4=Rectangle 0,#LevelY#,(Max([Level3:] * #SliderW#, #LevelH#)),#LevelH#,(#LevelH# / 2) | Fill Color #LevelColor# | StrokeWidth 0
Shape5=Ellipse (#KnobR# + [Vol3:] * #KnobRun#),(#RowH# / 2),#KnobR# | Fill Color #Knob3# | StrokeWidth (1 * #Scale#) | Stroke Color 0,0,0,120
Group=Row3
Hidden=1
LeftMouseDownAction=[!CommandMeasure SoundDeckScript "StartDrag(3, $MouseX$)"]
MouseScrollUpAction=[!CommandMeasure App3 "SetVolume +#ScrollStep#"][!UpdateMeasureGroup App3]
MouseScrollDownAction=[!CommandMeasure App3 "SetVolume -#ScrollStep#"][!UpdateMeasureGroup App3]

[Value3]
Meter=String
MeterStyle=StyleValue
MeasureName=Pct3
Y=((#AppsY# + #RowH# * 2) + #RowH# / 2)
Text=%1
Group=Row3
Hidden=1

;================================ App 4 ================================
[App4]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=4
NumberType=Volume
StringType=FilePath
Group=App4
UpdateDivider=2

[Peak4]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=4
NumberType=Peak
AverageSize=3

[Vol4]
Measure=Calc
Formula=(App4 < 0 ? Vol4 : App4)
Group=App4
UpdateDivider=2

[Pct4]
Measure=Calc
Formula=Round(Vol4 * 100)
Group=App4
UpdateDivider=2

[Level4]
Measure=Calc
Formula=Clamp(Peak4 * #LevelGain#, 0, 1)

;The app's own icon, or a music note when its icon can't be read
[Icon4]
Meter=Image
MeterStyle=StyleIcon
ImageName=#IconApp#
Y=((#AppsY# + #RowH# * 3) + (#RowH# - #IconSz#) / 2)
Group=Row4
Hidden=1
LeftMouseUpAction=[!CommandMeasure App4 "ToggleMute"][!UpdateMeasureGroup App4][!CommandMeasure SoundDeckScript "Refresh()"]

[Slider4]
Meter=Shape
MeterStyle=StyleSlider
Y=(#AppsY# + #RowH# * 3)
Shape=Rectangle 0,0,#SliderW#,#RowH# | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,#TrackY#,#SliderW#,#TrackH#,(#TrackH# / 2) | Fill Color #TrackColor# | StrokeWidth 0
Shape3=Rectangle 0,#TrackY#,(#KnobR# + [Vol4:] * #KnobRun#),#TrackH#,(#TrackH# / 2) | Fill Color #Fill4# | StrokeWidth 0
Shape4=Rectangle 0,#LevelY#,(Max([Level4:] * #SliderW#, #LevelH#)),#LevelH#,(#LevelH# / 2) | Fill Color #LevelColor# | StrokeWidth 0
Shape5=Ellipse (#KnobR# + [Vol4:] * #KnobRun#),(#RowH# / 2),#KnobR# | Fill Color #Knob4# | StrokeWidth (1 * #Scale#) | Stroke Color 0,0,0,120
Group=Row4
Hidden=1
LeftMouseDownAction=[!CommandMeasure SoundDeckScript "StartDrag(4, $MouseX$)"]
MouseScrollUpAction=[!CommandMeasure App4 "SetVolume +#ScrollStep#"][!UpdateMeasureGroup App4]
MouseScrollDownAction=[!CommandMeasure App4 "SetVolume -#ScrollStep#"][!UpdateMeasureGroup App4]

[Value4]
Meter=String
MeterStyle=StyleValue
MeasureName=Pct4
Y=((#AppsY# + #RowH# * 3) + #RowH# / 2)
Text=%1
Group=Row4
Hidden=1

;================================ App 5 ================================
[App5]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=5
NumberType=Volume
StringType=FilePath
Group=App5
UpdateDivider=2

[Peak5]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=5
NumberType=Peak
AverageSize=3

[Vol5]
Measure=Calc
Formula=(App5 < 0 ? Vol5 : App5)
Group=App5
UpdateDivider=2

[Pct5]
Measure=Calc
Formula=Round(Vol5 * 100)
Group=App5
UpdateDivider=2

[Level5]
Measure=Calc
Formula=Clamp(Peak5 * #LevelGain#, 0, 1)

;The app's own icon, or a music note when its icon can't be read
[Icon5]
Meter=Image
MeterStyle=StyleIcon
ImageName=#IconApp#
Y=((#AppsY# + #RowH# * 4) + (#RowH# - #IconSz#) / 2)
Group=Row5
Hidden=1
LeftMouseUpAction=[!CommandMeasure App5 "ToggleMute"][!UpdateMeasureGroup App5][!CommandMeasure SoundDeckScript "Refresh()"]

[Slider5]
Meter=Shape
MeterStyle=StyleSlider
Y=(#AppsY# + #RowH# * 4)
Shape=Rectangle 0,0,#SliderW#,#RowH# | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,#TrackY#,#SliderW#,#TrackH#,(#TrackH# / 2) | Fill Color #TrackColor# | StrokeWidth 0
Shape3=Rectangle 0,#TrackY#,(#KnobR# + [Vol5:] * #KnobRun#),#TrackH#,(#TrackH# / 2) | Fill Color #Fill5# | StrokeWidth 0
Shape4=Rectangle 0,#LevelY#,(Max([Level5:] * #SliderW#, #LevelH#)),#LevelH#,(#LevelH# / 2) | Fill Color #LevelColor# | StrokeWidth 0
Shape5=Ellipse (#KnobR# + [Vol5:] * #KnobRun#),(#RowH# / 2),#KnobR# | Fill Color #Knob5# | StrokeWidth (1 * #Scale#) | Stroke Color 0,0,0,120
Group=Row5
Hidden=1
LeftMouseDownAction=[!CommandMeasure SoundDeckScript "StartDrag(5, $MouseX$)"]
MouseScrollUpAction=[!CommandMeasure App5 "SetVolume +#ScrollStep#"][!UpdateMeasureGroup App5]
MouseScrollDownAction=[!CommandMeasure App5 "SetVolume -#ScrollStep#"][!UpdateMeasureGroup App5]

[Value5]
Meter=String
MeterStyle=StyleValue
MeasureName=Pct5
Y=((#AppsY# + #RowH# * 4) + #RowH# / 2)
Text=%1
Group=Row5
Hidden=1

;================================ App 6 ================================
[App6]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=6
NumberType=Volume
StringType=FilePath
Group=App6
UpdateDivider=2

[Peak6]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=6
NumberType=Peak
AverageSize=3

[Vol6]
Measure=Calc
Formula=(App6 < 0 ? Vol6 : App6)
Group=App6
UpdateDivider=2

[Pct6]
Measure=Calc
Formula=Round(Vol6 * 100)
Group=App6
UpdateDivider=2

[Level6]
Measure=Calc
Formula=Clamp(Peak6 * #LevelGain#, 0, 1)

;The app's own icon, or a music note when its icon can't be read
[Icon6]
Meter=Image
MeterStyle=StyleIcon
ImageName=#IconApp#
Y=((#AppsY# + #RowH# * 5) + (#RowH# - #IconSz#) / 2)
Group=Row6
Hidden=1
LeftMouseUpAction=[!CommandMeasure App6 "ToggleMute"][!UpdateMeasureGroup App6][!CommandMeasure SoundDeckScript "Refresh()"]

[Slider6]
Meter=Shape
MeterStyle=StyleSlider
Y=(#AppsY# + #RowH# * 5)
Shape=Rectangle 0,0,#SliderW#,#RowH# | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,#TrackY#,#SliderW#,#TrackH#,(#TrackH# / 2) | Fill Color #TrackColor# | StrokeWidth 0
Shape3=Rectangle 0,#TrackY#,(#KnobR# + [Vol6:] * #KnobRun#),#TrackH#,(#TrackH# / 2) | Fill Color #Fill6# | StrokeWidth 0
Shape4=Rectangle 0,#LevelY#,(Max([Level6:] * #SliderW#, #LevelH#)),#LevelH#,(#LevelH# / 2) | Fill Color #LevelColor# | StrokeWidth 0
Shape5=Ellipse (#KnobR# + [Vol6:] * #KnobRun#),(#RowH# / 2),#KnobR# | Fill Color #Knob6# | StrokeWidth (1 * #Scale#) | Stroke Color 0,0,0,120
Group=Row6
Hidden=1
LeftMouseDownAction=[!CommandMeasure SoundDeckScript "StartDrag(6, $MouseX$)"]
MouseScrollUpAction=[!CommandMeasure App6 "SetVolume +#ScrollStep#"][!UpdateMeasureGroup App6]
MouseScrollDownAction=[!CommandMeasure App6 "SetVolume -#ScrollStep#"][!UpdateMeasureGroup App6]

[Value6]
Meter=String
MeterStyle=StyleValue
MeasureName=Pct6
Y=((#AppsY# + #RowH# * 5) + #RowH# / 2)
Text=%1
Group=Row6
Hidden=1

;================================ App 7 ================================
[App7]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=7
NumberType=Volume
StringType=FilePath
Group=App7
UpdateDivider=2

[Peak7]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=7
NumberType=Peak
AverageSize=3

[Vol7]
Measure=Calc
Formula=(App7 < 0 ? Vol7 : App7)
Group=App7
UpdateDivider=2

[Pct7]
Measure=Calc
Formula=Round(Vol7 * 100)
Group=App7
UpdateDivider=2

[Level7]
Measure=Calc
Formula=Clamp(Peak7 * #LevelGain#, 0, 1)

;The app's own icon, or a music note when its icon can't be read
[Icon7]
Meter=Image
MeterStyle=StyleIcon
ImageName=#IconApp#
Y=((#AppsY# + #RowH# * 6) + (#RowH# - #IconSz#) / 2)
Group=Row7
Hidden=1
LeftMouseUpAction=[!CommandMeasure App7 "ToggleMute"][!UpdateMeasureGroup App7][!CommandMeasure SoundDeckScript "Refresh()"]

[Slider7]
Meter=Shape
MeterStyle=StyleSlider
Y=(#AppsY# + #RowH# * 6)
Shape=Rectangle 0,0,#SliderW#,#RowH# | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,#TrackY#,#SliderW#,#TrackH#,(#TrackH# / 2) | Fill Color #TrackColor# | StrokeWidth 0
Shape3=Rectangle 0,#TrackY#,(#KnobR# + [Vol7:] * #KnobRun#),#TrackH#,(#TrackH# / 2) | Fill Color #Fill7# | StrokeWidth 0
Shape4=Rectangle 0,#LevelY#,(Max([Level7:] * #SliderW#, #LevelH#)),#LevelH#,(#LevelH# / 2) | Fill Color #LevelColor# | StrokeWidth 0
Shape5=Ellipse (#KnobR# + [Vol7:] * #KnobRun#),(#RowH# / 2),#KnobR# | Fill Color #Knob7# | StrokeWidth (1 * #Scale#) | Stroke Color 0,0,0,120
Group=Row7
Hidden=1
LeftMouseDownAction=[!CommandMeasure SoundDeckScript "StartDrag(7, $MouseX$)"]
MouseScrollUpAction=[!CommandMeasure App7 "SetVolume +#ScrollStep#"][!UpdateMeasureGroup App7]
MouseScrollDownAction=[!CommandMeasure App7 "SetVolume -#ScrollStep#"][!UpdateMeasureGroup App7]

[Value7]
Meter=String
MeterStyle=StyleValue
MeasureName=Pct7
Y=((#AppsY# + #RowH# * 6) + #RowH# / 2)
Text=%1
Group=Row7
Hidden=1

;================================ App 8 ================================
[App8]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=8
NumberType=Volume
StringType=FilePath
Group=App8
UpdateDivider=2

[Peak8]
Measure=Plugin
Plugin=AppVolume
Parent=AppVolumeParent
Index=8
NumberType=Peak
AverageSize=3

[Vol8]
Measure=Calc
Formula=(App8 < 0 ? Vol8 : App8)
Group=App8
UpdateDivider=2

[Pct8]
Measure=Calc
Formula=Round(Vol8 * 100)
Group=App8
UpdateDivider=2

[Level8]
Measure=Calc
Formula=Clamp(Peak8 * #LevelGain#, 0, 1)

;The app's own icon, or a music note when its icon can't be read
[Icon8]
Meter=Image
MeterStyle=StyleIcon
ImageName=#IconApp#
Y=((#AppsY# + #RowH# * 7) + (#RowH# - #IconSz#) / 2)
Group=Row8
Hidden=1
LeftMouseUpAction=[!CommandMeasure App8 "ToggleMute"][!UpdateMeasureGroup App8][!CommandMeasure SoundDeckScript "Refresh()"]

[Slider8]
Meter=Shape
MeterStyle=StyleSlider
Y=(#AppsY# + #RowH# * 7)
Shape=Rectangle 0,0,#SliderW#,#RowH# | Fill Color 0,0,0,1 | StrokeWidth 0
Shape2=Rectangle 0,#TrackY#,#SliderW#,#TrackH#,(#TrackH# / 2) | Fill Color #TrackColor# | StrokeWidth 0
Shape3=Rectangle 0,#TrackY#,(#KnobR# + [Vol8:] * #KnobRun#),#TrackH#,(#TrackH# / 2) | Fill Color #Fill8# | StrokeWidth 0
Shape4=Rectangle 0,#LevelY#,(Max([Level8:] * #SliderW#, #LevelH#)),#LevelH#,(#LevelH# / 2) | Fill Color #LevelColor# | StrokeWidth 0
Shape5=Ellipse (#KnobR# + [Vol8:] * #KnobRun#),(#RowH# / 2),#KnobR# | Fill Color #Knob8# | StrokeWidth (1 * #Scale#) | Stroke Color 0,0,0,120
Group=Row8
Hidden=1
LeftMouseDownAction=[!CommandMeasure SoundDeckScript "StartDrag(8, $MouseX$)"]
MouseScrollUpAction=[!CommandMeasure App8 "SetVolume +#ScrollStep#"][!UpdateMeasureGroup App8]
MouseScrollDownAction=[!CommandMeasure App8 "SetVolume -#ScrollStep#"][!UpdateMeasureGroup App8]

[Value8]
Meter=String
MeterStyle=StyleValue
MeasureName=Pct8
Y=((#AppsY# + #RowH# * 7) + #RowH# / 2)
Text=%1
Group=Row8
Hidden=1
