-- EnsureUserFiles.lua
-- Your own settings are saved in *.user.inc files, which git ignores so a
-- pull never trips over them. They don't exist on a fresh copy, and
-- Rainmeter's !WriteKeyValue won't create a missing file, so this makes
-- each one (empty) the first time a skin loads, then refreshes that skin
-- once. It only refreshes when it actually made a file that now exists,
-- so it can never start a refresh loop.
--
-- Runs on Rainmeter 4.x (Lua 5.1) and Rainmeter 5.0 (LuaJIT).

local USER_FILES = {
  'Settings\\Selection.user.inc',
  'Settings\\SettingsVariables.user.inc',
  'Gauges\\Settings\\VariablesUser.user.inc',
  'Gauges\\Settings\\VariablesHardware.user.inc',
  'Gauges\\Settings\\VariablesHWiNFO.user.inc',
  'Gauges\\Styles\\DefaultStyle.user.inc',
  'Clock\\Settings\\VariablesUser.user.inc',
  'Clock\\Settings\\VariablesClock.user.inc',
  'Clock\\Settings\\VariablesWeather.user.inc',
  'Visualizer\\Settings\\VariablesUser.user.inc',
  'Sound Deck\\Settings\\VariablesUser.user.inc',
}

local function Exists(path)
  local file = io.open(path, 'r')
  if file then file:close() return true end
  return false
end

function Initialize()
  local resources = SKIN:GetVariable('@')
  local made = false
  for _, rel in ipairs(USER_FILES) do
    local path = resources .. rel
    if not Exists(path) then
      local file = io.open(path, 'w')
      if file then
        file:write('[Variables]\n')
        file:close()
        if Exists(path) then made = true end
      else
        print('EnsureUserFiles.lua: cannot create ' .. path)
      end
    end
  end
  if UpgradeThemeColors(resources) then made = true end
  if UpgradeBandColor(resources) then made = true end
  if UpgradeVisualizerPictures(resources) then made = true end
  if UpgradeVisualizerFill(resources) then made = true end
  if UpgradeClock(resources) then made = true end
  if made then SKIN:Bang('!Refresh') end
end

-- Settings windows from before the shared input colors: give your settings
-- file the light or dark set that matches the mode you already chose, plus
-- the darker accent shade, once. Light mode would otherwise show dark boxes
-- until you pressed Light again.
local INK = {
  ['237,28,36'] = '213,25,32', ['255,144,0'] = '158,89,0', ['236,232,26'] = '113,111,12',
  ['7,190,184'] = '4,121,117', ['0,187,249'] = '0,115,154', ['155,93,229'] = '133,79,196',
  ['241,91,181'] = '173,65,130', ['180,180,180'] = '107,107,107', ['255,255,255'] = '107,107,107',
}

function UpgradeThemeColors(resources)
  if SKIN:GetVariable('InputFill') == nil then return false end
  local path = resources .. 'Settings\\SettingsVariables.user.inc'
  local file = io.open(path, 'r')
  if not file then return false end
  local text = file:read('*a')
  file:close()
  if ('\n' .. text):find('\nInputFill=') then return false end

  local set = {}
  local order = {}
  local function Put(key, value) set[key] = value; table.insert(order, key) end
  local tint = (SKIN:GetVariable('ColorTint') or ''):gsub('%s', '')
  if not ('\n' .. text):find('\nColorTintInk=') then
    Put('ColorTintInk', INK[tint] or '0,115,154')
  end
  if SKIN:GetVariable('Mode') == '0' then
    Put('FontColor', '30,30,30')
    Put('InputFill', '255,255,255,170')
    Put('InputText', '20,20,20')
    Put('InputBorder', '#ColorTintInk#')
    Put('ListRow', '248,248,248,245')
    Put('ListText', '20,20,20')
    Put('LabelEffect', 'NONE')
    Put('BandColor', '#ColorTintInk#,32')
  else
    Put('InputFill', '0,0,0,90')
  end

  -- Keep every other line, drop old values of the keys set here, add the new ones.
  local out = {}
  for line in (text .. '\n'):gmatch('([^\n]*)\n') do
    local key = line:match('^%s*([%w_]+)%s*=')
    if not (key and set[key]) then table.insert(out, line) end
  end
  while #out > 0 and out[#out]:match('^%s*$') do table.remove(out) end
  for _, key in ipairs(order) do table.insert(out, key .. '=' .. set[key]) end

  file = io.open(path, 'w')
  if not file then return false end
  file:write(table.concat(out, '\n') .. '\n')
  file:close()
  return true
