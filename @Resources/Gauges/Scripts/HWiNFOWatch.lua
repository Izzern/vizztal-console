-- HWiNFOWatch.lua
-- Keeps the HWiNFO gauges honest, in two ways.
--
-- 1. The list changed.
-- HWiNFO numbers the readings on its Gadget tab, and renumbers them when you
-- turn sensors off or on. This notices a changed list and runs HWiNFO.ps1
-- again, so the gauges keep pointing at the right readings.
--
-- Cheap on purpose: only the CPU, GPU and FPS gauges look, each one every 10
-- seconds and at a different moment. The first to see a change searches and
-- refreshes the rest. PowerShell only runs when the list really changed.
--
-- 2. The numbers stopped. HWiNFO can leave the last value behind when you disable
-- a sensor, or if it crashes. Sensors are disabled by the heading, so each
-- heading is judged by itself. When none of its readings have moved for about 10
-- seconds, they show "--" until one moves again. If the readings have no number
-- at all, that takes about 4 seconds.
--
-- Runs on Rainmeter 5.0 (LuaJIT).

-- Raise this when HWiNFO.ps1 or the readings it looks for change, so that
-- everyone's saved numbers are looked up again after an update.
local VERSION = 3
local SLOTS = { ['cpu usage'] = 0, ['gpu usage'] = 1, ['cpu temp'] = 2, ['gpu temp'] = 3, ['fps counter'] = 4 }

-- Which readings each gauge depends on
local PART = { ['cpu usage'] = 'CPU', ['cpu temp'] = 'CPU', ['gpu usage'] = 'GPU', ['gpu temp'] = 'GPU' }
-- Looks in a row without a change before the numbers count as frozen. They are 2 seconds apart.
local FROZEN_SOON = 5 -- the usual limit
local FROZEN_LATE = 30 -- until HWiNFO's pace is known, and the most it can ever be
-- Without the outer quotes: Rainmeter only strips those from a skin file, not from a bang
local SHOW_DASHES = '^.+$":"--'
-- The numbers to replace with "--", and the reading behind each. Temperatures do it by themselves at 0.
local SHOWN = { CPULoadShown = 'CPULoad', GPULoadShown = 'GPULoad', VRAMProc = 'GPUVRAM' }
local MAX_TRIES = 3 -- for each change, so a search that keeps failing stops

local slot, part, lastTurn, last, tried, tries
local readings, groups, grouped, lastLook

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

local function Watch(variable, measure, isLively, neverZero)
  local index = tonumber(SKIN:GetVariable(variable, '-1')) or -1
  if index < 0 then return end
  readings[#readings + 1] = {
    name = variable:gsub('^HWi', ''):gsub('%d', ''), index = index, measure = measure,
    isLively = isLively, neverZero = neverZero
  }
end

local function ListReadings()
  readings = {}
  if part == 'CPU' then
    Watch('HWiCPULoad', 'CPUCoreLoadMSIA')
    Watch('HWiCPUClock', 'CPUClockMSIA', true, true)
    Watch('HWiCPUPower', 'CPUPowerMSIA', true, true)
    Watch('HWiCPUTemp', 'CPUCoreTempMSIA', false, true)
  elseif part == 'GPU' then
    local state = tonumber(SKIN:GetVariable('GPUState', '1')) or 1 -- 0 is all GPUs combined
    for gpu = 0, 3 do
      if state == 0 or state == gpu + 1 then
        for _, name in ipairs({ 'Load', 'Clock', 'Power', 'Fan', 'Temp', 'VRAM' }) do
          Watch('HWiGPU' .. gpu .. name, 'GPU' .. gpu .. name .. 'MSIA', name == 'Power', name == 'Power' or name == 'Temp')
        end
      end
    end
  end
end

-- "--" when every group with the reading has stopped, or HWiNFO doesn't report it at all
local function ShowDashes()
  for measure, name in pairs(SHOWN) do
    if name:sub(1, 3) == part then
      local on = true
      for _, group in ipairs(groups) do
        for _, reading in ipairs(group.readings) do
          if reading.name == name and not group.frozen then on = false end
        end
      end
      SKIN:Bang('!SetOption', measure, 'Substitute', on and SHOW_DASHES or '')
    end
  end
end

local function SetFrozen(group, on)
  group.frozen = on
  for _, reading in ipairs(group.readings) do
    SKIN:Bang(on and '!DisableMeasure' or '!EnableMeasure', reading.measure)
  end
  ShowDashes()
end

