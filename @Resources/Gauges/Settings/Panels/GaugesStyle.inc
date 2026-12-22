[Variables]
; Shared preset color pop-up (Settings\ColorPopup.inc): which setting it
; writes (set by the color chips), where it saves and what it refreshes.
PickVar=FontColorPerct
PickFile=#@#Gauges\Settings\VariablesUser.user.inc
PickRefresh=[!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"]
@includeGaugeVars=#@#Gauges\Settings\VariablesGauges.inc
@includeHardware=#@#Gauges\Settings\VariablesHardware.inc
@includeUserVars=#@#Gauges\Settings\VariablesUser.inc
@includeMeasures=#@#Gauges\Settings\Measures.inc
@includeSettingsStyle=#@#Gauges\Styles\DefaultStyle.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc

[SelectionFrame]
Meter=Image
ImageName=#@#\Gauges\Settings\Panels\Index_1-3.png
GrayScale=1
ImageTint=#ColorTint#,#FrameAlpha#
Y=#SelectionFrameY#
H=#SelectionFrameH#
W=#SelectionFrameW#

[TabSystem] 
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=#SideTabX#
Y=#SideTabY#
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Gauges\Settings\Panels\GaugesSystem" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r
;LeftMouseUpAction=[!WriteKeyValue Variables Selection "Gauges\Settings\Panels\GaugesStyle" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[];===============================================================
;----------------------------- Fonts -----------------------------
;=================================================================
[FontContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle #Spacing1#,0,#ContainerSelectionW#,(80 * #SettingsScale#) | Fill Color 180,180,50,255 | Stroke Color 0,0,0,0 | Extend Odd

Odd=#Odd#

[FontText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=#TitleY#r
Text="Fonts:"
AntiAlias=1

[InstructionFonts] ;Instruction Text
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=#Spacing3#r
Text="Pick a font from the list."
AntiAlias=1

;------------------------ Font Face Perct ------------------------
[FontFacePerctText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#Column1X#
Y=(37 * #SettingsScale#)r
Text="Percent Font"
AntiAlias=1

[MeterFontFacePerct]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontPerctDrop"][!UpdateMeter *][!Redraw]

[MeterFontFacePerctCarrot]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
X=(105 * #SettingsScale#)r
Y=(15 * #SettingsScale#)r
AntiAlias=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontPerctDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Pick the font. These fonts have numbers about the same size, so the text stays in place."

[MeterFontFacePerctValue]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=LEFT
X=(-93 * #SettingsScale#)r
Y=(-10 * #SettingsScale#)r
W=(85 * #SettingsScale#)
ClipString=1
Text="#FontFacePerct#"
AntiAlias=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontPerctDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Pick the font. These fonts have numbers about the same size, so the text stays in place."

;----------------------- Font Face Temp --------------------------
[FontFaceTempText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#Column2X# 
Y=0r
Text="Temp Font"
AntiAlias=1

[MeterFontFaceTemp]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontTempDrop"][!UpdateMeter *][!Redraw]

[MeterFontFaceTempCarrot]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
X=(105 * #SettingsScale#)r
Y=(15 * #SettingsScale#)r
AntiAlias=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontTempDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Pick the font. These fonts have numbers about the same size, so the text stays in place."

[MeterFontFaceTempValue]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=LEFT
X=(-93 * #SettingsScale#)r
Y=(-10 * #SettingsScale#)r
W=(85 * #SettingsScale#)
ClipString=1
Text="#FontFaceTemp#"
AntiAlias=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontTempDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Pick the font. These fonts have numbers about the same size, so the text stays in place."

[];===============================================================
;---------------------------- Colors -----------------------------
;=================================================================
[ColorContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle #Spacing1#,0,#ContainerSelectionW#,(480 * #SettingsScale#) | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Even
Y=(80 * #SettingsScale#)

Even=#Even#

[ColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=#TitleY#r
Text="Colors:"
AntiAlias=1

[InstructionsColor]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=#Spacing3#r
Text="Type R,G,B (each 0-255) and press Enter, or click the chip for presets."
AntiAlias=1

;========================== Column 1 =============================
;---------------------- Font Color Perct -------------------------
[FontColorPerctText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#FontColorPerct#
X=#Column1X#
Y=#ColumnY#
Text="Percent Font"
AntiAlias=1

[MeterFontColorPerct]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!HideMeter AutoLabelFontColorPerct][!ShowMeter MeterFontColorPerctValue][!TextEdit:Focus MeterFontColorPerctValue]

[MeterFontColorPerctValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#FontColorPerct#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontColorPerct "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
OnDismissAction=[!TextEdit:Reset MeterFontColorPerctValue][!CommandMeasure AutoColors "Check()"]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipFontColorPerct] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontColorPerct# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorPerct"][!SetOption ColorPopBG X "([ChipFontColorPerct:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFontColorPerct:Y] > (560 * #SettingsScale#) ? ([ChipFontColorPerct:Y] - (88 * #SettingsScale#)) : ([ChipFontColorPerct:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(82 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!SetOption ColorPopAutoIcon Shape "Rectangle 0,0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #PercentLevel1# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape2 "Rectangle (7 * #SettingsScale#),0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #PercentLevel2# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape3 "Rectangle 0,(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #PercentLevel3# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape4 "Rectangle (7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #PercentLevel4# | StrokeWidth 0"]#HideTips#[!ShowMeterGroup ColorPop][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[ChipAutoFontColorPerct] ;Shown instead of the chip when the color is Auto ([MeasureColor])
Meter=Shape
Group=Tips
Container=ContainerSelection
X=0r
Y=0r
Shape=Rectangle 0,0,(10 * #SettingsScale#),(10 * #SettingsScale#) | Fill Color #PercentLevel1# | StrokeWidth 0
Shape2=Rectangle (10 * #SettingsScale#),0,(10 * #SettingsScale#),(10 * #SettingsScale#) | Fill Color #PercentLevel2# | StrokeWidth 0
Shape3=Rectangle 0,(10 * #SettingsScale#),(10 * #SettingsScale#),(10 * #SettingsScale#) | Fill Color #PercentLevel3# | StrokeWidth 0
Shape4=Rectangle (10 * #SettingsScale#),(10 * #SettingsScale#),(10 * #SettingsScale#),(10 * #SettingsScale#) | Fill Color #PercentLevel4# | StrokeWidth 0
Shape5=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 0,0,0,0 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorPerct"][!SetOption ColorPopBG X "([ChipFontColorPerct:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFontColorPerct:Y] > (560 * #SettingsScale#) ? ([ChipFontColorPerct:Y] - (88 * #SettingsScale#)) : ([ChipFontColorPerct:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(82 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!SetOption ColorPopAutoIcon Shape "Rectangle 0,0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #PercentLevel1# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape2 "Rectangle (7 * #SettingsScale#),0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #PercentLevel2# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape3 "Rectangle 0,(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #PercentLevel3# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape4 "Rectangle (7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #PercentLevel4# | StrokeWidth 0"]#HideTips#[!ShowMeterGroup ColorPop][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Auto: follows the level colors. Click for preset colors."

[AutoLabelFontColorPerct] ;"Auto" in place of the typed value
Meter=String
Container=ContainerSelection
MeterStyle=DisplayStyle
X=(#Column1X# + #MeterInputLgSpacingX# + (72 * #SettingsScale#))
Y=0r
Text="Auto"
AntiAlias=1
Hidden=1
LeftMouseUpAction=#CloseDropDowns#[!HideMeter AutoLabelFontColorPerct][!ShowMeter MeterFontColorPerctValue][!TextEdit:Focus MeterFontColorPerctValue][!Redraw]

[FontEffectPerctText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#FontEffectPerct#
X=#Column1X#
Y=#RowSpacing#
Text="Percent Border"
AntiAlias=1

[MeterFontEffectPerct]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #FontEffectPerct#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontEffectPerctValue]

[MeterFontEffectPerctValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#FontEffectPerct#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontEffectPerct "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
OnDismissAction=[!TextEdit:Reset MeterFontEffectPerctValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipFontEffectPerct] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontEffectPerct# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontEffectPerct"][!SetOption ColorPopBG X "([ChipFontEffectPerct:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFontEffectPerct:Y] > (560 * #SettingsScale#) ? ([ChipFontEffectPerct:Y] - (62 * #SettingsScale#)) : ([ChipFontEffectPerct:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[Percent1Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#PercentLevel1#
X=#Column1X#
Y=#RowSpacing#
Text="Percent Level 1"
AntiAlias=1

[MeterPercent1]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterPercent1Value]

[MeterPercent1Value]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#PercentLevel1#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables PercentLevel1 "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
OnDismissAction=[!TextEdit:Reset MeterPercent1Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipPercentLevel1] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #PercentLevel1# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "PercentLevel1"][!SetOption ColorPopBG X "([ChipPercentLevel1:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipPercentLevel1:Y] > (560 * #SettingsScale#) ? ([ChipPercentLevel1:Y] - (62 * #SettingsScale#)) : ([ChipPercentLevel1:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[Percent2Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#PercentLevel2#
X=#Column1X#
Y=#RowSpacing#
Text="Percent Level 2"
AntiAlias=1

[MeterPercent2]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterPercent2Value]

[MeterPercent2Value]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#PercentLevel2#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables PercentLevel2 "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
OnDismissAction=[!TextEdit:Reset MeterPercent2Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipPercentLevel2] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #PercentLevel2# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "PercentLevel2"][!SetOption ColorPopBG X "([ChipPercentLevel2:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipPercentLevel2:Y] > (560 * #SettingsScale#) ? ([ChipPercentLevel2:Y] - (62 * #SettingsScale#)) : ([ChipPercentLevel2:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[Percent3Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#PercentLevel3#
X=#Column1X#
Y=#RowSpacing#
Text="Percent Level 3"
AntiAlias=1

[MeterPercent3]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterPercent3Value]

[MeterPercent3Value]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#PercentLevel3#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables PercentLevel3 "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
OnDismissAction=[!TextEdit:Reset MeterPercent3Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipPercentLevel3] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #PercentLevel3# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "PercentLevel3"][!SetOption ColorPopBG X "([ChipPercentLevel3:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipPercentLevel3:Y] > (560 * #SettingsScale#) ? ([ChipPercentLevel3:Y] - (62 * #SettingsScale#)) : ([ChipPercentLevel3:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[Percent4Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#PercentLevel4#
X=#Column1X#
Y=#RowSpacing#
Text="Percent Level 4"
AntiAlias=1

[MeterPercent4]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterPercent4Value]

[MeterPercent4Value]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#PercentLevel4#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables PercentLevel4 "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
OnDismissAction=[!TextEdit:Reset MeterPercent4Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipPercentLevel4] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #PercentLevel4# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "PercentLevel4"][!SetOption ColorPopBG X "([ChipPercentLevel4:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipPercentLevel4:Y] > (560 * #SettingsScale#) ? ([ChipPercentLevel4:Y] - (62 * #SettingsScale#)) : ([ChipPercentLevel4:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[FontColorDnText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#FontColorDn#
X=#Column1X#
Y=#RowSpacing#
Text="Net Download"
AntiAlias=1

[MeterFontColorDn]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontColorDnValue]

[MeterFontColorDnValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#FontColorDn#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontColorDn "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterFontColorDnValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipFontColorDn] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontColorDn# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorDn"][!SetOption ColorPopBG X "([ChipFontColorDn:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFontColorDn:Y] > (560 * #SettingsScale#) ? ([ChipFontColorDn:Y] - (62 * #SettingsScale#)) : ([ChipFontColorDn:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[BGColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#BGColor#
X=#Column1X#
Y=#RowSpacing#
Text="Background"
AntiAlias=1

[MeterBGColor]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBGColorValue]

[MeterBGColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#BGColor#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables BGColor "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!redraw][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterBGColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipBGColor] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #BGColor# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "BGColor"][!SetOption ColorPopBG X "([ChipBGColor:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipBGColor:Y] > (560 * #SettingsScale#) ? ([ChipBGColor:Y] - (62 * #SettingsScale#)) : ([ChipBGColor:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[CPUTintText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#CPUIconTint#
X=#Column1X#
Y=#RowSpacing#
Text="CPU Icon"
AntiAlias=1

[MeterCPUTint]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=(-5 * #SettingsScale#)r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterCPUTintValue]

[MeterCPUTintValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#CPUIconTint#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables CPUIconTint "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"]
OnDismissAction=[!TextEdit:Reset MeterCPUTintValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipCPUIconTint] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #CPUIconTint# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "CPUIconTint"][!SetOption ColorPopBG X "([ChipCPUIconTint:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipCPUIconTint:Y] > (560 * #SettingsScale#) ? ([ChipCPUIconTint:Y] - (62 * #SettingsScale#)) : ([ChipCPUIconTint:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[GPUTintText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#GPUIconTint#
X=#Column1X#
Y=#RowSpacing#
Text="GPU Icon"
AntiAlias=1

[MeterGPUTint]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterGPUTintValue]

[MeterGPUTintValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#GPUIconTint#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables GPUIconTint "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\gpu temp"]
OnDismissAction=[!TextEdit:Reset MeterGPUTintValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipGPUIconTint] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #GPUIconTint# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "GPUIconTint"][!SetOption ColorPopBG X "([ChipGPUIconTint:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipGPUIconTint:Y] > (560 * #SettingsScale#) ? ([ChipGPUIconTint:Y] - (62 * #SettingsScale#)) : ([ChipGPUIconTint:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[];========================= Column 2 ============================
;----------------------- Font Color Temp -------------------------
[FontColorTempText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#FontColorTemp#
X=#Column2X# 
Y=#ColumnY#
Text="Temp Font"
AntiAlias=1

[MeterFontColorTemp]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!HideMeter AutoLabelFontColorTemp][!ShowMeter MeterFontColorTempValue][!TextEdit:Focus MeterFontColorTempValue]

[MeterFontColorTempValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#FontColorTemp#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontColorTemp "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterFontColorTempValue][!CommandMeasure AutoColors "Check()"]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipFontColorTemp] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontColorTemp# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorTemp"][!SetOption ColorPopBG X "([ChipFontColorTemp:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFontColorTemp:Y] > (560 * #SettingsScale#) ? ([ChipFontColorTemp:Y] - (88 * #SettingsScale#)) : ([ChipFontColorTemp:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(82 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!SetOption ColorPopAutoIcon Shape "Rectangle 0,0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #TempLevel1# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape2 "Rectangle (7 * #SettingsScale#),0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #TempLevel2# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape3 "Rectangle 0,(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #TempLevel3# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape4 "Rectangle (7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #TempLevel4# | StrokeWidth 0"]#HideTips#[!ShowMeterGroup ColorPop][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[ChipAutoFontColorTemp] ;Shown instead of the chip when the color is Auto ([MeasureColor])
Meter=Shape
Group=Tips
Container=ContainerSelection
X=0r
Y=0r
Shape=Rectangle 0,0,(10 * #SettingsScale#),(10 * #SettingsScale#) | Fill Color #TempLevel1# | StrokeWidth 0
Shape2=Rectangle (10 * #SettingsScale#),0,(10 * #SettingsScale#),(10 * #SettingsScale#) | Fill Color #TempLevel2# | StrokeWidth 0
Shape3=Rectangle 0,(10 * #SettingsScale#),(10 * #SettingsScale#),(10 * #SettingsScale#) | Fill Color #TempLevel3# | StrokeWidth 0
Shape4=Rectangle (10 * #SettingsScale#),(10 * #SettingsScale#),(10 * #SettingsScale#),(10 * #SettingsScale#) | Fill Color #TempLevel4# | StrokeWidth 0
Shape5=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color 0,0,0,0 | StrokeWidth 1 | Stroke Color #InputBorder#
Hidden=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorTemp"][!SetOption ColorPopBG X "([ChipFontColorTemp:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFontColorTemp:Y] > (560 * #SettingsScale#) ? ([ChipFontColorTemp:Y] - (88 * #SettingsScale#)) : ([ChipFontColorTemp:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(82 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!SetOption ColorPopAutoIcon Shape "Rectangle 0,0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #TempLevel1# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape2 "Rectangle (7 * #SettingsScale#),0,(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #TempLevel2# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape3 "Rectangle 0,(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #TempLevel3# | StrokeWidth 0"][!SetOption ColorPopAutoIcon Shape4 "Rectangle (7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#),(7 * #SettingsScale#) | Fill Color #TempLevel4# | StrokeWidth 0"]#HideTips#[!ShowMeterGroup ColorPop][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Auto: follows the level colors. Click for preset colors."

[AutoLabelFontColorTemp] ;"Auto" in place of the typed value
Meter=String
Container=ContainerSelection
MeterStyle=DisplayStyle
X=(#Column2X# + #MeterInputLgSpacingX# + (72 * #SettingsScale#))
Y=0r
Text="Auto"
AntiAlias=1
Hidden=1
LeftMouseUpAction=#CloseDropDowns#[!HideMeter AutoLabelFontColorTemp][!ShowMeter MeterFontColorTempValue][!TextEdit:Focus MeterFontColorTempValue][!Redraw]

[FontEffectTempText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#FontEffectTemp#
X=#Column2X# 
Y=#RowSpacing#
Text="Temp Border"
AntiAlias=1

[MeterFontEffectTemp]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #FontEffectTemp#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontEffectTempValue]

[MeterFontEffectTempValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#FontEffectTemp#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontEffectTemp "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterFontEffectTempValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipFontEffectTemp] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontEffectTemp# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontEffectTemp"][!SetOption ColorPopBG X "([ChipFontEffectTemp:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFontEffectTemp:Y] > (560 * #SettingsScale#) ? ([ChipFontEffectTemp:Y] - (62 * #SettingsScale#)) : ([ChipFontEffectTemp:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[Temp1Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#TempLevel1#
X=#Column2X# 
Y=#RowSpacing#
Text="Temp Level 1"
AntiAlias=1

[MeterTemp1]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTemp1Value]

[MeterTemp1Value]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#TempLevel1#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables TempLevel1 "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterTemp1Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipTempLevel1] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #TempLevel1# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "TempLevel1"][!SetOption ColorPopBG X "([ChipTempLevel1:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipTempLevel1:Y] > (560 * #SettingsScale#) ? ([ChipTempLevel1:Y] - (62 * #SettingsScale#)) : ([ChipTempLevel1:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[Temp2Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#TempLevel2#
X=#Column2X# 
Y=#RowSpacing#
Text="Temp Level 2"
AntiAlias=1

[MeterTemp2]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTemp2Value]

[MeterTemp2Value]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#TempLevel2#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables TempLevel2 "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterTemp2Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipTempLevel2] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #TempLevel2# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "TempLevel2"][!SetOption ColorPopBG X "([ChipTempLevel2:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipTempLevel2:Y] > (560 * #SettingsScale#) ? ([ChipTempLevel2:Y] - (62 * #SettingsScale#)) : ([ChipTempLevel2:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[Temp3Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#TempLevel3#
X=#Column2X# 
Y=#RowSpacing#
Text="Temp Level 3"
AntiAlias=1

[MeterTemp3]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTemp3Value]

[MeterTemp3Value]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#TempLevel3#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables TempLevel3 "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterTemp3Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipTempLevel3] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #TempLevel3# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "TempLevel3"][!SetOption ColorPopBG X "([ChipTempLevel3:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipTempLevel3:Y] > (560 * #SettingsScale#) ? ([ChipTempLevel3:Y] - (62 * #SettingsScale#)) : ([ChipTempLevel3:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[Temp4Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#TempLevel4#
X=#Column2X# 
Y=#RowSpacing#
Text="Temp Level 4"
AntiAlias=1

[MeterTemp4]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTemp4Value]

[MeterTemp4Value]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#TempLevel4#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables TempLevel4 "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterTemp4Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipTempLevel4] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #TempLevel4# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "TempLevel4"][!SetOption ColorPopBG X "([ChipTempLevel4:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipTempLevel4:Y] > (560 * #SettingsScale#) ? ([ChipTempLevel4:Y] - (62 * #SettingsScale#)) : ([ChipTempLevel4:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[FontColorUpText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#FontColorUp#
X=#Column2X# 
Y=#RowSpacing#
Text="Net Upload"
AntiAlias=1

[MeterFontColorUp]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFontColorUpValue]

[MeterFontColorUpValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#FontColorUp#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FontColorUp "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterFontColorUpValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipFontColorUp] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FontColorUp# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FontColorUp"][!SetOption ColorPopBG X "([ChipFontColorUp:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFontColorUp:Y] > (560 * #SettingsScale#) ? ([ChipFontColorUp:Y] - (62 * #SettingsScale#)) : ([ChipFontColorUp:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[RAMTintText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#RamIconTint#
X=#Column2X# 
Y=#RowSpacing#
Text="RAM Icon"
AntiAlias=1

[MeterRAMTint]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterRAMTintValue]

[MeterRAMTintValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#RAMIconTint#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables RAMIconTint "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
OnDismissAction=[!TextEdit:Reset MeterRAMTintValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipRAMIconTint] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #RAMIconTint# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "RAMIconTint"][!SetOption ColorPopBG X "([ChipRAMIconTint:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipRAMIconTint:Y] > (560 * #SettingsScale#) ? ([ChipRAMIconTint:Y] - (62 * #SettingsScale#)) : ([ChipRAMIconTint:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[NetIconText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#NetIconTint#
X=#Column2X# 
Y=#RowSpacing#
Text="Net Icon"
AntiAlias=1

[MeterNetIcon]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterNetIconValue]

[MeterNetIconValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#NetIconTint#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables NetIconTint "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterNetIconValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipNetIconTint] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #NetIconTint# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "NetIconTint"][!SetOption ColorPopBG X "([ChipNetIconTint:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipNetIconTint:Y] > (560 * #SettingsScale#) ? ([ChipNetIconTint:Y] - (62 * #SettingsScale#)) : ([ChipNetIconTint:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[DiskIconText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#DiskIconTint#
X=#Column2X# 
Y=#RowSpacing#
Text="Disk Icon"
AntiAlias=1

[MeterDiskIcon]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterDiskIconValue]

[MeterDiskIconValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#DiskIconTint#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables DiskIconTint "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\disk usage"]
OnDismissAction=[!TextEdit:Reset MeterDiskIconValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipDiskIconTint] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #DiskIconTint# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "DiskIconTint"][!SetOption ColorPopBG X "([ChipDiskIconTint:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipDiskIconTint:Y] > (560 * #SettingsScale#) ? ([ChipDiskIconTint:Y] - (62 * #SettingsScale#)) : ([ChipDiskIconTint:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[BatteryIconText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#BatteryIconTint#
X=#Column1X# 
Y=(530 * #SettingsScale#)
Text="Battery Icon"
AntiAlias=1

[MeterBatteryIcon]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBatteryIconValue]

[MeterBatteryIconValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#BatteryIconTint#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables BatteryIconTint "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\battery"]
OnDismissAction=[!TextEdit:Reset MeterBatteryIconValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipBatteryIconTint] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #BatteryIconTint# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "BatteryIconTint"][!SetOption ColorPopBG X "([ChipBatteryIconTint:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipBatteryIconTint:Y] > (560 * #SettingsScale#) ? ([ChipBatteryIconTint:Y] - (62 * #SettingsScale#)) : ([ChipBatteryIconTint:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

;=================================================================
;--------------------------- Position ----------------------------
;=================================================================
;Moved here from the old Position tab. Same grid as the rest of the page:
;labels at x 40 and 360, boxes at x 190 and 510, rows 40 apart.
;One row with no heading, so the Disk and Battery icon colors fit above it.
[PositionContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle #Spacing1#,0,#ContainerSelectionW#,(60 * #SettingsScale#) | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
Y=(560 * #SettingsScale#)

Odd=#Odd#

;-------------------- Text Offset X ---------------------------
[TextOffsetXText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(580 * #SettingsScale#)
Text="Text Offset X"
AntiAlias=1

[MeterTextOffsetX]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(575 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTextOffsetXValue]

[MeterTextOffsetXValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxInputMdSpacingY#r
InitialText=#TextGaugeX#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables TextGaugeX "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterTextOffsetXValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Moves the numbers inside every gauge left or right. Click to edit. Press Enter to save, or click away to cancel."

;-------------------- Text Offset Y ---------------------------
[TextOffsetYText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(580 * #SettingsScale#)
Text="Text Offset Y"
AntiAlias=1

[MeterTextOffsetY]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(575 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTextOffsetYValue]

[MeterTextOffsetYValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxInputMdSpacingY#r
InitialText=#TextGaugeY#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables TextGaugeY "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterTextOffsetYValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Moves the numbers inside every gauge up or down. Click to edit. Press Enter to save, or click away to cancel."

[MeasureColor] ;Gives an Auto ([MeasureColor]) color a valid value in this window: the window's text color
Measure=String
String=#FontColor#
UpdateDivider=-1

[AutoColors] ;Shows "Auto" and the four-color chip for colors set to [MeasureColor]
Measure=Script
ScriptFile=#@#Scripts\AutoColors.lua
Vars=FontColorPerct:FontColorPerct|FontColorTemp:FontColorTemp
UpdateDivider=-1

;------------------------ FontFacePerct list ------------------------
[FontPerctDropBox]
Meter=Shape
Group=FontPerctDrop
X=([MeterFontFacePerct:X])
Y=([MeterFontFacePerct:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,#BoxValueLgW#,(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[FontPerctDropSegoeUI]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontPerctDrop
W=(91 * #SettingsScale#)
X=([FontPerctDropBox:X])
Y=([FontPerctDropBox:Y] + (15 * #SettingsScale#))
Text="Segoe UI"
FontFace=Segoe UI
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFacePerct "Segoe UI" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontPerctDrop"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
ToolTipType=1
ToolTipText="The Windows font. Even, bold numbers."

[FontPerctDropRoboto]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontPerctDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Roboto"
FontFace=Roboto
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFacePerct "Roboto" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontPerctDrop"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
ToolTipType=1
ToolTipText="Clean and modern. Bundled with the skins."

[FontPerctDropArial]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontPerctDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Arial"
FontFace=Arial
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFacePerct "Arial" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontPerctDrop"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\memory usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"]
ToolTipType=1
ToolTipText="Simple and familiar."

;------------------------ FontFaceTemp list ------------------------
[FontTempDropBox]
Meter=Shape
Group=FontTempDrop
X=([MeterFontFaceTemp:X])
Y=([MeterFontFaceTemp:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,#BoxValueLgW#,(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[FontTempDropSegoeUI]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontTempDrop
W=(91 * #SettingsScale#)
X=([FontTempDropBox:X])
Y=([FontTempDropBox:Y] + (15 * #SettingsScale#))
Text="Segoe UI"
FontFace=Segoe UI
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFaceTemp "Segoe UI" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontTempDrop"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
ToolTipType=1
ToolTipText="The Windows font. Even, bold numbers."

[FontTempDropRoboto]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontTempDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Roboto"
FontFace=Roboto
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFaceTemp "Roboto" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontTempDrop"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
ToolTipType=1
ToolTipText="Clean and modern. Bundled with the skins."

[FontTempDropArial]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontTempDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Arial"
FontFace=Arial
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFaceTemp "Arial" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontTempDrop"][!Refresh][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\network usage"]
ToolTipType=1
ToolTipText="Simple and familiar."

[ColorPopupInclude]
@IncludeColorPopup=#@#Settings\ColorPopup.inc
