-- AutoColors.lua
-- Some color settings can be [MeasureColor], which makes a gauge's text
-- follow its level color ("Auto"). Rainmeter fills in [MeasureColor] when
-- it draws an option, so the Settings window can't spot it by reading a
-- meter or a String measure. SKIN:GetVariable returns the setting as it is
-- saved, so this checks it there and switches each box between showing
-- "Auto" with the four-color chip and showing the typed R,G,B value.
--
-- Vars= on the measure lists the settings, separated by |
-- For a setting Name the panel has: Meter<Box>Value (TextEdit), Chip<Name>,
-- ChipAuto<Name>, AutoLabel<Name> and a title <Label>Text; Vars gives
-- Name:Label pairs, e.g. Vars=FontColorPerct:FontColorPerct|FontColorTemp:FontColorTemp
--
-- Runs on Rainmeter 4.x (Lua 5.1) and Rainmeter 5.0 (LuaJIT).

function Initialize()
end

function Update()
  Check()
  return 0
end

function Check()
  local vars = SELF:GetOption('Vars', '')
  for pair in vars:gmatch('[^|]+') do
    local name, label = pair:match('^%s*([%w_]+)%s*:%s*([%w_]+)%s*$')
    if name then
      local value = SKIN:GetVariable(name) or ''
      local box = 'Meter' .. name .. 'Value'
      if value:match('^%s*%[MeasureColor%]%s*$') then
        -- Typing in the box replaces Auto, so start it empty rather than with a color
        SKIN:Bang('!SetOption', box, 'InitialText', '')
        SKIN:Bang('!TextEdit:Reset', box)
        SKIN:Bang('!HideMeter', box)
        SKIN:Bang('!HideMeter', 'Chip' .. name)
        SKIN:Bang('!ShowMeter', 'ChipAuto' .. name)
        SKIN:Bang('!ShowMeter', 'AutoLabel' .. name)
        -- Auto has no single color, so the label uses the window's text color
        SKIN:Bang('!SetOption', label .. 'Text', 'FontColor', SKIN:GetVariable('FontColor') or '255,255,255')
      else
        SKIN:Bang('!HideMeter', 'AutoLabel' .. name)
        SKIN:Bang('!HideMeter', 'ChipAuto' .. name)
        SKIN:Bang('!ShowMeter', 'Chip' .. name)
        SKIN:Bang('!ShowMeter', box)
      end
      SKIN:Bang('!UpdateMeter', label .. 'Text')
    end
  end
  SKIN:Bang('!Redraw')
end
