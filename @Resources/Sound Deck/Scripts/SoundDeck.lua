-- SoundDeck.lua
-- Runs the Sound Deck: shows one row for each app that has sound open (up to
-- MaxApps), puts each app's icon on its row, greys out muted rows, runs the
-- output device dropdown, and turns slider clicks and drags into volumes.
-- Dragging uses the Mouse measure built into Rainmeter 5.0.
--
-- App icons come from ExtractIcons.ps1, which saves them as PNG files in
-- @Resources\Sound Deck\Cache. It only runs for apps that have no icon yet.
-- The device list and switching come from AudioDevices.ps1.
--
-- Runs on Rainmeter 4.x (Lua 5.1) and Rainmeter 5.0 (LuaJIT).

local ROWS = 8
local DEVICE_ITEMS = 8
-- The rows, mute colors and device are checked every this many updates
-- (Update=50, so 4 is 0.2 seconds).
local REFRESH_EVERY = 4

-- Device names with any of these words get the headphones icon.
local HEADPHONE_WORDS = {
  'headphone', 'headset', 'earphone', 'earbud', 'buds', 'airpods',
  'hands-free', 'arctis', 'hyperx', 'wh-1000', 'kraken', 'blackshark',
}

local function Number(formula)
  return SKIN:ParseFormula('(' .. SKIN:ReplaceVariables(formula) .. ')') or 0
end

local function Exists(path)
  local file = io.open(path, 'rb')
  if file then file:close() return true end
  return false
end

local function Clamp(v, lo, hi)
  if v < lo then return lo end
  if v > hi then return hi end
  return v
end

local function Quote(text)
  -- A path that ends in \ would escape its closing quote on the command line.
  return '"' .. text:gsub('\\+$', '') .. '"'
end

function Initialize()
  cache = SELF:GetOption('CacheFolder')
  iconScript = SELF:GetOption('IconScript')
  deviceScript = SELF:GetOption('DeviceScript')
  maxApps = Clamp(math.floor(tonumber(SKIN:GetVariable('MaxApps')) or 6), 1, ROWS)

  accent = SKIN:GetVariable('AccentColor')
  textColor = SKIN:GetVariable('TextColor')
  mutedColor = SKIN:GetVariable('MutedColor')
  iconVolume = SKIN:GetVariable('IconVolume')
  iconMute = SKIN:GetVariable('IconMute')
  iconApp = SKIN:GetVariable('IconApp')
  iconSpeakers = SKIN:GetVariable('IconSpeakers')
  iconHeadphones = SKIN:GetVariable('IconHeadphones')

  sliderW = Number('#SliderW#')
  knobR = Number('#KnobR#')
  rowH = Number('#RowH#')
  pad = Number('#Pad#')
  divH = Number('#DivH#')
  appsY = Number('#AppsY#')
  itemH = Number('#ItemH#')
  scale = Number('#Scale#')
  colSlider = Number('#ColSlider#')

  tick = 0
  shown = {}       -- row i is showing
  paths = {}       -- app path last put on row i
  muted = {}       -- row i is muted (0 is the master row)
  requested = {}   -- app names already sent to ExtractIcons.ps1
  waiting = {}     -- app paths that still need an icon
  busy = false     -- ExtractIcons.ps1 is running
  visibleRows = -1
  hint = nil
  device = nil
  devices = {}     -- { id = ..., name = ... } from AudioDevices.ps1
  dropOpen = false
  dragRow = nil

  dofile(SKIN:GetVariable('@') .. 'Scripts\\Plugins.lua')
  pluginFound = PluginInstalled('AppVolume')

  ApplyHiddenApps()
  local alpha = Clamp(tonumber(SKIN:GetVariable('BGAlpha')) or 82, 0, 100)
  SKIN:Bang('!SetVariable', 'BGAlphaByte', tostring(math.floor(alpha * 2.55 + 0.5)))

  -- Fill the device list once, so the dropdown opens with it.
  SKIN:Bang('!CommandMeasure', 'DeviceLister', 'Run')
end

