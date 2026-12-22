-- BGPicker.lua
-- The Picture row in Settings > Visualizer > Style.
--   Step(-1) / Step(1)  the previous / next picture in the Backgrounds folder
--   Browse()            a Windows file picker, for a picture from anywhere
-- It saves the choice to the Visualizer's settings, updates the preview and
-- name, and refreshes the Visualizer. The background picture is BGImage and
-- the fill picture is FillImage. When both are in use, the Background | Fill
-- switch (Target) picks which one the row edits.
-- It also dims the options on the page that are not in use (the Off group).
-- The folder is listed, and the file picker shown, by two RunCommand measures
-- (RunCommand ships with Rainmeter): BGListCmd and BGBrowseCmd.
--
-- Runs on Rainmeter 4.x (Lua 5.1) and Rainmeter 5.0 (LuaJIT).

local list = {}
local index = 0
local started = false
local target = 'BG'   -- 'BG' or 'Fill': which picture the row edits

local function Trim(s) return (s or ''):match('^%s*(.-)%s*$') end
local function Lower(s) return (s or ''):gsub('/', '\\'):lower() end
local function FileName(path) return (path or ''):match('([^\\/]+)$') or '' end

local function Folder() return SKIN:ReplaceVariables(SKIN:GetVariable('BGFolder') or '') end
local function Key() return target == 'Fill' and 'FillImage' or 'BGImage' end
local function Current() return SKIN:ReplaceVariables(SKIN:GetVariable(Key()) or '') end

-- Sets Key=Value in the Visualizer's own settings file, keeping every other line.
local function Save(key, value)
  local path = SKIN:ReplaceVariables('#@#') .. 'Visualizer\\Settings\\VariablesUser.user.inc'
  local text = ''
  local file = io.open(path, 'r')
  if file then text = file:read('*a'); file:close() end
  local out, found = {}, false
  for raw in (text .. '\n'):gmatch('([^\n]*)\n') do
    local line = raw:gsub('\r$', '')
    if line:match('^%s*' .. key .. '%s*=') then
      if not found then table.insert(out, key .. '=' .. value); found = true end
    else
      table.insert(out, line)
    end
  end
  while #out > 0 and out[#out]:match('^%s*$') do table.remove(out) end
  if #out == 0 then table.insert(out, '[Variables]') end
  if not found then table.insert(out, key .. '=' .. value) end
  file = io.open(path, 'w')
  if not file then print('BGPicker.lua: cannot write ' .. path) return false end
  file:write(table.concat(out, '\n') .. '\n')
  file:close()
  return true
end

-- Names longer than MAX_NAME characters keep their start, their end and the
-- extension, with an ellipsis in the middle: a-very-long-pi...ture-name.png
local MAX_NAME = 40
local ELLIPSIS = '\226\128\166'

