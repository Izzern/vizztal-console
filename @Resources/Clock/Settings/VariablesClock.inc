;Loads the default settings, then your own changes on top.
;The Settings window saves your changes in VariablesClock.user.inc, which git ignores,
;so updates never overwrite them. Edit the defaults in VariablesClock.defaults.inc.

[Variables]
@IncludeDefaults=#@#Clock\Settings\VariablesClock.defaults.inc
@IncludeUser=#@#Clock\Settings\VariablesClock.user.inc
