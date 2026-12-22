; Shipped weather settings. Don't edit your own choices in here: the Settings
; window and the location search save them in VariablesWeather.user.inc.

[Variables]
; Where the weather is for. Set it with Settings > Clock > Location search.
Latitude=40.7128
Longitude=-74.006
LocationName=New York, New York

; Weather pictures: Weather = Izzern's own icons, Meteocons = the Meteocons set by Bas Milius.
; Pick them in Settings > Clock > Weather Icons.
WeatherIcons=Weather

; e = US units (F, mph, in, mi), m = metric (C, km/h, mb, km).
Units=e

; TimeFormat12H or TimeFormat24H, for sunrise, sunset and the other weather times.
TimeFormat=TimeFormat12H

; What each Units choice asks Open-Meteo for. Metric is Open-Meteo's own default.
UnitsQuery_e=temperature_unit=fahrenheit&wind_speed_unit=mph&precipitation_unit=inch
UnitsQuery_m=temperature_unit=celsius&wind_speed_unit=kmh&precipitation_unit=mm
