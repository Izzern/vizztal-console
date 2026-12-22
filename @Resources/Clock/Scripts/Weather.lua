-- Weather.lua
-- Turns the Open-Meteo reply (read by the WebParser measures in MeasuresWeather.inc)
-- into ready-to-show text, and works out the moon on this PC, since Open-Meteo
-- has no moon data. Everything it makes is set as a skin variable whose name
-- starts with "Wx" (WxTemp, WxCondition, WxIcon, ...), used by the Clock styles.

local rad, deg = math.pi / 180, 180 / math.pi
local floor, sin, cos, asin, atan2 = math.floor, math.sin, math.cos, math.asin, math.atan2

-- Open-Meteo weather codes (WMO): condition text, then the picture for day and
-- night in each icon set. "Weather" is Izzern's own set (numbered pictures),
-- "Meteocons" is Bas Milius's set (MIT licence, see @Resources\Licenses).
local CODES = {
	[0]  = { 'Clear', 32, 31, 'clear-day', 'clear-night' },
	[1]  = { 'Mostly Clear', 34, 33, 'partly-cloudy-day', 'partly-cloudy-night' },
	[2]  = { 'Partly Cloudy', 30, 29, 'partly-cloudy-day', 'partly-cloudy-night' },
	[3]  = { 'Cloudy', 26, 26, 'overcast', 'overcast' },
	[45] = { 'Fog', 20, 20, 'fog-day', 'fog-night' },
	[48] = { 'Freezing Fog', 20, 20, 'fog-day', 'fog-night' },
	[51] = { 'Light Drizzle', 9, 9, 'partly-cloudy-day-drizzle', 'partly-cloudy-night-drizzle' },
	[53] = { 'Drizzle', 9, 9, 'drizzle', 'drizzle' },
	[55] = { 'Heavy Drizzle', 9, 9, 'drizzle', 'drizzle' },
	[56] = { 'Light Freezing Drizzle', 8, 8, 'sleet', 'sleet' },
	[57] = { 'Freezing Drizzle', 8, 8, 'sleet', 'sleet' },
	[61] = { 'Light Rain', 12, 12, 'partly-cloudy-day-rain', 'partly-cloudy-night-rain' },
	[63] = { 'Rain', 12, 12, 'rain', 'rain' },
	[65] = { 'Heavy Rain', 40, 40, 'rain', 'rain' },
	[66] = { 'Light Freezing Rain', 10, 10, 'sleet', 'sleet' },
	[67] = { 'Freezing Rain', 10, 10, 'sleet', 'sleet' },
	[71] = { 'Light Snow', 13, 13, 'partly-cloudy-day-snow', 'partly-cloudy-night-snow' },
	[73] = { 'Snow', 16, 16, 'snow', 'snow' },
	[75] = { 'Heavy Snow', 42, 42, 'snow', 'snow' },
	[77] = { 'Snow Grains', 13, 13, 'snow', 'snow' },
	[80] = { 'Scattered Showers', 39, 45, 'partly-cloudy-day-rain', 'partly-cloudy-night-rain' },
	[81] = { 'Showers', 11, 11, 'rain', 'rain' },
	[82] = { 'Heavy Showers', 40, 40, 'rain', 'rain' },
	[85] = { 'Scattered Snow Showers', 41, 46, 'partly-cloudy-day-snow', 'partly-cloudy-night-snow' },
	[86] = { 'Snow Showers', 14, 14, 'snow', 'snow' },
	[95] = { 'Thunderstorms', 4, 4, 'thunderstorms-day-rain', 'thunderstorms-night-rain' },
	[96] = { 'Thunderstorms with Hail', 35, 35, 'hail', 'hail' },
	[99] = { 'Strong Thunderstorms with Hail', 3, 3, 'hail', 'hail' },
}

-- Everything else that differs between the two icon sets.
local SETS = {
	Weather = { folder = 'Weather', day = 2, night = 3, none = '44',
		rain = 'drop', rainTint = '120,170,255,255', humidity = 'Humidity', humidityTint = '180,200,0,200', grey = 1 },
	Meteocons = { folder = 'Meteocons', day = 4, night = 5, none = 'not-available',
		rain = 'raindrop', rainTint = '255,255,255,255', humidity = 'humidity', humidityTint = '255,255,255,255', grey = 0 },
}

