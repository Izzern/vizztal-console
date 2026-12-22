-- CreateSpectrum.lua
-- Writes the Spectrum style for the chosen number of bands:
--   Settings\MeasureBands.inc       one child measure per band
--   Styles\Spectrum.inc             the bars
--   Styles\SpectrumReflection.inc   the mirrored bars underneath
--
-- Runs on Rainmeter 4.x (Lua 5.1) and Rainmeter 5.0 (LuaJIT).
--
-- The bar maths are the original skin's: each bar grows up by
-- level x Gain and its base lifts by level x Jump (the "bounce").

local MAX_BANDS = 64

-- Written at the top of Styles\Spectrum.inc. Raise it whenever the layout
-- changes, so files made by an older version are made again.
local LAYOUT_VERSION = '3'
local VERSION_LINE = '; LayoutVersion=' .. LAYOUT_VERSION

local function ReadBands()
  local bands = tonumber(SELF:GetOption('BandsCount', '26')) or 26
  bands = math.floor(bands)
  if bands < 1 then bands = 1 end
  if bands > MAX_BANDS then bands = MAX_BANDS end
  return bands
end

local function FilePath(path)
  return SKIN:MakePathAbsolute(SKIN:ReplaceVariables(path))
end

local function WriteLines(path, lines)
  local file, err = io.open(path, 'w')
  if not file then
    print('CreateSpectrum.lua: cannot write ' .. path .. ': ' .. tostring(err))
    return false
  end
  file:write(table.concat(lines, '\n'), '\n')
  file:close()
  return true
end

-- Top edge (base) of band i, and its height drawn upwards (negative).
local function BarY(i)
  return '((#BarHeight# * #ScaleVis#) - ([MeasureBand' .. i .. '] * #Jump#))'
end

local function BarH(i)
  return '(Neg([MeasureBand' .. i .. '] * #Gain#))'
end