-- Puts the readings under their HWiNFO headings. While a heading can't be read,
-- because HWiNFO is closed for example, they are all one group.
local function GroupReadings()
  local names, complete = {}, true
  for i, reading in ipairs(readings) do
    names[i] = Read('Sensor' .. reading.index)
    if names[i] == '' or names[i] == '0' then complete = false end
  end
  if groups and not complete then return end

  for _, group in ipairs(groups or {}) do
    if group.frozen then SetFrozen(group, false) end
  end
  groups, grouped = {}, complete
  local byName = {}
  for i, reading in ipairs(readings) do
    local name = complete and names[i] or ''
    local group = byName[name]
    if not group then
      group = { readings = {}, same = 0, empty = 0, frozen = false, lively = false, gaps = {} }
      byName[name] = group
      groups[#groups + 1] = group
    end
    group.readings[#group.readings + 1] = reading
  end
  ShowDashes()
end

-- Going by the last few minutes: the usual number of looks between two changes
-- is HWiNFO's pace. One look more is normal, because HWiNFO and this script
-- don't tick together. A change that came even later means that an update
-- repeated the same numbers. The limit is where a run of repeats would be a one
-- in a hundred thousand chance, so an idle GPU doesn't blink.
local function Limit(gaps)
  if #gaps < 3 then return FROZEN_LATE end
  local sorted, sum, late = {}, 0, 0
  for i, gap in ipairs(gaps) do sorted[i] = gap end
  table.sort(sorted)
  local pace = sorted[math.ceil(#sorted * 0.6)]
  for _, gap in ipairs(gaps) do
    sum = sum + gap
    if gap > pace + 1 then late = late + 1 end
  end
  -- Late takes two repeats in a row, hence the square root
  local repeats = math.sqrt((late + 0.5) / (#gaps + 1))
  local limit = math.floor(sum / #gaps * math.log(1e-5) / math.log(repeats) + 0.5)
  return math.min(math.max(FROZEN_SOON, limit), FROZEN_LATE)
end

-- A live sensor can be steady: an idle GPU can sit at 0% and 35 degrees for
-- minutes. Its power rarely is, because HWiNFO gives that to a thousandth of a
-- watt, and nor is the CPU's clock. So a group only counts as frozen by itself
-- when it has had a reading like that. Otherwise it follows the other groups,
-- once it has been still for a minute.
local function OthersFrozen(group)
  for _, other in ipairs(groups) do
    if other ~= group and not other.frozen then return false end
  end
  return #groups > 1
end

local function CheckGroup(group, slept)
  -- The PC was asleep: give HWiNFO 20 seconds more to come back
  if slept then group.same = -10 end

  local values, digits, nonzero, neverZero = {}, false, false, false
  for i, reading in ipairs(group.readings) do
    -- The gauge has already read these, unless they are switched off because they froze
    values[i] = group.frozen and Read('ValueRaw' .. reading.index)
      or SKIN:GetMeasure(reading.measure):GetStringValue() or ''
    if reading.isLively and values[i]:find('[.,]%d*[1-9]') then group.lively = true end
    if values[i]:find('%d') then digits = true end
    if values[i]:find('[1-9]') then nonzero = true end
    if reading.neverZero then neverZero = true end
  end

  -- Nothing but "-", or nothing at all, which Rainmeter reads as 0. An idle GPU's
  -- load is 0 too, but not its temperature or power.
  if not digits or (neverZero and not nonzero) then
    group.empty = group.empty + 1
    if group.empty >= 2 and not group.frozen then SetFrozen(group, true) end
    group.lastValues, group.same = nil, 0
    return
  end
  group.empty = 0

  values = table.concat(values, '|')
  if values ~= group.lastValues then
    local gaps, gap = group.gaps, group.same + 1
    if group.lastValues and not group.frozen and gap > 0 and gap < FROZEN_LATE then
      gaps[#gaps + 1] = gap
      if #gaps > 300 then table.remove(gaps, 1) end
    end
    group.lastValues, group.same = values, 0
    if group.frozen then SetFrozen(group, false) end
    return
  end

  group.same = group.same + 1
  if group.lively then
    if not group.frozen and group.same >= Limit(group.gaps) then SetFrozen(group, true) end
  else
    local on = group.same >= FROZEN_LATE and OthersFrozen(group)
    if on ~= group.frozen then SetFrozen(group, on) end
  end
end

local function CheckFrozen(turn)
  if not part then return end
  if not grouped then GroupReadings() end
  local slept = lastLook and turn - lastLook > 3
  lastLook = turn
  for _, group in ipairs(groups) do CheckGroup(group, slept) end
end

function Initialize()
  local config = SKIN:GetVariable('CURRENTCONFIG', ''):lower():match('([^\\]+)$')
  slot = SLOTS[config or '']
  lastTurn, last, tried, tries = nil, nil, nil, 0
  groups, grouped, lastLook = nil, false, nil
  part = PART[config or '']
  ListReadings()
  if not slot then SKIN:Bang('!DisableMeasure', 'HWiNFOWatch') end
end

function Update()
  if not slot then return 0 end
  local turn = math.floor(os.time() / 2) -- 2 seconds long
  if turn == lastTurn then return 0 end
  lastTurn = turn

  CheckFrozen(turn)

  -- The list only needs a look every 10 seconds. Each gauge takes one of the five turns.
  if turn % 5 ~= slot then return 0 end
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