-- The icon set picked in Settings > Clock > Weather Icons.
local function iconSet()
	return SETS[SKIN:GetVariable('WeatherIcons', 'Weather')] or SETS.Weather
end

-- 'Weather\32' or 'Meteocons\clear-day', for ImageName=#@#Clock\Icon\#WxIcon#.png
local function icon(set, info, night)
	local name = info and info[night and set.night or set.day] or set.none
	return set.folder .. '\\' .. name
end

local CARDINALS = { 'N', 'NNE', 'NE', 'ENE', 'E', 'ESE', 'SE', 'SSE', 'S', 'SSW', 'SW', 'WSW', 'W', 'WNW', 'NW', 'NNW' }

local PHASES = { 'New Moon', 'Waxing Crescent', 'First Quarter', 'Waxing Gibbous',
	'Full Moon', 'Waning Gibbous', 'Last Quarter', 'Waning Crescent' }

local DAYS_SHOWN = 4 -- today plus the 3 days in the forecast drop-down

-- ------------------------------------------------------------------
-- Small helpers
-- ------------------------------------------------------------------

local function read(name)
	local m = SKIN:GetMeasure(name)
	return m and m:GetStringValue() or ''
end

local function number(name)
	return tonumber(read(name))
end

-- '[3,null,80]' -> { 3, nil, 80 }, keeping each value at its day's index.
local function list(name)
	local t, i = {}, 0
	for v in read(name):gsub('[%[%]%s]', ''):gmatch('[^,]+') do
		i = i + 1
		t[i] = tonumber(v)
	end
	return t
end

local function round(v)
	if not v then return '--' end
	return tostring(floor(v + 0.5))
end

local function set_(name, value)
	SKIN:Bang('!SetVariable', name, tostring(value))
end

-- ------------------------------------------------------------------
-- Moon, from the low-precision formulas of the Astronomical Almanac.
-- Good to a few minutes for rise and set times.
-- ------------------------------------------------------------------

local function julian(unix) return unix / 86400 + 2440587.5 end

local function moonPosition(unix)
	local T = (julian(unix) - 2451545.0) / 36525
	local function s(a, b) return sin((a + b * T) * rad) end
	local function c(a, b) return cos((a + b * T) * rad) end
	local lon = 218.32 + 481267.881 * T
		+ 6.29 * s(135.0, 477198.87) - 1.27 * s(259.3, -413335.36)
		+ 0.66 * s(235.7, 890534.22) + 0.21 * s(269.9, 954397.74)
		- 0.19 * s(357.5, 35999.05) - 0.11 * s(186.5, 966404.03)
	local lat = 5.13 * s(93.3, 483202.02) + 0.28 * s(228.2, 960400.89)
		- 0.28 * s(318.3, 6003.15) - 0.17 * s(217.6, -407332.21)
	local parallax = 0.9508 + 0.0518 * c(135.0, 477198.87) + 0.0095 * c(259.3, -413335.36)
		+ 0.0078 * c(235.7, 890534.22) + 0.0028 * c(269.9, 954397.74)
	local l = cos(lat * rad) * cos(lon * rad)
	local m = 0.9175 * cos(lat * rad) * sin(lon * rad) - 0.3978 * sin(lat * rad)
	local n = 0.3978 * cos(lat * rad) * sin(lon * rad) + 0.9175 * sin(lat * rad)
	return atan2(m, l) * deg, asin(n) * deg, parallax, lon
end

local function sunLongitude(unix)
	local d = julian(unix) - 2451545.0
	local L = 280.460 + 0.9856474 * d
	local g = (357.528 + 0.9856003 * d) * rad
	return L + 1.915 * sin(g) + 0.020 * sin(2 * g)
end

-- Height of the moon's centre above the horizon, in degrees, minus the height
-- at which its upper edge touches the horizon. Above zero means it is up.
local function moonHeight(unix, latitude, longitude)
	local ra, dec, parallax = moonPosition(unix)
	local lst = 280.46061837 + 360.98564736629 * (julian(unix) - 2451545.0) + longitude
	local hourAngle = (lst - ra) * rad
	local altitude = asin(sin(latitude * rad) * sin(dec * rad)
		+ cos(latitude * rad) * cos(dec * rad) * cos(hourAngle)) * deg
	return altitude - (0.7275 * parallax - 0.5667)
