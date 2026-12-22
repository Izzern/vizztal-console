[Variables]
; Shared preset color pop-up (Settings\ColorPopup.inc): which setting it
; writes (set by the color chips), where it saves and what it refreshes.
PickVar=AccentColor
PickFile=#@#Sound Deck\Settings\VariablesUser.user.inc
PickRefresh=[!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
@includeHardware=#@#Gauges\Settings\VariablesHardware.inc
@includeUserVars=#@#Sound Deck\Settings\VariablesUser.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc

[SelectionFrame]
Meter=Image
ImageName=#@#Sound Deck\Settings\Panels\Index_5-3.png
GrayScale=1
ImageTint=#ColorTint#,#FrameAlpha#
Y=#SelectionFrameY#
H=#SelectionFrameH#
W=#SelectionFrameW#
AntiAlias=1

[TabSystem]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=#SideTabX#
Y=#SideTabY#
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Sound Deck\Settings\Panels\SoundDeckSystem" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r


SideTab=#SideTab#

[];===============================================================
;------------------------------Look-----------------------------
;=================================================================
[LookContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(95 * #SettingsScale#) | Extend Odd
X=0
Y=(0 * #SettingsScale#)
Odd=#Odd#

[LookTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(10 * #SettingsScale#)
Text="Look:"
AntiAlias=1

[LookInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(13 * #SettingsScale#)
Text="Light or Dark sets the background, the empty sliders and the divider."
AntiAlias=1

[ModeText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(50 * #SettingsScale#)
Text="Mode"
AntiAlias=1

[ToggleModeSD]
;Track and knob in one meter, so the knob is always centered on the track.
;Everything is drawn 5 px in from the meter's corner so nothing is clipped.
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(48 * #SettingsScale#)
Shape=Rectangle (5 * #SettingsScale#),(5 * #SettingsScale#),#ButtonToggleW#,#ButtonToggleH#,#ButtonToggleR# | Fill Color #FontColor#,200 | StrokeColor #FontColor# | StrokeWidth #Spacing1#
Shape2=Ellipse ((5 + #SDModeKnob# + 0.5) * #SettingsScale#),((5 + 6) * #SettingsScale#),(9 * #SettingsScale#) | Fill Color #FontEffectColor#,240 | StrokeColor #FontColor# | StrokeWidth #Spacing2#

[MeterToggleSDLight]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=ButtonStyle
FontColor=0,0,0,0
SolidColor=0,0,0,1
X=(192 * #SettingsScale#)
Y=(44 * #SettingsScale#)
H=(26 * #SettingsScale#)
W=(18 * #SettingsScale#)
Padding=0,0,0,0
;ButtonStyle centers its text; these click areas are placed by their top-left corner
StringAlign=LEFTTOP
Text=" "
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables SDMode "Light" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables SDModeKnob "6" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextColor "30,30,30" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
ToolTipType=1
ToolTipText="Light background, dark text"

[MeterToggleSDDark]
Meter=String
Group=Tips
Container=ContainerSelection
MeterStyle=ButtonStyle
FontColor=0,0,0,0
SolidColor=0,0,0,1
X=(210 * #SettingsScale#)
Y=(44 * #SettingsScale#)
H=(26 * #SettingsScale#)
W=(18 * #SettingsScale#)
Padding=0,0,0,0
;ButtonStyle centers its text; these click areas are placed by their top-left corner
StringAlign=LEFTTOP
Text=" "
LeftMouseUpAction=#CloseDropDowns#[!WriteKeyValue Variables SDMode "Dark" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables SDModeKnob "19" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextColor "255,255,255" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
ToolTipType=1
ToolTipText="Dark background, white text"

[FontText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(50 * #SettingsScale#)
Text="Font"
AntiAlias=1

[FontDropDown]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=(#ContainerSelectionX# + (510 * #SettingsScale#))
Y=(#ContainerSelectionY# + (45 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "SDRowsDrop"][!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "SDFontDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The font of the device name and the volume numbers."

[FontDropDownText]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=LEFTCENTER
X=([FontDropDown:X] + (12 * #SettingsScale#))
Y=([FontDropDown:Y] + (15 * #SettingsScale#))
W=(85 * #SettingsScale#)
ClipString=1
Text="#SDFont#"
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "SDRowsDrop"][!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "SDFontDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The font of the device name and the volume numbers."

[FontDropDownCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([FontDropDown:X] + (105 * #SettingsScale#))
Y=([FontDropDown:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "SDRowsDrop"][!HideMeterGroup "ColorPop"]#HideTips#[!ToggleMeterGroup "SDFontDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The font of the device name and the volume numbers."

[];===============================================================
;-----------------------------Colors----------------------------
;=================================================================
[ColorsContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(135 * #SettingsScale#) | Extend Even
X=0
Y=(95 * #SettingsScale#)
Even=#Even#

[ColorsTitle]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(105 * #SettingsScale#)
Text="Colors:"
AntiAlias=1

[ColorsInstruction]
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=(108 * #SettingsScale#)
Text="Click a chip for preset colors, or type R,G,B and press Enter."
AntiAlias=1

[AccentColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(145 * #SettingsScale#)
Text="Slider"
AntiAlias=1

[MeterAccentColor]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(140 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterAccentColorValue]

[ChipAccentColor] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(145 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #AccentColor# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "AccentColor"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (171 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterAccentColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(145 * #SettingsScale#)
InitialText=#AccentColor#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables AccentColor "[$Input]" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
OnDismissAction=[!TextEdit:Reset MeterAccentColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The volume bars and knobs. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[LevelColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(145 * #SettingsScale#)
Text="Level Glow"
AntiAlias=1

[MeterLevelColor]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(140 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterLevelColorValue]

[ChipLevelColor] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(516 * #SettingsScale#)
Y=(145 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #LevelColor# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "LevelColor"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (510 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (171 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterLevelColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(582 * #SettingsScale#)
Y=(145 * #SettingsScale#)
InitialText=#LevelColor#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables LevelColor "[$Input]" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
OnDismissAction=[!TextEdit:Reset MeterLevelColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The live sound level line under each slider. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[TextColorText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(40 * #SettingsScale#)
Y=(185 * #SettingsScale#)
Text="Text"
AntiAlias=1

[MeterTextColor]
Meter=Shape
Container=ContainerSelection
X=(190 * #SettingsScale#)
Y=(180 * #SettingsScale#)
Shape=Rectangle 0,0,#BoxValueLgW#,#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterTextColorValue]

[ChipTextColor] ;Current color; click for preset colors
Meter=Shape
Group=Tips
Container=ContainerSelection
X=(196 * #SettingsScale#)
Y=(185 * #SettingsScale#)
Shape=Rectangle 0,0,(20 * #SettingsScale#),(20 * #SettingsScale#),(4 * #SettingsScale#) | Fill Color #TextColor# | StrokeWidth 1 | Stroke Color #InputBorder#
DynamicVariables=1
LeftMouseUpAction=#CloseDropDowns#[!SetVariable PickVar "TextColor"][!SetOption ColorPopBG X "(#ContainerSelectionX# + (190 * #SettingsScale#))"][!SetOption ColorPopBG Y "(#ContainerSelectionY# + (211 * #SettingsScale#))"][!SetOption ColorPopBG Shape "Rectangle 0,0,(104 * #SettingsScale#),(56 * #SettingsScale#),#BoxValueMdR# | Fill Color #ListRow# | Stroke Color #InputBorder#"][!UpdateMeter ColorPopBG]#HideTips#[!ShowMeterGroup ColorPop][!HideMeterGroup ColorPopAuto][!UpdateMeterGroup ColorPop][!Redraw]
ToolTipType=1
ToolTipText="Click for preset colors, or type R,G,B in the box."

[MeterTextColorValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(262 * #SettingsScale#)
Y=(185 * #SettingsScale#)
InitialText=#TextColor#
W=(80 * #SettingsScale#)
OnSubmitAction=[!WriteKeyValue Variables TextColor "[$Input]" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
OnDismissAction=[!TextEdit:Reset MeterTextColorValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The device name, the volume numbers and the icons. Type R,G,B (each 0-255) and press Enter, or click the chip for presets."

[BGAlphaText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=(360 * #SettingsScale#)
Y=(185 * #SettingsScale#)
Text="Opacity (%)"
AntiAlias=1

[MeterBGAlpha]
Meter=Shape
Container=ContainerSelection
X=(510 * #SettingsScale#)
Y=(180 * #SettingsScale#)
Shape=Rectangle 0,0,(115 * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterBGAlphaValue]

[MeterBGAlphaValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(567.5 * #SettingsScale#)
Y=(185 * #SettingsScale#)
InitialText=#BGAlpha#
W=(95 * #SettingsScale#)
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables BGAlpha "[$Input]" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
OnDismissAction=[!TextEdit:Reset MeterBGAlphaValue]
AntiAlias=1
ToolTipType=1
ToolTipText="How solid the background is: 0 is clear, 100 is solid. Click to edit. Press Enter to save, or click away to cancel."

[ColorPopupInclude]
@IncludeColorPopup=#@#Settings\ColorPopup.inc

;------------------------ Font list ------------------------
[FontDropBox]
Meter=Shape
Group=SDFontDrop
X=([FontDropDown:X])
Y=([FontDropDown:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,#BoxValueLgW#,(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[FontDropSegoeUI]
Meter=String
MeterStyle=DropDownItemStyle
Group=SDFontDrop
W=(91 * #SettingsScale#)
X=([FontDropBox:X])
Y=([FontDropBox:Y] + (15 * #SettingsScale#))
Text="Segoe UI"
FontFace=Segoe UI
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables SDFont "Segoe UI" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!HideMeterGroup "SDFontDrop"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
ToolTipType=1
ToolTipText="The Windows font."

[FontDropRoboto]
Meter=String
MeterStyle=DropDownItemStyle
Group=SDFontDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Roboto"
FontFace=Roboto
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables SDFont "Roboto" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!HideMeterGroup "SDFontDrop"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
ToolTipType=1
ToolTipText="Clean and modern. Bundled with the skins."

[FontDropArial]
Meter=String
MeterStyle=DropDownItemStyle
Group=SDFontDrop
W=(91 * #SettingsScale#)
X=0r
Y=(30 * #SettingsScale#)r
Text="Arial"
FontFace=Arial
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables SDFont "Arial" "#@#Sound Deck\Settings\VariablesUser.user.inc"][!HideMeterGroup "SDFontDrop"][!Refresh][!Refresh "#ROOTCONFIG#\Sound Deck"]
ToolTipType=1
ToolTipText="Simple and familiar."