end

-- Light mode from before the stronger banded rows: add the light-mode band
-- tint once, so the even rows show without pressing Light again.
function UpgradeBandColor(resources)
  if SKIN:GetVariable('BandColor') == nil then return false end
  if SKIN:GetVariable('Mode') ~= '0' then return false end
  local path = resources .. 'Settings\\SettingsVariables.user.inc'
  local file = io.open(path, 'r')
  if not file then return false end
  local text = file:read('*a')
  file:close()
  if ('\n' .. text):find('\nBandColor=') then return false end
  file = io.open(path, 'a')
  if not file then return false end
  if text ~= '' and not text:find('\n$') then file:write('\n') end
  file:write('BandColor=#ColorTintInk#,32\n')
  file:close()
  return true
end

-- The Visualizer's background pictures moved from Visualizer\Images to
-- Visualizer\Backgrounds, where you can add your own. Point a saved picture
-- at its new place, once.
local MOVED = {
  'bleached-denim.png', 'chrome-music.png', 'fibers.png',
  'radio-volume-gradient.png', 'radio-volume-gradientOG.png',
  'rainbow-volume-gradient.png', 'record-player.png',
}

function UpgradeVisualizerPictures(resources)
  local path = resources .. 'Visualizer\\Settings\\VariablesUser.user.inc'
  local file = io.open(path, 'r')
  if not file then return false end
  local text = file:read('*a')
  file:close()
  local new = text
  for _, name in ipairs(MOVED) do
    local old = 'Visualizer\\Images\\' .. name
    local s, e = new:lower():find(old:lower(), 1, true)
    while s do
      new = new:sub(1, s - 1) .. 'Visualizer\\Backgrounds\\' .. name .. new:sub(e + 1)
      s, e = new:lower():find(old:lower(), 1, true)
    end
  end
  if new == text then return false end
  file = io.open(path, 'w')
  if not file then return false end
  file:write(new)
  file:close()
  return true
end

-- The Visualizer's one "background style" (BGType: Image, Gradient or Color)
-- became two settings: Fill (FillType: how the visualizer is colored) and
-- Background (BGType: None, Color or Image, what sits behind it). Turn the
-- old setting into the pair that looks the same, once. The style and the fill
-- picture are saved too if they weren't, because their defaults have changed.
--
-- VisualizerFormat=2 marks a file that needs no upgrade. A file with no
-- settings yet (a fresh install, or after Restore Default Settings) only gets
-- the mark, so the shipped defaults apply.
local FILL_FROM = {
  Spectrum = { Image = 'Picture', Gradient = 'Gradient', Color = 'Solid' },
  Peaks = { Image = 'Picture', Gradient = 'Gradient', Color = 'Solid' },
  Spectrogram = { Image = 'Classic', Gradient = 'Classic', Color = 'Solid' },
  Wave = { Image = 'Solid', Gradient = 'Solid', Color = 'Solid' },
}

