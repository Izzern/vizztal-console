-- PluginHint.lua
-- Runs the PluginHint line (Settings\PluginHint.inc): shows it when the plugin
-- named in the measure's Plugin option is missing and the suite has its own
-- copy, installs it on click, and reloads the skin once the DLL is in place.
-- If the copy fails or takes too long, the line says how to do it by hand.

local GIVE_UP = 20   -- seconds before the line stops saying "Installing"

function Initialize()
  dofile(SKIN:GetVariable('@') .. 'Scripts\\Plugins.lua')
  name = SELF:GetOption('Plugin')
  started = nil
  local show = name ~= '' and not PluginInstalled(name) and PluginBundled(name)
  SKIN:Bang(show and '!ShowMeter' or '!HideMeter', 'PluginHint')
  SKIN:Bang('!Redraw')
end

local function Say(text)
  SKIN:Bang('!SetOption', 'PluginHint', 'Text', text)
  SKIN:Bang('!UpdateMeter', 'PluginHint')
  SKIN:Bang('!Redraw')
end

local function Failed()
  started = nil
  Say(name .. ' could not be installed. Exit Rainmeter, copy ' .. name ..
    '.dll from @Resources\\Plugins\\64bit to %APPDATA%\\Rainmeter\\Plugins, and start Rainmeter.')
end

-- Clicking the line.
function Install()
  if started then return end
  started = os.time()
  Say('Installing ' .. name .. '...')
  SKIN:Bang('!CommandMeasure', 'PluginInstaller', 'Run')
end

-- PluginInstaller's FinishAction.
function Finished()
  if PluginInstalled(name) then
    started = nil
    SKIN:Bang('!Refresh')
  else
    Failed()
  end
end

function Update()
  if started and os.difftime(os.time(), started) > GIVE_UP then
    if PluginInstalled(name) then Finished() else Failed() end
  end
  return 0
end
