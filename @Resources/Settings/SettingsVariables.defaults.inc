;=================================================================
;------------- Settings Panel Variables Config File --------------
;=================================================================
;To customize or restore defaults click on any of the Izzern Honeycomb Icons (CPU, GPU, or RAM).

[Variables]
;======================================
;---------- Position & Scale ----------
;======================================
SettingsScale=0.9
IndicatorPosition=19
IndicatorPositionClock=19

Unchecked=[\x2610]
Checked=[\x2611]

; Background
BGW=(793 * #SettingsScale#)
BGH=(755 * #SettingsScale#)

; Style Columns
Column1X=(40 * #SettingsScale#)
Column2X=(360 * #SettingsScale#)
ColumnY=(130 * #SettingsScale#)

; Every Settings page uses one grid: labels at x 40 and 360, boxes at x 190
; and 510, rows 40 apart, each section starting with a 32 px heading.
RowSpacing=(40 * #SettingsScale#)r

; Check Boxes
BoxModeSize=(5 * #SettingsScale#)
BoxModeX=(18 * #SettingsScale#)
BoxModeY=(40 * #SettingsScale#)
BoxSpacingTheme=(25 * #SettingsScale#)
BoxCheckSize=(10 * #SettingsScale#)

;Settings Scale
BoxValueSmW=(35 * #SettingsScale#)
BoxValueSmH=(25 * #SettingsScale#)
BoxValueSmX=(19 * #SettingsScale#)

BoxInputSmH=(20 * #SettingsScale#)
BoxInputSmY=(2.5 * #SettingsScale#)

; System and Position Boxes
BoxValueMdW=(60 * #SettingsScale#)
BoxValueMdH=(30 * #SettingsScale#)
BoxValueMdR=(5 * #SettingsScale#)
BoxValueMdX=(480 * #SettingsScale#)
BoxValueMdSpacingY=(5 * #SettingsScale#)

BoxInputMdW=(60 * #SettingsScale#)
BoxInputMdH=(20 * #SettingsScale#)
BoxInputMdY=(3 * #SettingsScale#)r
BoxInputMdX=(6 * #SettingsScale#)
BoxInputMdSpacingY=(5 * #SettingsScale#)

;Style Boxes
BoxValueLgW=(115 * #SettingsScale#)
BoxValueLgH=(30 * #SettingsScale#)
BoxValueLgSpacingY=(5 * #SettingsScale#)
BoxValueLgSpacingX=(60 * #SettingsScale#)

BoxInputLgH=(20 * #SettingsScale#)
BoxInputLgY=(3 * #SettingsScale#)r
BoxInputLgX=(6 * #SettingsScale#)
BoxInputLgSpacingY=(5 * #SettingsScale#)
MeterInputLgSpacingX=(150 * #SettingsScale#)
MeterInputLgSpacingY=(-5 * #SettingsScale#)
;TextEdit meter widths (fit inside the Sm/Md/Lg value boxes)
TextEditSmW=(31 * #SettingsScale#)
TextEditMdW=(54 * #SettingsScale#)
TextEditLgW=(105 * #SettingsScale#)
TextEditLocW=(#BoxValueMdW# * 1.7)

; Close Button
ButtonCloseSize=(20 * #SettingsScale#)
ButtonCloseR=(5 * #SettingsScale#)
ButtonCloseX=(757 * #SettingsScale#)
ButtonCloseY=(15 * #SettingsScale#)

; Bottom Buttons
ButtonBottomW=(220 * #SettingsScale#)
ButtonBottomH=(30 * #SettingsScale#)

; Dark/Light Toggle
ButtonToggleW=(26 * #SettingsScale#)
ButtonToggleH=(12 * #SettingsScale#)
ButtonToggleR=(5 * #SettingsScale#)
ButtonToggleX=(60 * #SettingsScale#)
ButtonToggleY=(6.5 * #SettingsScale#)

; Heading
HeaderH=(75 * #SettingsScale#)
HeaderW=#BGW#
HeaderX=(1 * #SettingsScale#)
HeaderY=(1 * #SettingsScale#)

;Icon
IconSquareH=(20 * #SettingsScale#)

; Title
TitleX=(15 * #SettingsScale#)
TitleY=(10 * #SettingsScale#)
; Gap between a section title and the instruction text after it, as on the Scale rows.
TitleTextGap=(10 * #SettingsScale#)
TitleSpacing=(40 * #SettingsScale#)
TitleScaleX=(15 * #SettingsScale#)

; Selection Container
ContainerSelectionW=(675 * #SettingsScale#)
ContainerSelectionH=(620 * #SettingsScale#)
ContainerSelectionR=(18 * #SettingsScale#)
ContainerSelectionX=(113 * #SettingsScale#)
ContainerSelectionY=(129 * #SettingsScale#)

ContainerScaleH=(70 * #SettingsScale#)

; Settings Container (Bottom Left)
ContainerSettingsW=(105 * #SettingsScale#)
ContainerSettingsH=(215 * #SettingsScale#)
ContainerSettingsR=(10 * #SettingsScale#)
ContainerSettingsX=(7 * #SettingsScale#)
ContainerSettingsY=(495 * #SettingsScale#)

; Tab Selection Container
SelectionFrameW=(794 * #SettingsScale#)
SelectionFrameH=(763 * #SettingsScale#)
SelectionFrameX=(-9 * #SettingsScale#)
SelectionFrameY=(-7 * #SettingsScale#)

; Generic Spacing
Spacing1=(1 * #SettingsScale#)
Spacing-1=(-1 * #SettingsScale#)
Spacing2=(2 * #SettingsScale#)
Spacing3=(3 * #SettingsScale#)
Spacing10=(10 * #SettingsScale#)
Spacing-10=(-10 * #SettingsScale#)
Spacing15=(15 * #SettingsScale#)
Spacing50=(50 * #SettingsScale#)

; Misc
GPUTextW=(260 * #SettingsScale#)

; Tabs
TopTabW=(122 * #SettingsScale#)
TopTabH=(40 * #SettingsScale#)
TopTabX=(113 * #SettingsScale#)
TopTabY=(83 * #SettingsScale#)
SideTabW=(105 * #SettingsScale#)
SideTabH=(54 * #SettingsScale#)
SideTabX=(8 * #SettingsScale#)
SideTabY=(115 * #SettingsScale#)

; Shape Styles
Odd=Fill Color #FontColor#,1 | StrokeWidth 0 | Stroke Color 0,0,0,1
Even=Fill Color #BandColor# | StrokeWidth 0 | Stroke Color 0,0,0,1

; Closes every Settings dropdown list (used by clicks on the background
; and outside the window). Add a new list's Group here.
;While a dropdown list or pop-up is open, the tooltips of the items under it
;(the Tips group) are turned off, so only the list's own tooltips show.
HideTips=[!SetOptionGroup Tips ToolTipHidden 1][!UpdateMeterGroup Tips]
ShowTips=[!SetOptionGroup Tips ToolTipHidden 0][!UpdateMeterGroup Tips]
CloseDropDowns=[!HideMeterGroup "DropDown"][!HideMeterGroup "GPUDrop"][!HideMeterGroup "NetDrop"][!HideMeterGroup "DSDrop"][!HideMeterGroup "VisDrop"][!HideMeterGroup "BGDrop"][!HideMeterGroup "FillDrop"][!HideMeterGroup "FontDrop"][!HideMeterGroup "FontPerctDrop"][!HideMeterGroup "FontTempDrop"][!HideMeterGroup "FontFPSDrop"][!HideMeterGroup "SDRowsDrop"][!HideMeterGroup "SDFontDrop"][!HideMeterGroup "ColorPop"]#ShowTips#[!UpdateMeter *][!Redraw]

TopTab=Fill Color 0,0,0,0 | StrokeWidth 0 | Stroke Color 255,255,255
SideTab=Fill Color 0,0,0,0 | StrokeWidth 0

;======================================
;--------------- Colors ---------------
;======================================
GearTint=155,155,155

;======================================
;------------- Text Styles ------------
;======================================
FontFace=Segoe UI

FontSizeTitle=(13 * #SettingsScale#)
FontSizeText=(12 * #SettingsScale#)
FontSizeButton=(14 * #SettingsScale#)

;======================================
;-------------- User Vars -------------
;======================================
FontColor=255,255,255
ThemeState=0
BGImage=#@#Settings\Images\Settings_BG-Dark.png
ContainerSettingsBG=#@#Settings\Images\PopUpBG-Dark.png
FontEffectColor=20,20,20
SolidColor=#ColorTint#,180
BorderColor=80,80,80
FrameColor=170,170,170,220
FrameAlpha=255
ColorTint=0,187,249
ColorSelection=4
Mode=1

; Input boxes, dropdowns and highlights. The Light and Dark buttons write the
; light or dark set into SettingsVariables.user.inc; these are the dark set.
; ColorTintInk is a darker shade of ColorTint, saved by each color swatch, so
; outlines and white text on highlights stay readable on light backgrounds.
ColorTintInk=0,115,154
; Tint of the even banded rows: the light tint faintly in dark mode, the
; darker accent a little stronger in light mode (set by the Light/Dark buttons).
BandColor=#ColorTint#,12
InputFill=0,0,0,90
InputText=245,245,245
InputBorder=#ColorTint#
ListRow=30,30,30,240
ListText=255,255,255
Highlight=#ColorTintInk#
HighlightText=255,255,255
LabelEffect=SHADOW
HeaderImage=#@#Settings\Images\Header-Dark.png

;======================================
;--------------- Styles ---------------
;======================================
[TitleStyle]
FontColor=#FontColor#
FontEffectColor=#FontEffectColor#
FontFace=#FontFace#
FontSize=(12 * #SettingsScale#)
StringAlign=LEFTTOP
StringEffect=#LabelEffect#
StringStyle=BOLD

[TextStyle]
FontColor=#FontColor#
FontEffectColor=#FontEffectColor#,200
FontFace=#FontFace#
FontSize=(11 * #SettingsScale#)
StringAlign=LEFTTOP
StringEffect=#LabelEffect#

[DisplayStyle]
FontColor=#InputText#
FontFace=#FontFace#
FontSize=(11 * #SettingsScale#)
StringAlign=CENTER
StringEffect=NONE

[DropDownItemStyle] ;One row of an open dropdown list in Settings
FontColor=#ListText#
FontFace=#FontFace#
FontSize=(11 * #SettingsScale#)
StringAlign=LEFTCENTER
StringStyle=BOLD
StringEffect=NONE
SolidColor=#ListRow#
Padding=(12 * #SettingsScale#),0,(12 * #SettingsScale#),0
W=(226 * #SettingsScale#)
H=(30 * #SettingsScale#)
MouseOverAction=[!SetOption #CURRENTSECTION# SolidColor "#Highlight#"][!SetOption #CURRENTSECTION# FontColor "#HighlightText#"][!UpdateMeter #CURRENTSECTION#][!Redraw]
MouseLeaveAction=[!SetOption #CURRENTSECTION# SolidColor "#ListRow#"][!SetOption #CURRENTSECTION# FontColor "#ListText#"][!UpdateMeter #CURRENTSECTION#][!Redraw]

[ButtonStyle]
FontColor=#FontEffectColor#
FontEffectColor=#FontColor#,200
FontFace=#FontFace#
FontSize=(11 * #SettingsScale#)
StringAlign=CENTERCENTER
StringEffect=NONE
StringStyle=BOLD
Padding=(5.5 * #SettingsScale#),(5.5 * #SettingsScale#),(6 * #SettingsScale#),(5.5 * #SettingsScale#)
SolidColor=#SolidColor#

[ButtonTextStyle]
FontColor=#FontColor#
FontEffectColor=#FontEffectColor#,100
FontFace=#FontFace#
FontSize=(10 * #SettingsScale#)
StringAlign=LEFT
StringEffect=SHADOW
StringStyle=BOLD

[InputStyle]
FontColor=#InputText#
FontFace=#FontFace#
StringEffect=NONE

[TextEditStyle] ;Rainmeter 5.0 TextEdit meter (replaces the InputText plugin)
CaretColor=#InputText#
SelectionColor=#ColorTint#,90
