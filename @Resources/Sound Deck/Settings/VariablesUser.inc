;Loads the default settings, then your own changes on top.
;Your changes are saved in VariablesUser.user.inc, which git ignores,
;so updates never overwrite them. Edit the defaults in VariablesUser.defaults.inc.

[Variables]
@IncludeDefaults=#@#Sound Deck\Settings\VariablesUser.defaults.inc
@IncludeUser=#@#Sound Deck\Settings\VariablesUser.user.inc