end

-- First moonrise and moonset between from and to (unix seconds), or nil.
local function moonEvents(from, to, latitude, longitude)
	local rise, setting
	local step = 600
	local t0, h0 = from, moonHeight(from, latitude, longitude)
	while t0 < to and not (rise and setting) do
		local t1 = t0 + step
		local h1 = moonHeight(t1, latitude, longitude)
		if (h0 <= 0) ~= (h1 <= 0) then
			local t = t0 + step * h0 / (h0 - h1)
			if h1 > 0 then rise = rise or t else setting = setting or t end
		end
		t0, h0 = t1, h1
	end
	return rise, setting
end

-- The last moonrise before now, looking back up to a day.
local function lastMoonrise(now, latitude, longitude)
	local step = 600
	local t1, h1 = now, moonHeight(now, latitude, longitude)
	while t1 > now - 86400 do
		local t0 = t1 - step
		local h0 = moonHeight(t0, latitude, longitude)
		if h0 <= 0 and h1 > 0 then return t0 + step * h0 / (h0 - h1) end
		t1, h1 = t0, h0
	end
	return nil
end

-- ------------------------------------------------------------------
-- Rainmeter
-- ------------------------------------------------------------------

local data -- last good reply, kept so the sun and moon keep moving between downloads

function Initialize()
	data = nil
	local set = iconSet()
	set_('WxIcon', icon(set, nil))
	for i = 1, DAYS_SHOWN do set_('WxDayIcon' .. i, icon(set, nil)) end
	set_('WxRainIcon', set.folder .. '\\' .. set.rain)
	set_('WxRainTint', set.rainTint)
	set_('WxHumidityIcon', set.folder .. '\\' .. set.humidity)
	set_('WxHumidityTint', set.humidityTint)
	set_('WxSmallIconGrey', set.grey)
end

local function timeText(unix, offset)
	if not unix then return '--' end
	local t = unix + offset
	if SKIN:GetVariable('TimeFormat', 'TimeFormat12H') == 'TimeFormat24H' then
		return os.date('!%H:%M', t)
	end
	local text = os.date('!%I:%M %p', t):gsub('^0', '')
	return text:gsub('AM', 'am'):gsub('PM', 'pm')
end

-- How far an object is along its arc: 0 when it rises, 1 when it sets.
-- Returns -1 while it is below the horizon, which the drop-down hides.
local function progress(now, rise, setting)
	if not rise or not setting or setting <= rise then return -1 end
	local p = (now - rise) / (setting - rise)
	if p < 0 or p > 1 then return -1 end
	return p
end

