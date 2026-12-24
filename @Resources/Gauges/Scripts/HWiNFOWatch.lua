-- HWiNFOWatch.lua
-- HWiNFO numbers the readings on its Gadget tab, and renumbers them when you
-- turn sensors off or on. This notices a changed list and runs HWiNFO.ps1
-- again, so the gauges keep pointing at the right readings.
--
-- Cheap on purpose: only the CPU, GPU and FPS gauges look, each one every 10
-- seconds and at a different moment. The first to see a change searches and
-- refreshes the rest. PowerShell only runs when the list really changed.
--
-- Runs on Rainmeter 5.0 (LuaJIT).

-- Raise this when HWiNFO.ps1 or the readings it looks for change, so that
-- everyone's saved numbers are looked up again after an update.
local VERSION = 3
local SLOTS = { ['cpu usage'] = 0, ['gpu usage'] = 1, ['cpu temp'] = 2, ['gpu temp'] = 3, ['fps counter'] = 4 }

local MAX_TRIES = 3 -- for each change, so a search that keeps failing stops

local slot, lastTurn, last, tried, tries

local function Text(measure)
  SKIN:Bang('!UpdateMeasure', measure)
  return SKIN:GetMeasure(measure):GetStringValue() or ''
end

local function Read(name)
  SKIN:Bang('!SetOption', 'HWiNFOProbe', 'RegValue', name)
  return Text('HWiNFOProbe')
end

local function Hash(hash, text)
  for i = 1, #text do
    local byte = text:byte(i)
    -- ASCII only, so that HWiNFO.ps1 gets the same number
    if byte < 128 then hash = (hash * 31 + byte) % 2147483647 end
  end
  return hash
end

-- Returns a number that stands for the list, and the index of RivaTuner's
-- framerate (nil if it isn't there). Returns nil if HWiNFO reports nothing.
-- Framerate sensors are left out of the number: they come and go with every game.
local function ReadList()
  local indexes = {}
  for index in ('\n' .. Text('HWiNFOList')):gmatch('\nLabel(%d+)%f[%D]') do
    indexes[#indexes + 1] = tonumber(index)
  end
  if #indexes == 0 then return nil end
  table.sort(indexes)

  local hash, exact, other = VERSION, nil, nil
  for _, index in ipairs(indexes) do
    local sensor, label = Read('Sensor' .. index), Read('Label' .. index)
    local from, lower = sensor:lower(), label:lower()
    if from:find('rtss', 1, true) or from:find('rivatuner', 1, true) then
      if lower == 'framerate' then exact = exact or index
      elseif lower:sub(1, 9) == 'framerate' then other = other or index end
    elseif not (from:find('.exe]', 1, true) or from:find('presentmon', 1, true)) then
      hash = Hash(hash, index .. '|' .. sensor .. '|' .. label .. '\n')
    end
  end
  return string.format('%d', hash), exact or other
end

function Initialize()
  local config = SKIN:GetVariable('CURRENTCONFIG', ''):lower():match('([^\\]+)$')
  slot = SLOTS[config or '']
  lastTurn, last, tried, tries = nil, nil, nil, 0
  if not slot then SKIN:Bang('!DisableMeasure', 'HWiNFOWatch') end
end

function Update()
  if not slot then return 0 end
  -- Turns are 2 seconds long, and each gauge takes one of the five.
  local turn = math.floor(os.time() / 2)
  if turn % 5 ~= slot or turn == lastTurn then return 0 end
  lastTurn = turn

  local list, fps = ReadList()
  local now = list and (list .. '/' .. (fps or ''))
  -- Wait until two looks in a row agree: HWiNFO fills the list bit by bit.
  local settled = now ~= nil and now == last
  last = now
  if not now then tried, tries = nil, 0 end -- HWiNFO stopped reporting: start afresh when it returns
  if not settled or (now == tried and tries >= MAX_TRIES) then return 0 end

  local fpsMoved = fps ~= nil and fps ~= tonumber(SKIN:GetVariable('HWiFPSRTSS', '-1'))
  if list ~= SKIN:GetVariable('HWiList', '') or fpsMoved then
    if now ~= tried then tried, tries = now, 0 end
    tries = tries + 1
    SKIN:Bang('!SetVariable', 'HWiListNow', list)
    SKIN:Bang('!UpdateMeasure', 'HWiNFOAutoSearch')
    SKIN:Bang('!CommandMeasure', 'HWiNFOAutoSearch', 'Run')
    return 1
  end
  return 0
end
