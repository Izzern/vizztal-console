[Variables]
; Shared preset color pop-up (Settings\ColorPopup.inc): which setting it
; writes (set by the color chips), where it saves and what it refreshes.
PickVar=PercentLevel1FPS
PickFile=#@#Gauges\Settings\VariablesUser.user.inc
PickRefresh=[!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
@includeGaugeVars=#@#Gauges\Settings\VariablesGauges.inc
@includeHardware=#@#Gauges\Settings\VariablesHardware.inc
@includeUserVars=#@#Gauges\Settings\VariablesUser.inc
@includeMeasures=#@#Gauges\Settings\Measures.inc
@includeSettingsStyle=#@#Gauges\Styles\DefaultStyle.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc

[SelectionFrame]
Meter=Image
ImageName=#@#\Gauges\Settings\Panels\Index_2-3.png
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
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Gauges\Settings\Panels\FPSSystem" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r
;LeftMouseUpAction=[!WriteKeyValue Variables Selection "Gauges\Settings\Panels\FPSStyle" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[];===============================================================
;--------------------------- Font Face ---------------------------
;=================================================================
[FontContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(80 * #SettingsScale#) | Fill Color 180,180,50,255 | Stroke Color 0,0,0,0 | Extend Odd

Odd=#Odd#

[FontFaceFPSText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=#TitleY#
Text="Font:"
AntiAlias=1

[InstructionFont]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(13 * #SettingsScale#)
Text="Pick a font from the list."
AntiAlias=1

[FontFaceFPSRowText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#Column1X#
Y=(50 * #SettingsScale#)
Text="Font Face"
AntiAlias=1

[MeterFontFaceFPS]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(45 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontFPSDrop"][!UpdateMeter *][!Redraw]

[MeterFontFaceFPSCarrot]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
X=(105 * #SettingsScale#)r
Y=(15 * #SettingsScale#)r
AntiAlias=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontFPSDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Pick the font. These fonts have numbers about the same size, so the text stays in place."

[MeterFontFaceFPSValue]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle
StringAlign=LEFT
X=(-93 * #SettingsScale#)r
Y=(-10 * #SettingsScale#)r
W=(85 * #SettingsScale#)
ClipString=1
Text="#FontFaceFPS#"
AntiAlias=1
LeftMouseUpAction=[!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "FontFPSDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Pick the font. These fonts have numbers about the same size, so the text stays in place."

[];===============================================================
;---------------------------- Colors -----------------------------
;=================================================================
[ColorContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle #Spacing1#,0,#ContainerSelectionW#,(200 * #SettingsScale#) | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Even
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

[InstructionColor]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=#Spacing3#r
Text="Type R,G,B (each 0-255) and press Enter, or click the chip for presets."
AntiAlias=1

[];========================= Column 1 ============================

;----------------------------- %1 --------------------------------
[Percent1Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#PercentLevel1FPS#
X=#Column1X#
Y=#ColumnY#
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
InitialText=#PercentLevel1FPS#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables PercentLevel1FPS "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterPercent1Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipPercentLevel1FPS] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #PercentLevel1FPS# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "PercentLevel1FPS"][!SetOption ColorPopBG X "([ChipPercentLevel1FPS:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipPercentLevel1FPS:Y] > (560 * #SettingsScale#) ? ([ChipPercentLevel1FPS:Y] - (62 * #SettingsScale#)) : ([ChipPercentLevel1FPS:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

;----------------------------- %2 --------------------------------
[Percent2Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#PercentLevel2FPS#
X=#Column1X#
Y=(40 * #SettingsScale#)r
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
InitialText=#PercentLevel2FPS#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables PercentLevel2FPS "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterPercent2Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipPercentLevel2FPS] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #PercentLevel2FPS# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "PercentLevel2FPS"][!SetOption ColorPopBG X "([ChipPercentLevel2FPS:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipPercentLevel2FPS:Y] > (560 * #SettingsScale#) ? ([ChipPercentLevel2FPS:Y] - (62 * #SettingsScale#)) : ([ChipPercentLevel2FPS:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

;----------------------------- %3 --------------------------------
[Percent3Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#PercentLevel3FPS#
;StringStyle=Bold
X=#Column1X#
Y=(40 * #SettingsScale#)r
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
InitialText=#PercentLevel3FPS#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables PercentLevel3FPS "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterPercent3Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipPercentLevel3FPS] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #PercentLevel3FPS# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "PercentLevel3FPS"][!SetOption ColorPopBG X "([ChipPercentLevel3FPS:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipPercentLevel3FPS:Y] > (560 * #SettingsScale#) ? ([ChipPercentLevel3FPS:Y] - (62 * #SettingsScale#)) : ([ChipPercentLevel3FPS:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

;----------------------------- %4 --------------------------------
[Percent4Text]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#PercentLevel4FPS#
;StringStyle=Bold
X=#Column1X#
Y=(40 * #SettingsScale#)r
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
InitialText=#PercentLevel4FPS#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables PercentLevel4FPS "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterPercent4Value]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipPercentLevel4FPS] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column1X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #PercentLevel4FPS# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "PercentLevel4FPS"][!SetOption ColorPopBG X "([ChipPercentLevel4FPS:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipPercentLevel4FPS:Y] > (560 * #SettingsScale#) ? ([ChipPercentLevel4FPS:Y] - (62 * #SettingsScale#)) : ([ChipPercentLevel4FPS:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[];========================= Column 2 ============================
;----------------------- Background Color ------------------------
[BackgroundColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#BGColorFPS#
X=#Column2X#
Y=#ColumnY#
Text="Background Color"
AntiAlias=1

[MeterBackgroundColor]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBackgroundColorValue]

[MeterBackgroundColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=(5 * #SettingsScale#)r
InitialText=#BGColorFPS#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables BGColorFPS "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterBackgroundColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipBGColorFPS] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #BGColorFPS# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "BGColorFPS"][!SetOption ColorPopBG X "([ChipBGColorFPS:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipBGColorFPS:Y] > (560 * #SettingsScale#) ? ([ChipBGColorFPS:Y] - (62 * #SettingsScale#)) : ([ChipBGColorFPS:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

;--------------------------- Gear Tint ---------------------------
[GearTintText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#GearTint#
;StringStyle=Bold
X=#Column2X#
Y=(40 * #SettingsScale#)r
Text="Gear"
AntiAlias=1

[MeterGearTint]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterGearTintValue]

[MeterGearTintValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#GearTint#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables GearTint "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterGearTintValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipGearTint] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #GearTint# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "GearTint"][!SetOption ColorPopBG X "([ChipGearTint:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipGearTint:Y] > (560 * #SettingsScale#) ? ([ChipGearTint:Y] - (62 * #SettingsScale#)) : ([ChipGearTint:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

;-------------------------- Icon Color ---------------------------
[IconColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#FPSIconTint#
;StringStyle=Bold
X=#Column2X#
Y=(40 * #SettingsScale#)r
Text="Icon"
AntiAlias=1

[MeterIconColor]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterIconColorValue]

[MeterIconColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#FPSIconTint#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables FPSIconTint "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterIconColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipFPSIconTint] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #FPSIconTint# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "FPSIconTint"][!SetOption ColorPopBG X "([ChipFPSIconTint:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipFPSIconTint:Y] > (560 * #SettingsScale#) ? ([ChipFPSIconTint:Y] - (62 * #SettingsScale#)) : ([ChipFPSIconTint:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

;----------------------- FPS Border Color ------------------------
[FPSBorderColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
FontColor=#BorderColorFPS#
X=#Column2X#
Y=(40 * #SettingsScale#)r
Text="Text Border Color"
AntiAlias=1

[FPSBorderColor]
Meter=Shape
Container=ContainerSelection
X=#MeterInputLgSpacingX#r
Y=#MeterInputLgSpacingY#r
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #BorderColorFPS#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterFPSBorderColorValue]

[MeterFPSBorderColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(#BoxValueLgSpacingX# + (12 * #SettingsScale#))r
Y=#BoxValueLgSpacingY#r
InitialText=#BorderColorFPS#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables BorderColorFPS "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterFPSBorderColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

[ChipBorderColorFPS] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(#Column2X# + #MeterInputLgSpacingX# + (6 * #SettingsScale#))
Y=0r
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #BorderColorFPS# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "BorderColorFPS"][!SetOption ColorPopBG X "([ChipBorderColorFPS:X] - (6 * #SettingsScale#))"][!SetOption ColorPopBG Y "([ChipBorderColorFPS:Y] > (560 * #SettingsScale#) ? ([ChipBorderColorFPS:Y] - (62 * #SettingsScale#)) : ([ChipBorderColorFPS:Y] + (26 * #SettingsScale#)))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

;=================================================================
;--------------------------- Position ----------------------------
;=================================================================
;Moved here from the old Position tab. Same grid as the rest of the page:
;labels at x 40 and 360, boxes at x 190 and 510, rows 40 apart.
[PositionContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle #Spacing1#,0,#ContainerSelectionW#,(120 * #SettingsScale#) | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
Y=(280 * #SettingsScale#)

Odd=#Odd#

[PositionTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(290 * #SettingsScale#)
Text="Position:"
AntiAlias=1

[PositionInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(293 * #SettingsScale#)
Text="The gauge number, and the overlay box size. Press Enter to save."
AntiAlias=1

;-------------------- Text Offset X ---------------------------
[TextOffsetXText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(330 * #SettingsScale#)
Text="Text Offset X"
AntiAlias=1

[MeterTextOffsetX]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(325 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTextOffsetXValue]

[MeterTextOffsetXValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxInputMdSpacingY#r
InitialText=#TextFPSX#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables TextFPSX "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterTextOffsetXValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

;-------------------- Text Offset Y ---------------------------
[TextOffsetYText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(330 * #SettingsScale#)
Text="Text Offset Y"
AntiAlias=1

[MeterTextOffsetY]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(325 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTextOffsetYValue]

[MeterTextOffsetYValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxInputMdSpacingY#r
InitialText=#TextFPSY#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables TextFPSY "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterTextOffsetYValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

;-------------------- Overlay Width ---------------------------
[OverlayWText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(370 * #SettingsScale#)
Text="Overlay Width"
AntiAlias=1

[MeterOverlayW]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(365 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterOverlayWValue]

[MeterOverlayWValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxInputMdSpacingY#r
InitialText=#OverlayW#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables OverlayW "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterOverlayWValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

;-------------------- Overlay Height --------------------------
[OverlayHText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(370 * #SettingsScale#)
Text="Overlay Height"
AntiAlias=1

[MeterOverlayH]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(365 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterOverlayHValue]

[MeterOverlayHValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxInputMdSpacingY#r
InitialText=#OverlayH#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables OverlayH "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterOverlayHValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Click to edit. Press Enter to save, or click away to cancel."

;------------------------ FontFaceFPS list ------------------------
[FontFPSDropBox]
Meter=Shape
Group=FontFPSDrop
X=([MeterFontFaceFPS:X])
Y=([MeterFontFaceFPS:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,#BoxValueLgW#,(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[FontFPSDropSegoeUI]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontFPSDrop
W=(91 * #SettingsScale#)
X=([FontFPSDropBox:X])
Y=([FontFPSDropBox:Y] + (15 * #SettingsScale#))
Text="Segoe UI"
FontFace=Segoe UI
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFaceFPS "Segoe UI" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontFPSDrop"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
ToolTipType=1
ToolTipText="The Windows font. Even, bold numbers."

[FontFPSDropRoboto]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontFPSDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Roboto"
FontFace=Roboto
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFaceFPS "Roboto" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontFPSDrop"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
ToolTipType=1
ToolTipText="Clean and modern. Bundled with the skins."

[FontFPSDropArial]
Meter=String
MeterStyle=DropDownItemStyle
Group=FontFPSDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Arial"
FontFace=Arial
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables FontFaceFPS "Arial" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "FontFPSDrop"][!Refresh][!Refresh "#ROOTCONFIG#\fps Counter"]
ToolTipType=1
ToolTipText="Simple and familiar."

[ColorPopupInclude]
@IncludeColorPopup=#@#Settings\ColorPopup.inc
