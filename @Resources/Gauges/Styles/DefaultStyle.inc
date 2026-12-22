;Loads the default settings, then your own changes on top.
;The Settings window saves your changes in DefaultStyle.user.inc, which git ignores,
;so updates never overwrite them. Edit the defaults in DefaultStyle.defaults.inc.

[Variables]
@IncludeDefaults=#@#Gauges\Styles\DefaultStyle.defaults.inc
@IncludeUser=#@#Gauges\Styles\DefaultStyle.user.inc
