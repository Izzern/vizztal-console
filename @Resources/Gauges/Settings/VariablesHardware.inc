;Loads the default settings, then your own changes on top.
;The Settings window saves your changes in VariablesHardware.user.inc, which git ignores,
;so updates never overwrite them. Edit the defaults in VariablesHardware.defaults.inc.

[Variables]
@IncludeDefaults=#@#Gauges\Settings\VariablesHardware.defaults.inc
@IncludeUser=#@#Gauges\Settings\VariablesHardware.user.inc