-- Reads a fresh reply. Called by the WebParser's FinishAction.
function Parse()
	local temp = number('MeasureWxTemp')
	if not temp then return end -- download failed: keep showing the last good values

	local imperial = SKIN:GetVariable('Units', 'e') ~= 'm'
	local code = number('MeasureWxCode') or -1
	local isDay = number('MeasureWxIsDay') == 1
	local info = CODES[code]
	local set = iconSet()

	local offset = number('MeasureWxUtcOffset') or 0
	local days = list('MeasureWxDays')
	local codes = list('MeasureWxDailyCode')
	local highs = list('MeasureWxDailyHigh')
	local lows = list('MeasureWxDailyLow')
	local rain = list('MeasureWxDailyRain')
	local sunrises = list('MeasureWxSunrise')
	local sunsets = list('MeasureWxSunset')

	-- The place name comes from the location search. Typed-in coordinates have none.
	local place = SKIN:GetVariable('LocationName', '')
	if place == '' then
		place = SKIN:GetVariable('Latitude', '') .. ', ' .. SKIN:GetVariable('Longitude', '')
	end
	set_('WxPlace', place)

	set_('WxTemp', round(temp))
	set_('WxFeelsLike', round(number('MeasureWxFeelsLike')))
	set_('WxHumidity', round(number('MeasureWxHumidity')))
	set_('WxCondition', info and info[1] or 'Unknown')
	set_('WxIcon', icon(set, info, not isDay))

	local wind = number('MeasureWxWindSpeed')
	local windFrom = number('MeasureWxWindDir')
	set_('WxWindSpeed', round(wind))
	set_('WxWindDir', windFrom and CARDINALS[floor(windFrom / 22.5 + 0.5) % 16 + 1] or '')
	set_('WxSpeedUnit', imperial and 'mph' or 'km/h')

	-- Open-Meteo always sends pressure in hPa (the same as mb).
	local pressure = number('MeasureWxPressure')
	if imperial then
		set_('WxPressure', pressure and string.format('%.2f', pressure * 0.0295300) or '--')
		set_('WxPressureUnit', 'in')
	else
		set_('WxPressure', round(pressure))
		set_('WxPressureUnit', 'mb')
	end

	-- Visibility comes in feet (US units) or metres.
	local visibility = number('MeasureWxVisibility')
	if imperial then
		set_('WxVisibility', visibility and string.format('%.1f', visibility / 5280) or '--')
		set_('WxVisibilityUnit', 'mi')
	else
		set_('WxVisibility', visibility and string.format('%.1f', visibility / 1000) or '--')
		set_('WxVisibilityUnit', 'km')
	end

	set_('WxUpdated', timeText(number('MeasureWxTime'), offset))
	set_('WxTimeZone', read('MeasureWxTimeZone'))

	for i = 1, DAYS_SHOWN do
		local c = CODES[codes[i] or -1]
		set_('WxHigh' .. i, round(highs[i]))
		set_('WxLow' .. i, round(lows[i]))
		set_('WxRain' .. i, round(rain[i]))
		set_('WxDayIcon' .. i, icon(set, c, false))
		set_('WxDayCondition' .. i, c and c[1] or 'Unknown')
		-- Two lines, as the forecast shows it: 'Mon' over '22 Dec'.
		local day = days[i] and days[i] + offset
		set_('WxDayName' .. i, day and (os.date('!%a', day) .. '\n' .. tonumber(os.date('!%d', day)) .. ' ' .. os.date('!%b', day)) or '--')
	end

	-- A short summary of today, in place of the sentence weather.com used to send.
	local today = CODES[codes[1] or -1]
	set_('WxSummary', string.format('%s. High %s[\\x00B0], low %s[\\x00B0]. %s%% chance of precipitation.',
		today and today[1] or 'Unknown', round(highs[1]), round(lows[1]), round(rain[1])))

	data = { offset = offset, sunrises = sunrises, sunsets = sunsets, day = days[1] }
	set_('WxSunrise', timeText(sunrises[1], offset))
	set_('WxSunset', timeText(sunsets[1], offset))

	Update()
	SKIN:Bang('!UpdateMeter', '*')
	SKIN:Bang('!Redraw')
end

-- Runs every minute: moves the sun and moon and refreshes the moon's times.
function Update()
	local latitude = tonumber(SKIN:GetVariable('Latitude')) or 0
	local longitude = tonumber(SKIN:GetVariable('Longitude')) or 0
	local now = os.time()

	-- Moon phase from how far the moon is ahead of the sun.
	local _, _, _, moonLon = moonPosition(now)
	local age = ((moonLon - sunLongitude(now)) % 360) / 360
	set_('WxMoonPhase', PHASES[floor(age * 8 + 0.5) % 8 + 1])
	set_('WxMoonLit', round((1 - cos(age * 2 * math.pi)) / 2 * 100))

	if not data then return 0 end
	local offset = data.offset

	-- Today's moonrise and moonset, in the location's own day.
	local midnight = floor((now + offset) / 86400) * 86400 - offset
	local rise, setting = moonEvents(midnight, midnight + 86400, latitude, longitude)
	set_('WxMoonrise', timeText(rise, offset))
	set_('WxMoonset', timeText(setting, offset))

	-- For the moon's arc, use the rise and set around now, even across midnight.
	local arcRise, arcSet
	if moonHeight(now, latitude, longitude) > 0 then
		arcRise = lastMoonrise(now, latitude, longitude)
		arcSet = select(2, moonEvents(now, now + 86400, latitude, longitude))
	end
	set_('WxMoonProgress', progress(now, arcRise, arcSet))

	local i = 1
	if data.day then i = floor((now + offset - (data.day + offset)) / 86400) + 1 end
	set_('WxSunProgress', progress(now, data.sunrises[i], data.sunsets[i]))

	return 0
end
