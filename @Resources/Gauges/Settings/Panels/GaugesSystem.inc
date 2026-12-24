[Variables]
@includeGaugeVars=#@#Gauges\Settings\VariablesGauges.inc
@includeHardware=#@#Gauges\Settings\VariablesHardware.inc
@includeUserVars=#@#Gauges\Settings\VariablesUser.inc
@includeMeasures=#@#Gauges\Settings\Measures.inc
@includeSettingsStyle=#@#Gauges\Styles\DefaultStyle.inc
@includeSettingsVars=#@#Settings\SettingsVariables.inc
@includeDefaults=#SKINSPATH##ROOTCONFIG#\Settings\Defaults\Default.inc
DefaultWindowPath=

[SelectionFrame]
Meter=Image
ImageName=#@#\Gauges\Settings\Panels\Index_1-1.png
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
;LeftMouseUpAction=[!WriteKeyValue Variables Selection "Gauges\Settings\Panels\GaugesSystem" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[TabStyle]
Meter=Shape
Shape=Rectangle 0,0,#SideTabW#,#SideTabH# | Extend SideTab
X=0r
Y=#SideTabH#r
LeftMouseUpAction=[!WriteKeyValue Variables Selection "Gauges\Settings\Panels\GaugesStyle" "#@#Settings\Selection.user.inc"][!Refresh]

SideTab=#SideTab#

[];===============================================================
;----------------------------- Scale -----------------------------
;=================================================================
[ScaleContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,#ContainerScaleH# | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Odd
X=0
Y=0

Odd=#Odd#

[ScaleText] ;Scale Title
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=#TitleY#r
Text="Scale:"
AntiAlias=1

[InstructionScale] ;Instruction Text
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=(55 * #SettingsScale#)r
Y=#Spacing3#r
Text="Type a value and press Enter. Use a leading zero#CRLF#for values under 1, e.g. 0.5."
AntiAlias=1

[MeterScale] ;Input Box
Meter=Shape
Container=ContainerSelection
X=(480 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterScaleValue]

[MeterScaleValue] ;Current Scale
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=(31 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
InitialText=#ScaleGauge#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables ScaleGauge "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
OnDismissAction=[!TextEdit:Reset MeterScaleValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Size of every gauge. 1 is normal, 0.5 is half, 2 is double. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;------------------------ Network Adapter ------------------------
;=================================================================
[NetworkContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(135 * #SettingsScale#) | Fill Color 180,180,50,255 | Stroke Color 0,0,0,0 | Extend Odd
Y=(150 * #SettingsScale#)
Odd=#Odd#

[NetworkText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(171 * #SettingsScale#)
Text="Network Adapter:"
AntiAlias=1

[DropDownNet]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,(250 * #SettingsScale#),(30 * #SettingsScale#),#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=([NetworkText:X] + (150 * #SettingsScale#))
Y=[NetworkText:Y]
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "GPUDropDownBox"][!HideMeter "GPUDropItem0"][!HideMeter "GPUDropItem1"][!HideMeter "GPUDropItem2"][!HideMeter "GPUDropItem3"][!HideMeter "GPUDropItem4"][!HideMeter "DropDownBox"][!HideMeter "DropdownGauge"][!HideMeter "DropdownHoneycomb"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "NetDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The network adapter the Network gauge watches. Click to pick another."

[DropDownNetText]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
X=([NetworkText:X] + (265 * #SettingsScale#))
Y=(15 * #SettingsScale#)r
W=(200 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="#NetAdapterNameSelection#"
ClipString=1
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "GPUDropDownBox"][!HideMeter "GPUDropItem0"][!HideMeter "GPUDropItem1"][!HideMeter "GPUDropItem2"][!HideMeter "GPUDropItem3"][!HideMeter "GPUDropItem4"][!HideMeter "DropDownBox"][!HideMeter "DropdownGauge"][!HideMeter "DropdownHoneycomb"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "NetDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The network adapter the Network gauge watches. Click to pick another."

[DropDownNetCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([DropDownNet:X] + (238 * #SettingsScale#))
Y=([DropDownNet:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "GPUDropDownBox"][!HideMeter "GPUDropItem0"][!HideMeter "GPUDropItem1"][!HideMeter "GPUDropItem2"][!HideMeter "GPUDropItem3"][!HideMeter "GPUDropItem4"][!HideMeter "DropDownBox"][!HideMeter "DropdownGauge"][!HideMeter "DropdownHoneycomb"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "NetDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The network adapter the Network gauge watches. Click to pick another."

[InstructionMaxAdapterSpeed] ;Instruction Text
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=([NetworkText:X] - (100 * #SettingsScale#))
Y=(55 * #SettingsScale#)r
Text="Type the adapter's max speed in Mbps and press Enter.#CRLF#The network gauges use it as their 100%."
AntiAlias=1

[MeterMaxAdapterSpeed]
Meter=Shape
Container=ContainerSelection
X=(520 * #SettingsScale#)r
Y=#BoxValueMdSpacingY#r
Shape=Rectangle 0,0,#BoxValueMdW#,#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterMaxAdapterSpeedValue]

[MeterMaxAdapterSpeedValue]
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=#BoxValueMdH#r
Y=#BoxValueMdSpacingY#r
InitialText=#MaxAdapterSpeed#
W=#TextEditMdW#
InputFilter=Decimal
OnSubmitAction=[!WriteKeyValue Variables MaxAdapterSpeed "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]
OnDismissAction=[!TextEdit:Reset MeterMaxAdapterSpeedValue]
AntiAlias=1
ToolTipType=1
ToolTipText="Your connection's top speed in Mbps. The Network gauge is full at this speed. Click to edit. Press Enter to save, or click away to cancel."

;=================================================================
;------------------------- GPU Selection -------------------------
;=================================================================
[GPUContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(65 * #SettingsScale#) | Fill Color 100,100,255,255 | Stroke Color 0,0,0,0 | Extend Even
Y=(300 * #SettingsScale#)
Even=#Even#

[GPUSelectionText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(15 * #SettingsScale#)r
Text="GPU Selection:"
AntiAlias=1

[DropDownGPU]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,(250 * #SettingsScale#),(30 * #SettingsScale#),#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=([GPUSelectionText:X] + (150 * #SettingsScale#))
Y=[GPUSelectionText:Y]
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "DropDownBox"][!HideMeter "DropdownGauge"][!HideMeter "DropdownHoneycomb"][!HideMeter "NetDropDownBox"][!HideMeter "NetDropItem1"][!HideMeter "NetDropItem2"][!HideMeter "NetDropItem3"][!HideMeter "NetDropItem4"][!HideMeter "NetDropItem5"][!HideMeter "NetDropItem6"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "GPUDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The GPU the GPU gauges show. Combined averages load and adds up VRAM across all GPUs."

[DropDownGPUText]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
X=([GPUSelectionText:X] + (265 * #SettingsScale#))
Y=(15 * #SettingsScale#)r
W=(200 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="#GPUSelection#"
ClipString=1
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "DropDownBox"][!HideMeter "DropdownGauge"][!HideMeter "DropdownHoneycomb"][!HideMeter "NetDropDownBox"][!HideMeter "NetDropItem1"][!HideMeter "NetDropItem2"][!HideMeter "NetDropItem3"][!HideMeter "NetDropItem4"][!HideMeter "NetDropItem5"][!HideMeter "NetDropItem6"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "GPUDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The GPU the GPU gauges show. Combined averages load and adds up VRAM across all GPUs."

[DropDownGPUCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([DropDownGPU:X] + (238 * #SettingsScale#))
Y=([DropDownGPU:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "DropDownBox"][!HideMeter "DropdownGauge"][!HideMeter "DropdownHoneycomb"][!HideMeter "NetDropDownBox"][!HideMeter "NetDropItem1"][!HideMeter "NetDropItem2"][!HideMeter "NetDropItem3"][!HideMeter "NetDropItem4"][!HideMeter "NetDropItem5"][!HideMeter "NetDropItem6"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "GPUDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The GPU the GPU gauges show. Combined averages load and adds up VRAM across all GPUs."

[];===============================================================
;-------------------------- Disk Drive ---------------------------
;Before Style Selection so the open Style list draws over this row.
;=================================================================
[DiskContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(65 * #SettingsScale#) | Fill Color 100,100,255,255 | Stroke Color 0,0,0,0 | Extend Even
Y=(455 * #SettingsScale#)
Even=#Even#

[DiskText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(15 * #SettingsScale#)r
Text="Disk Drives:"
AntiAlias=1

[InstructionDisk] ;Instruction Text
Meter=String
Container=ContainerSelection
MeterStyle=TextStyle
X=#TitleTextGap#R
Y=#Spacing3#r
Text="Type drive letters, e.g. CDE, and press Enter.#CRLF#Click the Disk gauge to step through them."
AntiAlias=1

[MeterDiskDrive] ;Input Box
Meter=Shape
Container=ContainerSelection
X=(520 * #SettingsScale#)
Y=#BoxValueMdSpacingY#r
Shape=Rectangle 0,0,(#BoxValueMdW# * 2),#BoxValueMdH#,#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
LeftMouseUpAction=#CloseDropDowns#[!TextEdit:Focus MeterDiskDriveValue]

[MeterDiskDriveValue] ;Drive letters
Meter=TextEdit
Group=Tips
Container=ContainerSelection
MeterStyle=DisplayStyle | TextEditStyle
X=#BoxValueMdW#r
Y=#BoxValueMdSpacingY#r
InitialText=#DiskDrives#
W=(#BoxValueMdW# * 2 - (6 * #SettingsScale#))
MaxLength=12
InputFilter=RegExp
InputRegExp=[A-Za-z]*
InputCase=Upper
OnSubmitAction=[!WriteKeyValue Variables DiskDrives "[$Input]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\disk usage"]
OnDismissAction=[!TextEdit:Reset MeterDiskDriveValue]
AntiAlias=1
ToolTipType=1
ToolTipText="The drives the Disk gauge steps through, by letter: CDE for C:, D: and E:. Click the gauge, or scroll on it, for the next drive. Click to edit. Press Enter to save, or click away to cancel."

[];===============================================================
;------------------------ Style Selection ------------------------
;=================================================================
[StyleContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(80 * #SettingsScale#) | Fill Color 180,180,50,255 | Stroke Color 0,0,0,0 | Extend Odd
Y=(370 * #SettingsScale#)
Odd=#Odd#

[StyleText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(25 * #SettingsScale#)r
Text="Style Selection:"
AntiAlias=1

[DropDownStyle]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,(250 * #SettingsScale#),(30 * #SettingsScale#),#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=([StyleText:X] + (150 * #SettingsScale#))
Y=[StyleText:Y]
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "GPUDropDownBox"][!HideMeter "GPUDropItem0"][!HideMeter "GPUDropItem1"][!HideMeter "GPUDropItem2"][!HideMeter "GPUDropItem3"][!HideMeter "GPUDropItem4"][!HideMeter "NetDropDownBox"][!HideMeter "NetDropItem1"][!HideMeter "NetDropItem2"][!HideMeter "NetDropItem3"][!HideMeter "NetDropItem4"][!HideMeter "NetDropItem5"][!HideMeter "NetDropItem6"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "DropDown"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The look of every gauge: round Gauge or hexagon Honeycomb."

[DropDownText]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
X=([StyleText:X] + (265 * #SettingsScale#))
Y=(15 * #SettingsScale#)r
W=(200 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="#ActiveStyle#"
ClipString=1
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "GPUDropDownBox"][!HideMeter "GPUDropItem0"][!HideMeter "GPUDropItem1"][!HideMeter "GPUDropItem2"][!HideMeter "GPUDropItem3"][!HideMeter "GPUDropItem4"][!HideMeter "NetDropDownBox"][!HideMeter "NetDropItem1"][!HideMeter "NetDropItem2"][!HideMeter "NetDropItem3"][!HideMeter "NetDropItem4"][!HideMeter "NetDropItem5"][!HideMeter "NetDropItem6"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "DropDown"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The look of every gauge: round Gauge or hexagon Honeycomb."

[DropDownCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([DropDownStyle:X] + (238 * #SettingsScale#))
Y=([DropDownStyle:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeter "GPUDropDownBox"][!HideMeter "GPUDropItem0"][!HideMeter "GPUDropItem1"][!HideMeter "GPUDropItem2"][!HideMeter "GPUDropItem3"][!HideMeter "GPUDropItem4"][!HideMeter "NetDropDownBox"][!HideMeter "NetDropItem1"][!HideMeter "NetDropItem2"][!HideMeter "NetDropItem3"][!HideMeter "NetDropItem4"][!HideMeter "NetDropItem5"][!HideMeter "NetDropItem6"][!HideMeterGroup "DSDrop"]#HideTips#[!ToggleMeterGroup "DropDown"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="The look of every gauge: round Gauge or hexagon Honeycomb."

[DropDownBox]
Meter=Shape
Group=DropDown
X=([StyleText:X] + (150 * #SettingsScale#))
Y=([StyleText:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,(250 * #SettingsScale#),(60 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[DropdownGauge]
Meter=String
MeterStyle=DropDownItemStyle
Group=DropDown
X=([DropDownBox:X])
Y=([DropDownBox:Y] + (15 * #SettingsScale#))
Text="Gauge"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables ActiveStyle "Gauge" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextGaugeX "30" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextGaugeY "24" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables FontColorPerct "[MeasureColor]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables FontColorTemp "[MeasureColor]" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"][!HideMeterGroup "DropDown"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Round gauges with a filling arc."

[DropdownHoneycomb]
Meter=String
MeterStyle=DropDownItemStyle
Group=DropDown
X=0r
Y=(30 * #SettingsScale#)r
Text="Honeycomb"
ClipString=1
AntiAlias=1
DynamicVariables=1
Hidden=1
LeftMouseUpAction=[!WriteKeyValue Variables ActiveStyle "Honeycomb" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextGaugeX "25" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables TextGaugeY "20" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables FontColorPerct "255,255,255,240" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables FontColorTemp "255,255,255,240" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"][!HideMeterGroup "DropDown"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Hexagon tiles that fill with color."

[];===============================================================
;------------------------- Data Source ---------------------------
;=================================================================
[DataSourceContainer]
Meter=Shape
Container=ContainerSelection
Shape=Rectangle 0,0,#ContainerSelectionW#,(80 * #SettingsScale#) | Fill Color 255,100,100,255 | Stroke Color 0,0,0,0 | Extend Even
Y=(70 * #SettingsScale#)
Even=#Even#

[DataSourceText]
Meter=String
Container=ContainerSelection
MeterStyle=TitleStyle
X=#TitleX#
Y=(25 * #SettingsScale#)r
Text="Data Source:"
AntiAlias=1

[MeasureDataSource]
Measure=String
String=#DataSource#
RegExpSubstitute=1
Substitute="^BuiltIn$":"Built-in","^Afterburner$":"Afterburner","^HWiNFO$":"HWiNFO"
UpdateDivider=-1

[DropDownDataSource]
Meter=Shape
Group=Tips
Shape=Rectangle 0,0,(250 * #SettingsScale#),(30 * #SettingsScale#),#BoxValueMdR# | Fill Color #InputFill# | Stroke Color #InputBorder#
X=([DataSourceText:X] + (150 * #SettingsScale#))
Y=[DataSourceText:Y]
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "DropDown"][!HideMeterGroup "GPUDrop"][!HideMeterGroup "NetDrop"]#HideTips#[!ToggleMeterGroup "DSDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Where the gauges get their readings. Hover an option for what it needs."

[DropDownDataSourceText]
Meter=String
Group=Tips
MeasureName=MeasureDataSource
MeterStyle=DisplayStyle
X=([DataSourceText:X] + (265 * #SettingsScale#))
Y=(15 * #SettingsScale#)r
W=(200 * #SettingsScale#)
StringAlign=CENTERCENTER
Text="%1"
ClipString=1
AntiAlias=1
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "DropDown"][!HideMeterGroup "GPUDrop"][!HideMeterGroup "NetDrop"]#HideTips#[!ToggleMeterGroup "DSDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Where the gauges get their readings. Hover an option for what it needs."

[DropDownDataSourceCarrot]
Meter=String
Group=Tips
MeterStyle=DisplayStyle
StringAlign=RIGHTCENTER
Text="[\x25BE]"
AntiAlias=1
X=([DropDownDataSource:X] + (238 * #SettingsScale#))
Y=([DropDownDataSource:Y] + (15 * #SettingsScale#))
DynamicVariables=1
LeftMouseUpAction=[!HideMeterGroup "DropDown"][!HideMeterGroup "GPUDrop"][!HideMeterGroup "NetDrop"]#HideTips#[!ToggleMeterGroup "DSDrop"][!UpdateMeter *][!Redraw]
ToolTipType=1
ToolTipText="Where the gauges get their readings. Hover an option for what it needs."

[MeasureDataSourceNote] ;Where FPS comes from, or a hint when HWiNFO is picked but gives no readings
Measure=String
String=#DataSource#:[HWiNFOFound:0]~FPS from: [MeasureFPSSource]
RegExpSubstitute=1
Substitute="^HWiNFO:0~.*$":"No readings found. Hover HWiNFO in this list for the steps.","^[^~]*~":""
DynamicVariables=1

[DataSourceFPSNote]
Meter=String
MeterStyle=TextStyle
X=([DropDownDataSource:X])
Y=([DropDownDataSource:Y] + (34 * #SettingsScale#))
Text="[MeasureDataSourceNote]"
AntiAlias=1
DynamicVariables=1

[];===============================================================
;----------------------- Button Container ------------------------
;=================================================================
[ButtonContainer]
Meter=Image
SolidColor=#ColorTint#,12
X=#ContainerSelectionX#
Y=(685 * #SettingsScale#)
W=#ContainerSelectionW#
H=#ContainerScaleH#

;------------------------ Default Button -------------------------
[ContainerDefault]
Meter=Shape
Shape=Rectangle 0,0,#ButtonBottomW#,#ButtonBottomH#,#BoxValueMdR# | Fill Color 204,0,0,255 | Stroke Color 0,0,0,0
X=(75 * #SettingsScale#)r
Y=(([ButtonContainer:H] - #ButtonBottomH#) / 2)r

[DefaultButton]
Meter=String
Container=ContainerDefault
FontColor=255,255,255
FontEffectColor=0,0,0
FontSize=#FontSizeTitle#
StringAlign=CENTERCENTER
StringEffect=BORDER
SolidColor=204,0,0
X=(#ButtonBottomW# / 2)r
Y=#Spacing15#r
W=#ButtonBottomW#
H=#ButtonBottomH#
Text="Restore Default Settings"
AntiAlias=1
MouseOverAction=[!ShowMeter DefaultButtonActive][!HideMeter DefaultButton][!Redraw]

[DefaultButtonActive]
Meter=String
Group=Tips
Container=ContainerDefault
FontColor=255,255,255
FontEffectColor=0,0,0
FontSize=#FontSizeButton#
StringAlign=CENTERCENTER
StringStyle=BOLD
StringEffect=BORDER
SolidColor=204,0,0
X=r
Y=r
W=#ButtonBottomW#
H=(33 * #SettingsScale#)
Text="Restore Default Settings"
AntiAlias=1
Hidden=1
ToolTipType=1
ToolTipText="Reset all Monitor settings to their defaults."

LeftMouseDownAction=#HideTips#[!ToggleMeterGroup Reset][!ShowMeter ResetButton][!UpdateMeterGroup Reset][!Redraw]
LeftMouseUpAction=[!ShowMeter "DefaultButton"][!HideMeter "DefaultButtonActive"][!Redraw]
MouseLeaveAction=[!ShowMeter "DefaultButton"][!HideMeter "DefaultButtonActive"][!Redraw]

;------------------------- Script Button -------------------------
[ContainerScript]
Meter=Shape
Shape=Rectangle 0,0,#ButtonBottomW#,#ButtonBottomH#,#BoxValueMdR# | Fill Color 150,150,150,255
X=(300 * #SettingsScale#)r
Y=0r

[ScriptButton]
Meter=String
Container=ContainerScript
FontColor=#HighlightText#
FontEffectColor=0,0,0
FontSize=#FontSizeTitle#
StringAlign=CENTERCENTER
StringEffect=BORDER
SolidColor=#Highlight#
X=(#ButtonBottomW# / 2)r
Y=#Spacing15#r
W=#ButtonBottomW#
H=#ButtonBottomH#
Text="Set Variables"
AntiAlias=1
DynamicVariables=1
MouseOverAction=[!ShowMeter ScriptButtonActive][!HideMeter ScriptButton][!Redraw]

[ScriptButtonActive]
Meter=String
Group=Tips
Container=ContainerScript
FontColor=#HighlightText#
FontEffectColor=0,0,0
FontSize=#FontSizeButton#
StringAlign=CENTERCENTER
StringStyle=BOLD
StringEffect=BORDER
SolidColor=#Highlight#
X=r
Y=r
W=#ButtonBottomW#
H=(33 * #SettingsScale#)
Text="Set Variables"
AntiAlias=1
DynamicVariables=1
Hidden=1
ToolTipType=1
ToolTipText="Finds your CPU, GPU, RAM and network adapters again.#CRLF#Use it if a device is missing or you moved or renamed the skin folder."
LeftMouseUpAction=[!CommandMeasure HardwareScript "Run"][!EnableMeasure "MeasureCountdown"][!ShowMeterGroup LoadingAnimation][!Redraw]
;[!Delay 6000][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]
MouseLeaveAction=[!ShowMeter ScriptButton][!HideMeter ScriptButtonActive][!Redraw]

;=================================================================
;------------------------- Reset Window --------------------------
;=================================================================
[ContainerResetBG]
Meter=Shape
Group=Reset
Shape=Rectangle 0,1,#BGW#,#BGH#,(25 * #SettingsScale#) | FillColor 0,0,0,255
X=0
Y=0
Hidden=1

[ResetBG]
Meter=Image
Group=Reset
ImageName=#@#\Settings\Images\ResetBG.png
W=(500 * #SettingsScale#)
H=(215 * #SettingsScale#)
X=((#BGW#-(500 * #SettingsScale#)) / 2)
Y=((#BGH#-(215 * #SettingsScale#)) / 2)
Hidden=1

[InstructionReset] ;Instruction Text
Meter=String
Group=Reset
StringAlign=CENTER
StringStyle=BOLD
StringEffect=BORDER
StringEffectColor=255,0,0,255
StringCase=UPPER
FontFace=#FontFace#
FontColor=#fff
FontSize=(11 * #SettingsScale#)
X=((#BGW#-[ResetBG:W]) / 2)
Y=(80 * #SettingsScale#)r
Text="You are about to reset the Monitor to its default settings.#CRLF#TO ACCEPT CLICK RESET."
AntiAlias=1
Hidden=1

;------------------------- Reset Button --------------------------
[ContainerResetButton]
Meter=Shape
Group=Reset
Shape=Rectangle 0,0,#ButtonBottomW#,(#ButtonBottomH# * 2),#BoxValueMdR# | StrokeWidth 0 | FillColor 204,0,0
X=(((#BGW# - #ButtonBottomW#) / 2))
Y=(60 * #SettingsScale#)r
Hidden=1

[ResetButton]
Meter=String
Container=ContainerResetButton
FontColor=255,255,255
FontSize=(24 * #SettingsScale#)
StringAlign=CENTERCENTER
StringEffect=BORDER
StringEffectColor=0,0,0,255
SolidColor=204,0,0
X=(#ButtonBottomW# / 2)r
Y=(#Spacing15# * 2)r
W=#ButtonBottomW#
H=(#ButtonBottomH# * 2)
Text="Reset"
AntiAlias=1
MouseOverAction=[!ShowMeter ResetButtonActive][!HideMeter ResetButton][!Redraw]
Hidden=1

[ResetButtonActive]
Meter=String
Container=ContainerResetButton
FontColor=255,255,255
FontSize=(30 * #SettingsScale#)
StringAlign=CENTERCENTER
StringEffect=BORDER
StringEffectColor=0,0,0,255
StringStyle=BOLD
SolidColor=204,0,0
X=r
Y=#ButtonBottomH#
W=#ButtonBottomW#
H=(#ButtonBottomH# * 2)
Text="Reset"
AntiAlias=1
Hidden=1
LeftMouseDownAction=[!CommandMeasure Defaults "Execute 1"]
LeftMouseUpAction=#ShowTips#[!HideMeterGroup Reset][!UpdateMeterGroup Reset][!Redraw]
MouseLeaveAction=[!ShowMeter ResetButton][!HideMeter ResetButtonActive][!Redraw]

[Defaults]
@includeDefaults=#SKINSPATH##ROOTCONFIG#\Settings\Defaults\Default.inc

;------------------------- Close Button --------------------------
[ContainerResetClose]
Meter=Shape
Group=Reset
Shape=Rectangle 0,0,#ButtonCloseSize#,#ButtonCloseSize#,#ButtonCloseR# | StrokeWidth 0 | FillColor 204,0,0
X=(615 * #SettingsScale#)
Y=(280 * #SettingsScale#)
Hidden=1

[CloseButtonReset]
Meter=String
Container=ContainerResetClose
StringAlign=Centercenter
FontColor=#fff
FontSize=#FontSizeText#
X=#Spacing10#r
Y=#Spacing10#r
W=#ButtonCloseSize#
H=#ButtonCloseSize#
Text="X"
SolidColor=204,0,0
AntiAlias=1
MouseOverAction=[!ShowMeter CloseButtonResetActive][!HideMeter CloseButtonReset][!Redraw]

[CloseButtonResetActive]
Meter=String
Group=Tips
Container=ContainerResetClose
StringAlign=CenterTop
FontColor=255,255,255
FontSize=#FontSizeButton#
StringStyle=BOLD
StringAlign=CENTERCENTER
X=0r
Y=#Spacing-10#r
W=#ButtonCloseSize#
H=#ButtonCloseSize#
Text="X"
SolidColor=204,0,0
AntiAlias=1
Hidden=1
ToolTipText="Close"
LeftMouseUpAction=#ShowTips#[!HideMeterGroup Reset][!UpdateMeterGroup Reset][!Redraw]
MouseLeaveAction=[!ShowMeter CloseButtonReset][!HideMeter CloseButtonResetActive][!Redraw]

;=================================================================
;------------------------ Loading Window -------------------------
;=================================================================
[MeasureCountdown]
Measure=Loop
StartValue=9
EndValue=360
Increment=9
LoopCount=1
DynamicVariables=1
Disabled=1
;UpdateRate=25

[MeasureVisibility]
Measure=Calc
Formula=MeasureCountdown
IfEqualValue=360
IfEqualAction=[!HideMeterGroup LoadingAnimation][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"][!Refresh]
DynamicVariables=1

[ContainerLoadingBG]
Meter=Shape
Group=LoadingAnimation
Shape=Rectangle 0,1,#BGW#,#BGH#,(25 * #SettingsScale#) | FillColor 0,0,0,255
X=0
Y=0
DynamicVariables=1
Hidden=1

[LoadingBG]
Meter=Image
Group=LoadingAnimation
Container=ContainerLoadingBG
H=#BGH#
W=#BGW#
SolidColor=0,0,0,250
X=0r
Y=0r

[MeterRoundline]
Meter=Roundline
Container=ContainerLoadingBG
X=0
Y=0
W=#BGW#
H=#BGH#
LineColor=196,218,135,255
Solid=1
LineStart=15
LineLength=30
StartAngle=(Rad(0))
RotationAngle=(Rad([MeasureCountdown]))
AntiAlias=1
DynamicVariables=1

;=================================================================
;------------------- GPU Dropdown List (Overlay) -----------------
;=================================================================
[MeasureGPUDropSetup]
Measure=Calc
Formula=#GPUCount#
UpdateDivider=-1
IfCondition=#GPUCount# = 1
IfTrueAction=[!SetOption GPUDropDownBox Shape "Rectangle 0,0,(250 * #SettingsScale#),(60 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0"][!SetOption GPUDropItem2 Group ""][!SetOption GPUDropItem3 Group ""][!SetOption GPUDropItem4 Group ""]
IfCondition2=#GPUCount# = 2
IfTrueAction2=[!SetOption GPUDropDownBox Shape "Rectangle 0,0,(250 * #SettingsScale#),(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0"][!SetOption GPUDropItem3 Group ""][!SetOption GPUDropItem4 Group ""]
IfCondition3=#GPUCount# = 3
IfTrueAction3=[!SetOption GPUDropDownBox Shape "Rectangle 0,0,(250 * #SettingsScale#),(120 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0"][!SetOption GPUDropItem4 Group ""]

[GPUDropDownBox]
Meter=Shape
Group=GPUDrop
X=([GPUSelectionText:X] + (150 * #SettingsScale#))
Y=([GPUSelectionText:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,(250 * #SettingsScale#),(150 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[GPUDropItem0]
Meter=String
MeterStyle=DropDownItemStyle
Group=GPUDrop
X=([GPUDropDownBox:X])
Y=([GPUDropDownBox:Y] + (15 * #SettingsScale#))
Text="Combined (All GPUs)"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables GPUState "0" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "Combined GPUs" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#TotalVRAM#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "GPUDrop"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]
ToolTipType=1
ToolTipText="All GPUs together: average load, total VRAM."

[GPUDropItem1]
Meter=String
MeterStyle=DropDownItemStyle
Group=GPUDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#GPU1Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables GPUState "1" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "#GPU1Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#VRAM1#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "GPUDrop"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]

[GPUDropItem2]
Meter=String
MeterStyle=DropDownItemStyle
Group=GPUDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#GPU2Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables GPUState "2" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "#GPU2Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#VRAM2#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "GPUDrop"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]

[GPUDropItem3]
Meter=String
MeterStyle=DropDownItemStyle
Group=GPUDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#GPU3Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables GPUState "3" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "#GPU3Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#VRAM3#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "GPUDrop"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]

[GPUDropItem4]
Meter=String
MeterStyle=DropDownItemStyle
Group=GPUDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#GPU4Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables GPUState "4" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables GPUSelection "#GPU4Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables VRAMSelection "#VRAM4#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "GPUDrop"][!Refresh][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\FPS Counter"]

;=================================================================
;----------------- Network Dropdown List (Overlay) ---------------
;=================================================================
[MeasureNetDropSetup]
Measure=Calc
Formula=#NetCount#
UpdateDivider=-1
IfCondition=#NetCount# = 1
IfTrueAction=[!SetOption NetDropDownBox Shape "Rectangle 0,0,(250 * #SettingsScale#),(30 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0"][!SetOption NetDropItem2 Group ""][!SetOption NetDropItem3 Group ""][!SetOption NetDropItem4 Group ""][!SetOption NetDropItem5 Group ""][!SetOption NetDropItem6 Group ""]
IfCondition2=#NetCount# = 2
IfTrueAction2=[!SetOption NetDropDownBox Shape "Rectangle 0,0,(250 * #SettingsScale#),(60 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0"][!SetOption NetDropItem3 Group ""][!SetOption NetDropItem4 Group ""][!SetOption NetDropItem5 Group ""][!SetOption NetDropItem6 Group ""]
IfCondition3=#NetCount# = 3
IfTrueAction3=[!SetOption NetDropDownBox Shape "Rectangle 0,0,(250 * #SettingsScale#),(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0"][!SetOption NetDropItem4 Group ""][!SetOption NetDropItem5 Group ""][!SetOption NetDropItem6 Group ""]
IfCondition4=#NetCount# = 4
IfTrueAction4=[!SetOption NetDropDownBox Shape "Rectangle 0,0,(250 * #SettingsScale#),(120 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0"][!SetOption NetDropItem5 Group ""][!SetOption NetDropItem6 Group ""]
IfCondition5=#NetCount# = 5
IfTrueAction5=[!SetOption NetDropDownBox Shape "Rectangle 0,0,(250 * #SettingsScale#),(150 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0"][!SetOption NetDropItem6 Group ""]

[NetDropDownBox]
Meter=Shape
Group=NetDrop
X=([NetworkText:X] + (150 * #SettingsScale#))
Y=([NetworkText:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,(250 * #SettingsScale#),(180 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[NetDropItem1]
Meter=String
MeterStyle=DropDownItemStyle
Group=NetDrop
X=([NetDropDownBox:X])
Y=([NetDropDownBox:Y] + (15 * #SettingsScale#))
Text="#Net1Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables NetState "1" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net1Index#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net1Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net1IP#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net1Conn#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net1DNS#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "NetDrop"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]

[NetDropItem2]
Meter=String
MeterStyle=DropDownItemStyle
Group=NetDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#Net2Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables NetState "2" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net2Index#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net2Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net2IP#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net2Conn#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net2DNS#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "NetDrop"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]

[NetDropItem3]
Meter=String
MeterStyle=DropDownItemStyle
Group=NetDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#Net3Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables NetState "3" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net3Index#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net3Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net3IP#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net3Conn#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net3DNS#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "NetDrop"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]

[NetDropItem4]
Meter=String
MeterStyle=DropDownItemStyle
Group=NetDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#Net4Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables NetState "4" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net4Index#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net4Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net4IP#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net4Conn#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net4DNS#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "NetDrop"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]

[NetDropItem5]
Meter=String
MeterStyle=DropDownItemStyle
Group=NetDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#Net5Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables NetState "5" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net5Index#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net5Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net5IP#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net5Conn#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net5DNS#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "NetDrop"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]

[NetDropItem6]
Meter=String
MeterStyle=DropDownItemStyle
Group=NetDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="#Net6Name#"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
LeftMouseUpAction=[!WriteKeyValue Variables NetState "6" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetInterface "#Net6Index#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterNameSelection "#Net6Name#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterIPSelection "#Net6IP#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterConnSelection "#Net6Conn#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!WriteKeyValue Variables NetAdapterDNSSelection "#Net6DNS#" "#@#\Gauges\Settings\VariablesUser.user.inc"][!HideMeterGroup "NetDrop"][!Refresh][!Refresh "#ROOTCONFIG#\network usage"]

;--------------------- Data Source drop-down list ---------------------
; Kept at the end so the open list draws on top of the rows below it.
[DSDropDownBox]
Meter=Shape
Group=DSDrop
X=([DataSourceText:X] + (150 * #SettingsScale#))
Y=([DataSourceText:Y] + (32 * #SettingsScale#))
Shape=Rectangle 0,0,(250 * #SettingsScale#),(90 * #SettingsScale#) | Fill Color 0,0,0,1 | StrokeWidth 0
Hidden=1
DynamicVariables=1

[DSDropBuiltIn]
Meter=String
MeterStyle=DropDownItemStyle
Group=DSDrop
X=([DSDropDownBox:X])
Y=([DSDropDownBox:Y] + (15 * #SettingsScale#))
Text="Built-in"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
ToolTipType=1
ToolTipTitle=Built-in
ToolTipText="Rainmeter only. No extra apps.#CRLF#No GPU temperature, clock, power, fan or FPS."
LeftMouseUpAction=[!HideMeterGroup "DSDrop"][!WriteKeyValue Variables DataSource "BuiltIn" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]

[DSDropAfterburner]
Meter=String
MeterStyle=DropDownItemStyle
Group=DSDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="Afterburner"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
ToolTipType=1
ToolTipTitle=Afterburner
ToolTipText="MSI Afterburner + RivaTuner (for FPS)#CRLF#and the 64-bit MSIAfterburner plugin."
LeftMouseUpAction=[!HideMeterGroup "DSDrop"][!WriteKeyValue Variables DataSource "Afterburner" "#@#\Gauges\Settings\VariablesUser.user.inc"][!Refresh][!Refresh "#ROOTCONFIG#\cpu usage"][!Refresh "#ROOTCONFIG#\gpu usage"][!Refresh "#ROOTCONFIG#\cpu temp"][!Refresh "#ROOTCONFIG#\gpu temp"][!Refresh "#ROOTCONFIG#\memory Usage"][!Refresh "#ROOTCONFIG#\disk usage"][!Refresh "#ROOTCONFIG#\battery"][!Refresh "#ROOTCONFIG#\network usage"][!Refresh "#ROOTCONFIG#\fps Counter"]

[DSDropHWiNFO]
Meter=String
MeterStyle=DropDownItemStyle
Group=DSDrop
X=0r
Y=(30 * #SettingsScale#)r
Text="HWiNFO"
ClipString=1
AntiAlias=1
Hidden=1
DynamicVariables=1
ToolTipType=1
ToolTipTitle=HWiNFO
ToolTipText="1. In HWiNFO's Sensors window, click Configure Sensors (the gear).#CRLF#2. On the HWiNFO Gadget tab, tick Enable reporting to Gadget.#CRLF#3. Click a reading in the list, then tick Report value in Gadget below the list.#CRLF#    Its Sidebar column changes to Yes. Repeat for each reading named in the ReadMe.#CRLF#4. In HWiNFO's main Settings, tick Show Sensors on Startup, Minimize Sensors#CRLF#    on Startup and Minimize Sensors instead of closing. The gauges are blank#CRLF#    unless the Sensors window is open or minimized.#CRLF#5. Click OK, keep HWiNFO running, then pick HWiNFO here again."
LeftMouseUpAction=[!HideMeterGroup "DSDrop"][!WriteKeyValue Variables DataSource "HWiNFO" "#@#\Gauges\Settings\VariablesUser.user.inc"][!CommandMeasure HWiNFOScript "Run"]