function UpgradeVisualizerFill(resources)
  local path = resources .. 'Visualizer\\Settings\\VariablesUser.user.inc'
  local file = io.open(path, 'r')
  if not file then return false end
  local text = file:read('*a')
  file:close()
  local function Value(key)
    return ('\n' .. text):match('\n%s*' .. key .. '%s*=%s*([^\r\n]-)%s*\r?\n')
      or ('\n' .. text):match('\n%s*' .. key .. '%s*=%s*([^\r\n]-)%s*$')
  end
  if Value('FillType') or Value('VisualizerFormat') then return false end
  local fresh = not ('\n' .. text):find('\n%s*[%w_]+%s*=')

  local selection = Value('Selection') or 'Spectrogram'
  local old = Value('BGType') or 'Image'
  local fill = (FILL_FROM[selection] or FILL_FROM.Spectrogram)[old] or 'Classic'
  local bg = old
  if old == 'Gradient' then bg = 'None' end
  if (selection == 'Spectrum' or selection == 'Peaks') then bg = 'None' end

  -- Keep every other line, drop the old BGType, add the new pair.
  local out = {}
  for line in (text .. '\n'):gmatch('([^\n]*)\n') do
    local key = line:match('^%s*([%w_]+)%s*=')
    if key ~= 'BGType' then table.insert(out, line) end
  end
  while #out > 0 and out[#out]:match('^%s*$') do table.remove(out) end
  if not fresh then
    if not Value('Selection') then table.insert(out, 'Selection=' .. selection) end
    if not Value('FillImage') then table.insert(out, 'FillImage=#BGImage#') end
    table.insert(out, 'FillType=' .. fill)
    table.insert(out, 'BGType=' .. bg)
  end
  table.insert(out, 'VisualizerFormat=2')

  file = io.open(path, 'w')
  if not file then return false end
  file:write(table.concat(out, '\n') .. '\n')
  file:close()
  return true
end

-- Clock, once:
--  * The two Chronometer layouts became one, Analog (drawn hands you can color).
--  * Text colors became R,G,B with the transparency set apart (TextAlpha), so
--    a saved R,G,B,A text color loses its fourth number.
--  * The TR LCD font was never included, so a Clock set to it uses DSEG.
local CLOCK_COLORS = {
  FontColorTime = true, FontColorSeconds = true, FontColorDate = true,
  FontEffectColorTime = true, FontEffectColorSeconds = true, FontEffectColorDate = true,
}

local function Rewrite(path, change)
  local file = io.open(path, 'r')
  if not file then return false end
  local text = file:read('*a')
  file:close()
  local out, changed = {}, false
  for line in (text .. '\n'):gmatch('([^\n]*)\n') do
    local new = change(line)
    if new ~= line then changed = true end
    table.insert(out, new)
  end
  if not changed then return false end
  while #out > 0 and out[#out]:match('^%s*$') do table.remove(out) end
  file = io.open(path, 'w')
  if not file then return false end
  file:write(table.concat(out, '\n') .. '\n')
  file:close()
  return true
end

function UpgradeClock(resources)
  local a = Rewrite(resources .. 'Clock\\Settings\\VariablesUser.user.inc', function(line)
    local value = line:match('^%s*ClockLayout%s*=%s*(%S+)')
    if value == 'Chronometer' or value == 'Chronometer02' then return 'ClockLayout=Analog' end
    return line
  end)
  local b = Rewrite(resources .. 'Clock\\Settings\\VariablesClock.user.inc', function(line)
    local key, r, g, bl = line:match('^%s*([%w_]+)%s*=%s*(%d+)%s*,%s*(%d+)%s*,%s*(%d+)%s*,%s*%d+%s*$')
    if key and CLOCK_COLORS[key] then return key .. '=' .. r .. ',' .. g .. ',' .. bl end
    local font, value = line:match('^%s*(Font%a+)%s*=%s*(.-)%s*$')
    if font and font:find('^FontFace') and value == 'TR LCD' then return font .. '=DSEG7 Classic' end
    if font and font:find('^FontKey') and value == 'TRLCD' then return font .. '=DSEG' end
    return line
  end)
  return a or b
end
