-- DiskDrives.lua
-- The Disk gauge shows one drive at a time from the list in DiskDrives
-- (letters, e.g. "CDE", set in Settings > Monitor > System). DiskDrive is the
-- one shown now. Clicking the gauge calls Next(), which saves the next letter
-- and refreshes the skin. If DiskDrive is not in the list (the list was just
-- changed), the first letter is used instead, with one refresh.
--
-- Runs on Rainmeter 4.x (Lua 5.1) and Rainmeter 5.0 (LuaJIT).

local drives, current, position

local function Save(letter)
  SKIN:Bang('!WriteKeyValue', 'Variables', 'DiskDrive', letter,
    SKIN:GetVariable('@') .. 'Gauges\\Settings\\VariablesUser.user.inc')
  SKIN:Bang('!Refresh')
end

function Initialize()
  drives = {}
  local seen = {}
  for letter in string.upper(SKIN:GetVariable('DiskDrives', 'C')):gmatch('%a') do
    if not seen[letter] then
      seen[letter] = true
      drives[#drives + 1] = letter
    end
  end
  if #drives == 0 then drives[1] = 'C' end

  current = string.upper(SKIN:GetVariable('DiskDrive', drives[1]))
  position = nil
  for i, letter in ipairs(drives) do
    if letter == current then position = i end
  end

  if not position then
    Save(drives[1])
    return
  end

  SKIN:Bang('!SetVariable', 'DiskPosition', tostring(position))
  SKIN:Bang('!SetVariable', 'DiskCount', tostring(#drives))
  if #drives > 1 then
    SKIN:Bang('!SetVariable', 'DiskSwitchHint',
      '\nDrive ' .. position .. ' of ' .. #drives .. ': click the gauge for the next one')
  end
end

function Update()
  return current
end

-- step = 1 for the next drive, -1 for the one before
function Next(step)
  if #drives < 2 or not position then return end
  local i = ((position - 1 + (step or 1)) % #drives) + 1
  Save(drives[i])
end
