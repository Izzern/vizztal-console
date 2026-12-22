-- ResetUserFiles.lua
-- Puts one skin's settings back to the shipped defaults by emptying its
-- *.user.inc files (each is left holding just [Variables]). The defaults
-- in the matching *.defaults.inc then apply again.
--
-- Files= on the measure lists the files under @Resources, separated by |
-- Call it with [!CommandMeasure <measure> "Reset()"].
--
-- Runs on Rainmeter 4.x (Lua 5.1) and Rainmeter 5.0 (LuaJIT).

function Initialize()
end

function Reset()
  local resources = SKIN:GetVariable('@')
  local files = SELF:GetOption('Files', '')
  for rel in files:gmatch('[^|]+') do
    rel = rel:match('^%s*(.-)%s*$')
    if rel ~= '' then
      local file = io.open(resources .. rel, 'w')
      if file then
        file:write('[Variables]\n')
        file:close()
      else
        print('ResetUserFiles.lua: cannot write ' .. resources .. rel)
      end
    end
  end
end