function ShortName(name)
  local chars = {}
  for c in name:gmatch('[^\128-\191][\128-\191]*') do chars[#chars + 1] = c end
  if #chars <= MAX_NAME then return name end
  local dot = 0
  for i = #chars, 1, -1 do if chars[i] == '.' then dot = i break end end
  local ext = {}
  if dot > 1 and #chars - dot <= 5 then
    for i = dot, #chars do ext[#ext + 1] = chars[i] end
  else
    dot = #chars + 1
  end
  local keep = MAX_NAME - 1 - #ext
  local head = math.ceil(keep / 2)
  local tail = keep - head
  local out = {}
  for i = 1, head do out[#out + 1] = chars[i] end
  out[#out + 1] = ELLIPSIS
  for i = dot - tail, dot - 1 do out[#out + 1] = chars[i] end
  for _, c in ipairs(ext) do out[#out + 1] = c end
  return table.concat(out)
end

local function Show(path)
  SKIN:Bang('!SetOption', 'BGPreview', 'ImageName', path)
  local name = ShortName(FileName(path))
  if name == '' then name = 'No picture' end
  SKIN:Bang('!SetOption', 'BGPictureName', 'Text', name)
  SKIN:Bang('!SetOption', 'BGPictureName', 'ToolTipText', path)
  SKIN:Bang('!UpdateMeter', 'BGPreview')
  SKIN:Bang('!UpdateMeter', 'BGPictureName')
  SKIN:Bang('!Redraw')
end

-- Uses a picture: saves it, shows it, and refreshes the Visualizer.
local function Use(path, saved)
  if not Save(Key(), saved) then return end
  SKIN:Bang('!SetVariable', Key(), path)
  Show(path)
  SKIN:Bang('!Refresh', SKIN:ReplaceVariables('#ROOTCONFIG#\\Visualizer'))
end

function Initialize()
  list, index, started = {}, 0, false
end

-- Dims (shows the wash over) each option that the current Fill, Background
-- and Visualizer style don't use. The washes take clicks and say why.
local function Dim(meter, off)
  SKIN:Bang(off and '!ShowMeter' or '!HideMeter', meter)
end

-- Marks the picked side of the Background | Fill switch with the accent color.
function Highlight()
  local on = (SKIN:GetVariable('ColorTint') or '0,187,249') .. ',120'
  local off = SKIN:GetVariable('InputFill') or '0,0,0,90'
  local border = SKIN:GetVariable('InputBorder') or '255,255,255'
  for _, side in ipairs({ 'BG', 'Fill' }) do
    local meter = 'PicTarget' .. side
    local w = (side == 'BG') and 84 or 50
    SKIN:Bang('!SetOption', meter, 'Shape', SKIN:ReplaceVariables('Rectangle 0,0,(' .. w .. ' * #SettingsScale#),#BoxValueLgH#,#BoxValueMdR# | Fill Color ' ..
      ((target == side) and on or off) .. ' | Stroke Color ' .. border))
    SKIN:Bang('!UpdateMeter', meter)
  end
end

-- The Background | Fill switch.
function Target(side)
  target = (side == 'Fill') and 'Fill' or 'BG'
  Highlight()
  Show(Current())
  index = 0
  local current = Lower(FileName(Current()))
  for i, n in ipairs(list) do if Lower(n) == current then index = i end end
end

function ApplyStates()
  local fill = SKIN:GetVariable('FillType') or 'Classic'
  local bg = SKIN:GetVariable('BGType') or 'Image'
  local style = SKIN:GetVariable('Selection') or 'Spectrogram'
  local bars = (style == 'Spectrum' or style == 'Peaks')
  local bgPic = (bg == 'Image')
  local fillPic = (fill == 'Picture' and bars)
  Dim('OffPicture', not (bgPic or fillPic))
  -- Which picture the row edits: the one in use, or your pick when both are.
  if fillPic and not bgPic then target = 'Fill' elseif bgPic and not fillPic then target = 'BG' end
  SKIN:Bang(bgPic and fillPic and '!ShowMeterGroup' or '!HideMeterGroup', 'PicSwitch')
  Highlight()
  -- The Picture fill only works for Spectrum and Peaks.
  if bars then
    SKIN:Bang('!SetOption', 'FillDropPicture', 'FontColor', SKIN:ReplaceVariables(SKIN:GetVariable('ListText') or '255,255,255'))
  else
    SKIN:Bang('!SetOption', 'FillDropPicture', 'FontColor', (SKIN:ReplaceVariables(SKIN:GetVariable('ListText') or '255,255,255')) .. ',90')
    SKIN:Bang('!SetOption', 'FillDropPicture', 'LeftMouseUpAction', '[!HideMeterGroup "FillDrop"][!UpdateMeter *][!Redraw]')
    SKIN:Bang('!SetOption', 'FillDropPicture', 'ToolTipText', 'The Picture fill is for Spectrum and Peaks only.')
  end
  Dim('OffOpacity', bg ~= 'Color' and bg ~= 'Image')
  Dim('OffSolidColor', bg ~= 'Color')
  Dim('OffFill', style == 'Wave')
  local gradient = (fill == 'Gradient' and style ~= 'Wave')
  Dim('OffGradientTop', not gradient)
  Dim('OffGradientMiddle', not gradient)
  Dim('OffGradientBottom', not gradient)
  Dim('OffPeakLine', style ~= 'Peaks')
  Dim('OffReflection', not bars)
  SKIN:Bang('!UpdateMeterGroup', 'Off')
  SKIN:Bang('!Redraw')
end

function Update()
  if not started then
    started = true
    ApplyStates()
    Show(Current())
    SKIN:Bang('!CommandMeasure', 'BGListCmd', 'Run')
  end
  return #list
end

-- BGListCmd finished: one file name per line.
function SetList()
  list, index = {}, 0
  local measure = SKIN:GetMeasure('BGListCmd')
  local output = measure and measure:GetStringValue() or ''
  local current = Lower(FileName(Current()))
  local inFolder = Lower(Current()):sub(1, #Folder()) == Lower(Folder())
  for raw in (output .. '\n'):gmatch('([^\n]*)\n') do
    local line = Trim(raw)
    if line ~= '' then
      table.insert(list, line)
      if inFolder and Lower(line) == current then index = #list end
    end
  end
end

function Step(direction)
  if #list == 0 then return end
  index = index + direction
  if index < 1 then index = #list elseif index > #list then index = 1 end
  local name = list[index]
  Use(Folder() .. name, '#@#Visualizer\\Backgrounds\\' .. name)
end

-- BGBrowseCmd finished: the chosen file, or nothing if you cancelled.
function Browsed()
  local measure = SKIN:GetMeasure('BGBrowseCmd')
  local path = Trim(measure and measure:GetStringValue() or '')
  if path == '' then return end
  local folder = Folder()
  if Lower(path):sub(1, #folder) == Lower(folder) then
    local name = path:sub(#folder + 1)
    Use(path, '#@#Visualizer\\Backgrounds\\' .. name)
    for i, n in ipairs(list) do if Lower(n) == Lower(name) then index = i end end
  else
    Use(path, path)
  end
end