-- HiddenApps is typed in Settings as names separated by commas, like
-- "discord, steam". AppVolume wants "discord.exe;steam.exe" in its
-- ExcludeApp option, which it only reads when the skin loads. So the
-- converted list is saved as HiddenAppsExe and the skin is refreshed once.
-- (AppVolume's own "Update" command can crash Rainmeter, so it isn't used.)
-- It only refreshes when the saved list is different, so it can't loop.
function ApplyHiddenApps()
  local list = {}
  for item in (SKIN:GetVariable('HiddenApps') or ''):gmatch('[^,;]+') do
    -- Keep only characters a program's file name normally has.
    local name = item:gsub('[^%w%.%-_ ]', ''):gsub('^%s+', ''):gsub('%s+$', '')
    if name ~= '' then
      if not name:lower():find('%.exe$') then name = name .. '.exe' end
      list[#list + 1] = name
    end
  end
  local wanted = table.concat(list, ';')
  if wanted == (SKIN:GetVariable('HiddenAppsExe') or '') then return end
  local file = SKIN:GetVariable('@') .. 'Sound Deck\\Settings\\VariablesUser.user.inc'
  if not Exists(file) then return end
  SKIN:Bang('!WriteKeyValue', 'Variables', 'HiddenAppsExe', wanted, file)
  -- Refresh only if the file now holds the new list, so a failed write
  -- can never cause a refresh loop.
  local saved = ''
  local handle = io.open(file, 'r')
  if handle then
    for line in handle:lines() do
      local value = line:match('^%s*HiddenAppsExe%s*=(.*)$')
      if value then saved = value:gsub('%s+$', '') end
    end
    handle:close()
  end
  if saved == wanted then SKIN:Bang('!Refresh') end
end

function Update()
  tick = tick + 1
  if tick >= REFRESH_EVERY then
    tick = 0
    Refresh()
  end
  return visibleRows
end

-- The AppVolume plugin's parent measure, or nil when the plugin is missing.
-- A working parent's text is the output device's name. When AppVolume.dll
-- can't be loaded the measure still exists and its text is "0", so the
-- file itself is looked for (Scripts\Plugins.lua).
local function AppParent()
  if not pluginFound then return nil end
  local parent = SKIN:GetMeasure('AppVolumeParent')
  if parent and (parent:GetStringValue() or '') ~= '' then return parent end
  return nil
end

-- Called on every few updates, and right after a click so the skin answers at once.
function Refresh()
  local parent = AppParent()
  local count = parent and math.floor(parent:GetValue() or 0) or 0
  local visible = Clamp(count, 0, maxApps)

  for i = 1, ROWS do
    local on = i <= visible
    if shown[i] ~= on then
      shown[i] = on
      paths[i] = nil
      muted[i] = nil
      SKIN:Bang(on and '!ShowMeterGroup' or '!HideMeterGroup', 'Row' .. i)
    end
    if on then
      local app = SKIN:GetMeasure('App' .. i)
      local path = app and app:GetStringValue() or ''
      if path ~= paths[i] then
        paths[i] = path
        SetIcon(i, path)
      end
      SetMuted(i, app ~= nil and app:GetValue() < 0)
    end
  end

  local missing = parent == nil
  if visible ~= visibleRows or missing ~= hint then
    visibleRows = visible
    hint = missing
    Layout(visible, missing)
  end

  local master = SKIN:GetMeasure('MeasureMaster')
  SetMuted(0, master:GetValue() < 0)
  SetDevice(master:GetStringValue() or '')
  ExtractWaitingIcons()
end

-- Height of the skin, the line under the master row, and the plugin hint
function Layout(visible, missing)
  local height
  if visible > 0 then
    height = appsY + rowH * visible + pad
  elseif missing then
    height = appsY + rowH + pad
  else
    height = appsY - divH + pad
  end
  SKIN:Bang((visible > 0 or missing) and '!ShowMeter' or '!HideMeter', 'Divider')
  SKIN:Bang(missing and '!ShowMeter' or '!HideMeter', 'AppsHint')
  SKIN:Bang('!SetVariable', 'BGH', tostring(height))
  SKIN:Bang('!UpdateMeter', 'Background')
  SKIN:Bang('!Redraw')
end

local function FileName(path)
  return path:match('([^\\/]+)$') or path
end

function SetIcon(i, path)
  local name = FileName(path)
  local title = name:gsub('%.[eE][xX][eE]$', '')
  if title == '' then title = 'App' end
  local tip = 'Click the icon to mute. Click, drag or scroll the slider to set the volume.'
  for _, meter in ipairs({ 'Icon' .. i, 'Slider' .. i }) do
    SKIN:Bang('!SetOption', meter, 'ToolTipTitle', title)
    SKIN:Bang('!SetOption', meter, 'ToolTipText', tip)
  end

  -- Store apps have their own file name (see ExtractIcons.ps1), so a blank
  -- picture that an older version saved for one is never used.
  local store = path:lower():find('\\windowsapps\\', 1, true)
  local png = cache .. name .. (store and '.store.png' or '.png')
  if name ~= '' and Exists(png) then
    SKIN:Bang('!SetOption', 'Icon' .. i, 'ImageName', png)
    SKIN:Bang('!SetOption', 'Icon' .. i, 'ImageTint', '255,255,255')
  else
    SKIN:Bang('!SetOption', 'Icon' .. i, 'ImageName', iconApp)
    SKIN:Bang('!SetOption', 'Icon' .. i, 'ImageTint', textColor)
    -- Only real program files have an icon to pull out ("System Sound" has none).
    if name ~= '' and path:find(':\\', 1, true) and not requested[name:lower()]
      and not Exists(png .. '.none') then
      waiting[path] = true
    end
  end
  SKIN:Bang('!UpdateMeterGroup', 'Row' .. i)
end

-- Muted rows get grey bars, a faded icon and "Mute" in place of the number.
-- Row 0 is the master row.
function SetMuted(i, isMuted)
  if muted[i] == isMuted then return end
  muted[i] = isMuted
  local color = isMuted and mutedColor or accent
  SKIN:Bang('!SetVariable', 'Fill' .. i, color)
  SKIN:Bang('!SetVariable', 'Knob' .. i, color)
  if i == 0 then
    SKIN:Bang('!SetOption', 'MasterIcon', 'ImageName', isMuted and iconMute or iconVolume)
    SKIN:Bang('!SetOption', 'MasterValue', 'Text', isMuted and 'Mute' or '%1')
    SKIN:Bang('!UpdateMeter', 'MasterIcon')
    SKIN:Bang('!UpdateMeter', 'MasterValue')
    SKIN:Bang('!UpdateMeter', 'MasterSlider')
  else
    SKIN:Bang('!SetOption', 'Icon' .. i, 'ImageAlpha', isMuted and '90' or '255')
    SKIN:Bang('!SetOption', 'Value' .. i, 'Text', isMuted and 'Mute' or '%1')
    SKIN:Bang('!UpdateMeterGroup', 'Row' .. i)
  end
  SKIN:Bang('!Redraw')
end

-- Cuts text to about n characters, ending in "..." when it is longer.
-- Counts UTF-8 characters, not bytes, so accented names aren't cut in half.
function Shorten(text, n)
  local chars = {}
  for ch in text:gmatch('[%z\1-\127\194-\244][\128-\191]*') do chars[#chars + 1] = ch end
  if #chars <= n then return text end
  return (table.concat(chars, '', 1, n - 1):gsub('%s+$', '')) .. '...'
end

function SetDevice(name)
  if name == device then return end
  device = name
  local lower = name:lower()
  local icon = iconSpeakers
  for _, word in ipairs(HEADPHONE_WORDS) do
    if lower:find(word, 1, true) then icon = iconHeadphones break end
  end
  SKIN:Bang('!SetOption', 'DeviceIcon', 'ImageName', icon)
  SKIN:Bang('!SetOption', 'DeviceButton', 'ToolTipTitle', name ~= '' and name or 'Output device')
  SKIN:Bang('!SetOption', 'DeviceName', 'Text', Shorten(name, 20))
  SKIN:Bang('!UpdateMeter', 'DeviceIcon')
  SKIN:Bang('!UpdateMeter', 'DeviceButton')
  SKIN:Bang('!UpdateMeter', 'DeviceName')
  if dropOpen then DrawDevices() end
  SKIN:Bang('!Redraw')
end

------------------------------------------------------------------------
-- Output device dropdown
------------------------------------------------------------------------

function ToggleDevices()
  if dropOpen then CloseDevices() else OpenDevices() end
end

function OpenDevices()
  dropOpen = true
  StopDrag()
  DrawDevices()
  -- Read the list again in case a device was plugged in or out.
  SKIN:Bang('!CommandMeasure', 'DeviceLister', 'Run')
end

function CloseDevices()
  if not dropOpen then return end
  dropOpen = false
  SKIN:Bang('!HideMeterGroup', 'Drop')
  SKIN:Bang('!Redraw')
end

-- AudioDevices.ps1 -List has finished: one line per device, <id>TAB<name>TAB<default>.
function DevicesListed()
  local output = SKIN:GetMeasure('DeviceLister'):GetStringValue() or ''
  local list = {}
  for line in output:gmatch('[^\r\n]+') do
    local id, name = line:match('^([^\t]+)\t([^\t]*)')
    if id then list[#list + 1] = { id = id, name = name ~= '' and name or id } end
  end
  if #list > 0 then devices = list end
  if dropOpen then DrawDevices() end
end

function DrawDevices()
  local count = math.min(#devices, DEVICE_ITEMS)
  local rows = math.max(count, 1)
  SKIN:Bang('!SetVariable', 'DropH', tostring(rows * itemH + 8 * scale))
  for n = 1, DEVICE_ITEMS do
    local meter = 'DropItem' .. n
    local entry = devices[n]
    if n <= count then
      local current = entry.name == device
      SKIN:Bang('!SetOption', meter, 'Text', entry.name)
      SKIN:Bang('!SetOption', meter, 'FontColor', current and accent or textColor)
      SKIN:Bang('!SetOption', meter, 'ToolTipText', current and 'In use' or 'Click to use this device')
      SKIN:Bang('!ShowMeter', meter)
    elseif n == 1 then
      SKIN:Bang('!SetOption', meter, 'Text', 'Looking for devices...')
      SKIN:Bang('!SetOption', meter, 'FontColor', textColor .. ',150')
      SKIN:Bang('!SetOption', meter, 'ToolTipText', '')
      SKIN:Bang('!ShowMeter', meter)
    else
      SKIN:Bang('!HideMeter', meter)
    end
    SKIN:Bang('!SetOption', meter, 'SolidColor', '0,0,0,1')
  end
  SKIN:Bang('!ShowMeter', 'DropBG')
  SKIN:Bang('!UpdateMeterGroup', 'Drop')
  SKIN:Bang('!Redraw')
end

function PickDevice(n)
  local entry = devices[n]
  CloseDevices()
  if not entry or entry.name == device then return end
  local parameter = '-NoProfile -NonInteractive -ExecutionPolicy Bypass -File '
    .. Quote(deviceScript) .. ' -Set ' .. Quote(entry.id)
  SKIN:Bang('!SetOption', 'DeviceSetter', 'Parameter', parameter)
  SKIN:Bang('!UpdateMeasure', 'DeviceSetter')
  SKIN:Bang('!CommandMeasure', 'DeviceSetter', 'Run')
end

------------------------------------------------------------------------
-- Sliders
------------------------------------------------------------------------

-- Sets row i's volume from x, the mouse's distance in pixels from the
-- slider's left edge. Row 0 is the master volume. A muted row is unmuted.
function SetFromMouse(i, x)
  local run = sliderW - 2 * knobR
  if run <= 0 then return end
  local pct = math.floor(Clamp((x - knobR) / run, 0, 1) * 100 + 0.5)
  if i == 0 then
    if muted[0] then SKIN:Bang('!CommandMeasure', 'MeasureMaster', 'ToggleMute') end
    SKIN:Bang('!CommandMeasure', 'MeasureMaster', 'SetVolume ' .. pct)
    SKIN:Bang('!UpdateMeasureGroup', 'Master')
    SKIN:Bang('!UpdateMeter', 'MasterSlider')
    SKIN:Bang('!UpdateMeter', 'MasterValue')
  else
    if muted[i] then SKIN:Bang('!CommandMeasure', 'App' .. i, 'UnMute') end
    SKIN:Bang('!CommandMeasure', 'App' .. i, 'SetVolume ' .. pct)
    SKIN:Bang('!UpdateMeasureGroup', 'App' .. i)
    SKIN:Bang('!UpdateMeterGroup', 'Row' .. i)
  end
  SKIN:Bang('!Redraw')
end

-- Mouse button pressed on a slider: set the volume there, then let the
-- Mouse measure follow the drag until the button is let go, even outside
-- the slider. x is the mouse's distance from the slider's left edge.
function StartDrag(i, x)
  CloseDevices()
  SetFromMouse(i, x)
  if i > 0 then muted[i] = nil end
  dragRow = i
  SKIN:Bang('!CommandMeasure', 'MouseDrag', 'Start')
  Refresh()
end

-- The Mouse measure's drag action: x is from the skin's left edge.
function DragTo(x)
  if dragRow then SetFromMouse(dragRow, x - colSlider) end
end

function StopDrag()
  dragRow = nil
end

------------------------------------------------------------------------
-- App icons
------------------------------------------------------------------------

-- Starts ExtractIcons.ps1 for the apps that have no icon yet.
function ExtractWaitingIcons()
  if busy or next(waiting) == nil then return end
  local list = {}
  for path in pairs(waiting) do
    list[#list + 1] = path
    requested[FileName(path):lower()] = true
  end
  waiting = {}

  local parameter = '-NoProfile -NonInteractive -ExecutionPolicy Bypass -File '
    .. Quote(iconScript) .. ' -Out ' .. Quote(cache) .. ' -Paths ' .. Quote(table.concat(list, '|'))
  busy = true
  SKIN:Bang('!SetOption', 'IconExtractor', 'Parameter', parameter)
  SKIN:Bang('!UpdateMeasure', 'IconExtractor')
  SKIN:Bang('!CommandMeasure', 'IconExtractor', 'Run')
end

-- ExtractIcons.ps1 has finished: put the new icons on their rows.
function IconsDone()
  busy = false
  paths = {}
  Refresh()
end
