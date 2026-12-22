;Layout of the Sound Deck, worked out from Scale and SliderLength.
;Everything is in pixels after scaling.

[Variables]
;Background, slider track and divider colors for Dark or Light mode
@IncludeMode=#@#Sound Deck\Settings\Mode#SDMode#.inc
;Background alpha (0-255), worked out from BGAlpha by the script
BGAlphaByte=210

Pad=(10 * #Scale#)
HeadH=(26 * #Scale#)
RowH=(34 * #Scale#)
DivH=(9 * #Scale#)
IconSz=(20 * #Scale#)
Gap=(8 * #Scale#)
SliderW=(#SliderLength# * #Scale#)
TrackH=(6 * #Scale#)
LevelH=(2 * #Scale#)
KnobR=(7 * #Scale#)
ValueW=(38 * #Scale#)
Corner=(10 * #Scale#)

ColIcon=#Pad#
ColSlider=(#Pad# + #IconSz# + #Gap#)
ColValue=(#ColSlider# + #SliderW# + #Gap#)
SkinW=(#ColValue# + #ValueW# + #Pad#)

;Settings gear at the top left
GearSz=(14 * #Scale#)
NameX=(#Pad# + #GearSz# + 6 * #Scale#)

;Device button at the top right: device icon and a small arrow
DevBtnW=(40 * #Scale#)
DevIconSz=(18 * #Scale#)
ArrowSz=(12 * #Scale#)
DevBtnX=(#SkinW# - #Pad# - #DevBtnW#)

;Device dropdown, under the button
ItemH=(26 * #Scale#)
DropX=#Pad#
DropY=(#Pad# + #HeadH#)
DropW=(#SkinW# - #Pad# * 2)
DropH=(#ItemH# + 8 * #Scale#)

;Top of the master row, and of the first app row
MasterY=(#Pad# + #HeadH#)
AppsY=(#Pad# + #HeadH# + #RowH# + #DivH#)
TrackY=((#RowH# - #TrackH#) / 2)
LevelY=(#TrackY# + #TrackH# + (3 * #Scale#))
;Room the knob can travel in
KnobRun=(#SliderW# - (2 * #KnobR#))

;Icons (white, tinted with TextColor or AccentColor)
IconVolume=#@#Sound Deck\Icons\volume.png
IconMute=#@#Sound Deck\Icons\mute.png
IconApp=#@#Sound Deck\Icons\app.png
IconSpeakers=#@#Sound Deck\Icons\speakers.png
IconHeadphones=#@#Sound Deck\Icons\headphones.png
IconArrow=#@#Sound Deck\Icons\chevron.png
IconGear=#@#Settings\Images\Gears.png

;Height of the skin. The script sets it to fit the apps that are playing.
BGH=(#AppsY# - #DivH# + #Pad#)

;Colors of each row's bar and knob. The script swaps them when a row is muted.
Fill0=#AccentColor#
Knob0=#AccentColor#
Fill1=#AccentColor#
Knob1=#AccentColor#
Fill2=#AccentColor#
Knob2=#AccentColor#
Fill3=#AccentColor#
Knob3=#AccentColor#
Fill4=#AccentColor#
Knob4=#AccentColor#
Fill5=#AccentColor#
Knob5=#AccentColor#
Fill6=#AccentColor#
Knob6=#AccentColor#
Fill7=#AccentColor#
Knob7=#AccentColor#
Fill8=#AccentColor#
Knob8=#AccentColor#
