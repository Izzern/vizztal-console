-- Plugins.lua
-- Shared helpers for third-party plugins that come with the suite in
-- @Resources\Plugins\64bit. Load it from a skin's script with
--   dofile(SKIN:GetVariable('@') .. 'Scripts\\Plugins.lua')
--
-- A plugin measure whose DLL is missing still exists and reads "0", so
-- PluginInstalled looks for the file itself, in the two folders Rainmeter
-- loads plugins from (see Rainmeter's MeasurePlugin.cpp): the Plugins folder
-- next to Rainmeter.exe, then the one in its settings folder
-- (%APPDATA%\Rainmeter\Plugins on a normal install).

local function FileExists(path)
  local file = io.open(path, 'rb')
  if file then file:close() return true end
  return false
end

-- True when Rainmeter can find <name>.dll.
function PluginInstalled(name)
  local dll = 'Plugins\\' .. name .. '.dll'
  return FileExists(SKIN:GetVariable('PROGRAMPATH') .. dll)
      or FileExists(SKIN:GetVariable('SETTINGSPATH') .. dll)
end

-- True when the suite has its own copy of <name>.dll to install.
function PluginBundled(name)
  return FileExists(SKIN:GetVariable('@') .. 'Plugins\\64bit\\' .. name .. '.dll')
end
