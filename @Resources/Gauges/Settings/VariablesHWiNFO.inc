;Loads the default settings, then your own changes on top.
;The Settings window saves your changes in VariablesHWiNFO.user.inc, which git ignores,
;so updates never overwrite them. Edit the defaults in VariablesHWiNFO.defaults.inc.

[Variables]
@IncludeDefaults=#@#Gauges\Settings\VariablesHWiNFO.defaults.inc
@IncludeUser=#@#Gauges\Settings\VariablesHWiNFO.user.inc
