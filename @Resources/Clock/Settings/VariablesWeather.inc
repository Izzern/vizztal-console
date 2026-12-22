;Loads the default settings, then your own changes on top.
;The Settings window saves your changes in VariablesWeather.user.inc, which git ignores,
;so updates never overwrite them. Edit the defaults in VariablesWeather.defaults.inc.

[Variables]
@IncludeDefaults=#@#Clock\Settings\VariablesWeather.defaults.inc
@IncludeUser=#@#Clock\Settings\VariablesWeather.user.inc
