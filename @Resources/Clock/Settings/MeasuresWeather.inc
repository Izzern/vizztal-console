; Clock weather, from Open-Meteo (https://open-meteo.com): free, and needs no key.
; Forecast data by Open-Meteo.com, licensed CC BY 4.0.
;
; One download every 10 minutes. The WebParser measures below each pick one
; value out of the reply, and Scripts\Weather.lua turns them into the Wx...
; variables that the Clock styles show (WxTemp, WxCondition, WxIcon, ...).

[Variables]
@IncludeVariablesWeather=#@#Clock\Settings\VariablesWeather.inc

; Shown until the first download arrives.
WxPlace=#LocationName#
WxTemp=--
WxFeelsLike=--
WxHumidity=--
WxCondition=Loading weather...
WxIcon=Weather\44
WxRainIcon=Weather\drop
WxRainTint=120,170,255,255
WxHumidityIcon=Weather\Humidity
WxHumidityTint=180,200,0,200
WxSmallIconGrey=1
WxWindSpeed=--
WxWindDir=
WxSpeedUnit=
WxPressure=--
WxPressureUnit=
WxVisibility=--
WxVisibilityUnit=
WxUpdated=--
WxTimeZone=
WxSunrise=--
WxSunset=--
WxSunProgress=-1
WxMoonrise=--
WxMoonset=--
WxMoonPhase=
WxMoonLit=--
WxMoonProgress=-1
WxSummary=
WxHigh1=--
WxLow1=--
WxRain1=--
WxDayIcon1=Weather\44
WxDayCondition1=
WxDayName1=
WxHigh2=--
WxLow2=--
WxRain2=--
WxDayIcon2=Weather\44
WxDayCondition2=
WxDayName2=
WxHigh3=--
WxLow3=--
WxRain3=--
WxDayIcon3=Weather\44
WxDayCondition3=
WxDayName3=
WxHigh4=--
WxLow4=--
WxRain4=--
WxDayIcon4=Weather\44
WxDayCondition4=
WxDayName4=

WeatherURL=https://api.open-meteo.com/v1/forecast?latitude=#Latitude#&longitude=#Longitude#&current=temperature_2m,apparent_temperature,relative_humidity_2m,weather_code,is_day,wind_speed_10m,wind_direction_10m,pressure_msl,visibility&daily=weather_code,temperature_2m_max,temperature_2m_min,sunrise,sunset,precipitation_probability_max&forecast_days=4&timezone=auto&timeformat=unixtime

[MeasureWeather]
Measure=WebParser
URL=#WeatherURL#&[#UnitsQuery_[#Units]]
DynamicVariables=1
JsonPointer=1
UpdateRate=600
Flags=Resync | NoCookies
LogSubstringErrors=0
FinishAction=[!CommandMeasure MeasureWeatherScript "Parse()"]

[MeasureWeatherScript]
Measure=Script
ScriptFile=#@#Clock\Scripts\Weather.lua
; The Clock updates every second, so this moves the sun and moon once a minute.
UpdateDivider=60

; ---------------- Right now ----------------

[MeasureWxTemp]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/temperature_2m

[MeasureWxFeelsLike]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/apparent_temperature

[MeasureWxHumidity]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/relative_humidity_2m

[MeasureWxCode]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/weather_code

[MeasureWxIsDay]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/is_day

[MeasureWxWindSpeed]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/wind_speed_10m

[MeasureWxWindDir]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/wind_direction_10m

[MeasureWxPressure]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/pressure_msl

[MeasureWxVisibility]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/visibility

[MeasureWxTime]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/current/time

[MeasureWxUtcOffset]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/utc_offset_seconds

[MeasureWxTimeZone]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/timezone_abbreviation

; ---------------- Today and the next 3 days (each one a list) ----------------

[MeasureWxDays]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/daily/time

[MeasureWxDailyCode]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/daily/weather_code

[MeasureWxDailyHigh]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/daily/temperature_2m_max

[MeasureWxDailyLow]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/daily/temperature_2m_min

[MeasureWxDailyRain]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/daily/precipitation_probability_max

[MeasureWxSunrise]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/daily/sunrise

[MeasureWxSunset]
Measure=WebParser
URL=[MeasureWeather]
JsonPointer=/daily/sunset