local function MeasureBands(bands)
  local t = {}
  for i = 0, bands - 1 do
    t[#t + 1] = '[MeasureBand' .. i .. ']'
    t[#t + 1] = 'Measure=Plugin'
    t[#t + 1] = 'Plugin=AudioAnalyzer'
    t[#t + 1] = 'Parent=Analyzer'
    t[#t + 1] = 'Type=Child'
    t[#t + 1] = 'Index=' .. i
    t[#t + 1] = 'Channel=Auto'
    t[#t + 1] = 'HandlerName=MainFinalOutput'
    t[#t + 1] = ''
  end
  return t
end

-- The background (BGType): None, a solid color or the picture, behind
-- everything. See the Back* variables in VariablesVisualizer.inc.
local function Background(t, h)
  t[#t + 1] = '[BackFill]'
  t[#t + 1] = 'Meter=Shape'
  t[#t + 1] = 'Shape=Rectangle 0, 0, #SpectrumW#, ' .. h .. ' | StrokeWidth 0 | Extend BackFill#BGType#'
  t[#t + 1] = 'BackFillNone=Fill Color 0,0,0,0'
  t[#t + 1] = 'BackFillColor=Fill Color #BGColor#'
  t[#t + 1] = 'BackFillImage=Fill Color 0,0,0,0'
  t[#t + 1] = 'UpdateDivider=-1'
  t[#t + 1] = ''
  t[#t + 1] = '[BackImage]'
  t[#t + 1] = 'Meter=Image'
  t[#t + 1] = 'ImageName=#BGImage#'
  t[#t + 1] = 'Hidden=[#BackHidden[#BGType]]'
  t[#t + 1] = 'ImageAlpha=#BGImageAlpha#'
  t[#t + 1] = 'W=#SpectrumW#'
  t[#t + 1] = 'H=' .. h
  t[#t + 1] = 'PreserveAspectRatio=2'
  t[#t + 1] = 'UpdateDivider=-1'
  t[#t + 1] = ''
end

local function Spectrum(bands)
  local t = { VERSION_LINE }
  Background(t, '(#BarHeight# * #ScaleVis#)')
  local rest = {
    '[SpectrumReflection]',
    '@includeSpectrumReflection=#@#Visualizer\\Styles\\SpectrumReflection.inc',
    '',
    '[VisualizerBGImage]',
    'Meter=Image',
    -- Fill (FillType): Picture shows the picture through the bars; Solid,
    -- Gradient and Classic hide it and fill the bars instead. See the Fill*
    -- variables in VariablesVisualizer.inc.
    'Container=[#FillContainer[#FillType]]',
    'Hidden=[#FillHidden[#FillType]]',
    'ImageName=#FillImage#',
    'W=#SpectrumW#',
    'H=#SpectrumH#',
    'X=0',
    'Y=0',
    'UpdateDivider=-1',
    '',
    '[Settings]',
    '@includeMeasures=#@#Visualizer\\Settings\\MeasureBands.inc',
    'Meter=Shape',
    'DynamicVariables=1',
    'Shape=Rectangle (#UnitStartX# * 0), ' .. BarY(0) .. ', #UnitWidth#, ' .. BarH(0) .. ', #UnitRounding# | Extend SpectrumModifiers',
    '',
    'Disabled=0',
    'LeftMouseUpAction=[!WriteKeyValue Variables Selection "Visualizer\\Settings\\Panels\\VisualizerSystem" "#@#Settings\\Selection.user.inc"][!ToggleConfig "#ROOTCONFIG#\\Settings" "Settings.ini"]',
    'SpectrumModifiers=Fill Color 0,0,0,1 | StrokeWidth #StrokeWidth# | Stroke Color 0,0,0,1',
    'SpectrumGradient=90 | #GradientBottom#,255 ; #SpectrumStart# | #GradientMiddle#,255 ; #SpectrumMid# | #GradientTop#,150 ; #SpectrumEnd#',
    '',
    '[Spectrum]',
    'Meter=Shape',
    'DynamicVariables=1',
    '',
  }
  for _, line in ipairs(rest) do t[#t + 1] = line end

  for i = 0, bands - 1 do
    local shapeName = (i == 0) and 'Shape=' or ('Shape' .. (i + 1) .. '=')
    t[#t + 1] = '; Spectrum Band ' .. (i + 1)
    t[#t + 1] = shapeName .. 'Rectangle (#UnitStartX# * ' .. i .. '), ' .. BarY(i) .. ', #UnitWidth#, ' .. BarH(i) .. ', #UnitRounding# | Extend SpectrumModifiers, SpectrumFill#FillType#'
    t[#t + 1] = ''
  end

  t[#t + 1] = 'SpectrumModifiers=Fill Color #BarColor# | StrokeWidth #StrokeWidth# | Stroke Color #StrokeColor#'
  t[#t + 1] = 'SpectrumGradient=90 | #GradientBottom#,255 ; #SpectrumStart# | #GradientMiddle#,255 ; #SpectrumMid# | #GradientTop#,150 ; #SpectrumEnd#'
  t[#t + 1] = 'SpectrumClassic=#ClassicGradient#'
  -- Bar fill for each Fill setting (picked with Extend ..., SpectrumFill#FillType#).
  -- Picture: the bars are the mask the picture shows through.
  t[#t + 1] = 'SpectrumFillSolid=Fill Color #BarColor#'
  t[#t + 1] = 'SpectrumFillGradient=Fill LinearGradient SpectrumGradient'
  t[#t + 1] = 'SpectrumFillPicture=Fill Color #BarColor#'
  t[#t + 1] = 'SpectrumFillClassic=Fill LinearGradient SpectrumClassic'

  -- Invisible spacers that hold the skin at a fixed size. The skin sizes
  -- itself to fit its meters (DynamicWindowSize), and the background images
  -- don't count because they sit in containers, so without these the skin
  -- grew and shrank with every bounce and jumped near the screen edge.
  t[#t + 1] = ''
  t[#t + 1] = '[SkinSizeBars]'
  t[#t + 1] = 'Meter=Image'
  t[#t + 1] = 'SolidColor=0,0,0,0'
  t[#t + 1] = 'W=#SpectrumW#'
  t[#t + 1] = 'H=(#BarHeight# * #ScaleVis#)'
  t[#t + 1] = 'UpdateDivider=-1'
  t[#t + 1] = ''
  t[#t + 1] = '[SkinSizeReflection]'
  t[#t + 1] = 'Meter=Image'
  t[#t + 1] = 'SolidColor=0,0,0,0'
  t[#t + 1] = 'W=#SpectrumW#'
  t[#t + 1] = 'H=#SpectrumH#'
  t[#t + 1] = 'Hidden=(1 - #Reflection#)'
  t[#t + 1] = 'UpdateDivider=-1'
  return t
end

local function SpectrumReflection(bands)
  local t = {
    '[ReflectionBGImage]',
    'Meter=Image',
    'Container=[#FillReflectionContainer[#FillType]]',
    'ImageName=#FillImage#',
    'W=#SpectrumW#',
    'H=#SpectrumH#',
    'X=0',
    'Y=0',
    'Hidden=(Max(1 - #Reflection#, [#FillHidden[#FillType]]))',
    'UpdateDivider=-1',
    '',
    '[Reflection]',
    'Meter=Shape',
    'Hidden=(1 - #Reflection#)',
    'DynamicVariables=1',
    '',
  }

  -- Mirror of the bars: the base drops by level x Jump, the bar grows down.
  -- Its height stops at the bottom of the reflection image (SpectrumH):
  -- nothing past that point was ever visible, but it made the skin taller.
  for i = 0, bands - 1 do
    local shapeName = (i == 0) and 'Shape=' or ('Shape' .. (i + 1) .. '=')
    t[#t + 1] = '; Spectrum Band ' .. (i + 1)
    t[#t + 1] = shapeName .. 'Rectangle (#UnitStartX# * ' .. i .. '), ((#UnitHeight# * #ScaleVis#) + ([MeasureBand' .. i .. '] * #Jump#)), #UnitWidth#, (Min([MeasureBand' .. i .. '] * #Gain#, #SpectrumH# - (#UnitHeight# * #ScaleVis#) - ([MeasureBand' .. i .. '] * #Jump#))), #UnitRounding# | Extend ReflectionModifiers | Fill LinearGradient ReflectionGradient#FillType#'
    t[#t + 1] = ''
  end

  t[#t + 1] = 'ReflectionModifiers=StrokeWidth #StrokeWidth# | Stroke Color #StrokeColor#,#Alpha#'
  -- Gradient style mirrors the bars: bottom color at the reflection point,
  -- fading through middle to top.
  t[#t + 1] = 'ReflectionGradientSolid=270 | #ReflectionColor#,#Alpha# ; #ReflectionStart# | #ReflectionColor#,0 ; #ReflectionEnd#'
  t[#t + 1] = 'ReflectionGradientPicture=270 | #ReflectionColor#,#Alpha# ; #ReflectionStart# | #ReflectionColor#,0 ; #ReflectionEnd#'
  t[#t + 1] = 'ReflectionGradientGradient=270 | #GradientBottom#,#Alpha# ; #ReflectionStart# | #GradientMiddle#,(#Alpha# / 2) ; #ReflectionMid# | #GradientTop#,0 ; #ReflectionEnd#'
  t[#t + 1] = 'ReflectionGradientClassic=270 | 0,90,255,#Alpha# ; #ReflectionStart# | 40,230,60,(#Alpha# / 2) ; #ReflectionMid# | 255,0,60,0 ; #ReflectionEnd#'
  return t
end

local STYLE_FILE = '#@#Visualizer\\Styles\\Spectrum.inc'
local OUTPUT_FILES = { '#@#Visualizer\\Settings\\MeasureBands.inc', '#@#Visualizer\\Styles\\Spectrum.inc', '#@#Visualizer\\Styles\\SpectrumReflection.inc' }

-- These files are made on your PC and git ignores them, so a pull never
-- trips over them. Returns true only if every file was written.
function GenerateAll(bands)
  bands = bands or ReadBands()
  local ok = true
  ok = WriteLines(FilePath('#@#Visualizer\\Settings\\MeasureBands.inc'), MeasureBands(bands)) and ok
  ok = WriteLines(FilePath('#@#Visualizer\\Styles\\Spectrum.inc'), Spectrum(bands)) and ok
  ok = WriteLines(FilePath('#@#Visualizer\\Styles\\SpectrumReflection.inc'), SpectrumReflection(bands)) and ok
  return ok
end

-- True when every file is there and the style file was made by this version.
local function AllFilesExist()
  for _, path in ipairs(OUTPUT_FILES) do
    local file = io.open(FilePath(path), 'r')
    if not file then return false end
    local first = file:read('*l')
    file:close()
    if path == STYLE_FILE and (first or ''):gsub('%s+$', '') ~= VERSION_LINE then return false end
  end
  return true
end

function Initialize()
  if SELF:GetOption('OnlyIfMissing', '0') == '1' then
    -- Used by Visualizer.ini on a fresh install, or after an update that
    -- changed the layout (LAYOUT_VERSION): make the files once, then
    -- refresh so the skin loads them. Refresh only if they now exist, so a
    -- failed write can never start a refresh loop.
    if not AllFilesExist() and GenerateAll(ReadBands()) and AllFilesExist() then
      SKIN:Bang('!Refresh')
    end
    return
  end
  GenerateAll(ReadBands())
end
