;Loads the default settings, then your own changes on top.
;The Settings window saves your changes in VariablesUser.user.inc, which git ignores,
;so updates never overwrite them. Edit the defaults in VariablesUser.defaults.inc.

[Variables]
@IncludeDefaults=#@#Gauges\Settings\VariablesUser.defaults.inc
@IncludeUser=#@#Gauges\Settings\VariablesUser.user.inc
