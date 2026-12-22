;Loads the default settings, then your own changes on top.
;The Settings window saves your changes in SettingsVariables.user.inc, which git ignores,
;so updates never overwrite them. Edit the defaults in SettingsVariables.defaults.inc.

[Variables]
@IncludeDefaults=#@#Settings\SettingsVariables.defaults.inc
@IncludeUser=#@#Settings\SettingsVariables.user.inc
