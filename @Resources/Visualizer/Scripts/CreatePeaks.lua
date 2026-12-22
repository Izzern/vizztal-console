-- CreatePeaks.lua
-- Writes the Peaks style for the chosen number of bands:
--   Settings\MeasurePeaks.inc     one child measure per point (bands + 1)
--   Styles\Peaks.inc              the line
--   Styles\PeaksReflection.inc    the mirrored line underneath
--
-- Runs on Rainmeter 4.x (Lua 5.1) and Rainmeter 5.0 (LuaJIT).
--
-- Each band measure gives a level from 0 to 1 (-50 to 0 dB, see
-- PeaksAnalyzer.inc). A point rises level x Gain pixels above the bottom of
-- the background, the same scale as a Spectrum bar, and stops at the top.
-- The reflection mirrors the line below, like Spectrum's.

local MAX_BANDS = 64

-- Written at the top of Styles\Peaks.inc. Raise it whenever the layout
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
    print('CreatePeaks.lua: cannot write ' .. path .. ': ' .. tostring(err))
    return false
  end
  file:write(table.concat(lines, '\n'), '\n')
  file:close()
  return true
end

-- Height of point i above the line's baseline, in pixels.
-- [MeasureBandN:] is the measure's number. The plain [MeasureBandN] is its
-- text, which AudioAnalyzer leaves empty, so the formula broke.
local function Rise(i)
  return 'Clamp([MeasureBand' .. i .. ':] * #Gain#, 0, #BarHeight# * #ScaleVis#)'
end

local function PointY(i)
  return '((#BarHeight# * #ScaleVis#) - ' .. Rise(i) .. ')'
end

local function ReflectionY(i)
  return '(#UnitHeight# + ' .. Rise(i) .. ')'
end

local function MeasurePeaks(bands)
  -- PeaksAnalyzer.inc reads the number of points from here, written as a
  -- plain number rather than a sum.
  local t = {
    '[Variables]',
    'PeaksPoints=' .. (bands + 1),
    '',
  }
  for i = 0, bands do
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

-- One line segment per band, from point i-1 to point i.
local function Segments(t, bands, yOf, modifiers)
  for i = 1, bands do
    local shapeName = (i == 1) and 'Shape=' or ('Shape' .. i .. '=')
    t[#t + 1] = '; Peaks ' .. i
    t[#t + 1] = shapeName .. 'Line (#UnitStartX# * ' .. (i - 1) .. '), ' .. yOf(i - 1) ..
      ', (#UnitStartX# * ' .. i .. '), ' .. yOf(i) .. ' | Extend ' .. modifiers
    t[#t + 1] = ''
  end
end

-- A closed outline under (or, for the reflection, over) the line, from the
-- baseline at the left, through every point, back to the baseline at the
-- right. The fill meters draw it; in Image mode it is the mask the
-- background picture shows through, like the Spectrum bars.
local function Area(t, name, bands, baseY, yOf)
  local parts = { name .. '=0, ' .. baseY }
  for i = 0, bands do
    parts[#parts + 1] = 'LineTo (#UnitStartX# * ' .. i .. '), ' .. yOf(i)
  end
  parts[#parts + 1] = 'LineTo (#UnitStartX# * ' .. bands .. '), ' .. baseY
  parts[#parts + 1] = 'ClosePath 1'
  t[#t + 1] = table.concat(parts, ' | ')
end

local function Peaks(bands)
  local t = {
    VERSION_LINE,
    '[Variables]',
    '@includeVariablesUser=#@#Visualizer\\Settings\\VariablesUser.inc',
    '@includeVariables=#@#Visualizer\\Settings\\VariablesVisualizer.inc',
    '',
    -- The child measures must come after their parent, [Analyzer], in the
    -- skin. Included under [Variables] they were placed with the skin's own
    -- [Variables] at the top, before [Analyzer], and AudioAnalyzer said
    -- "Parent doesn't exist". This section sits after it.
    '[PeaksMeasures]',
    '@includeMeasures=#@#Visualizer\\Settings\\MeasurePeaks.inc',
    '',
    -- The background (BGType): None, a solid color or the picture, behind
    -- everything. See the Back* variables in VariablesVisualizer.inc.
    '[BackFill]',
    'Meter=Shape',
    'Shape=Rectangle 0, 0, #SpectrumW#, (#BarHeight# * #ScaleVis#) | StrokeWidth 0 | Extend BackFill#BGType#',
    'BackFillNone=Fill Color 0,0,0,0',
    'BackFillColor=Fill Color #BGColor#',
    'BackFillImage=Fill Color 0,0,0,0',
    'UpdateDivider=-1',
    '',
    '[BackImage]',
    'Meter=Image',
    'ImageName=#BGImage#',
    'Hidden=[#BackHidden[#BGType]]',
    'ImageAlpha=#BGImageAlpha#',
    'W=#SpectrumW#',
    'H=(#BarHeight# * #ScaleVis#)',
    'PreserveAspectRatio=2',
    'UpdateDivider=-1',
    '',
    '[PeaksReflection]',
    '@includePeaksReflection=#@#Visualizer\\Styles\\PeaksReflection.inc',
    '',
    '[VisualizerBGImage]',
    'Meter=Image',
    -- With the Picture fill the picture is clipped to the area under the line.
    'Container=[#PeaksFillContainer[#FillType]]',
    'ImageName=#FillImage#',
    'W=#SpectrumW#',
    'H=#BarHeight#',
    'X=0',
    'Y=0',
    'PreserveAspectRatio=2',
    'Hidden=[#FillHidden[#FillType]]',
    'UpdateDivider=-1',
    '',
    -- The area under the line, colored by the Fill setting (FillType):
    -- Solid is the Main Color, Gradient the three gradient colors, Picture
    -- shows the picture, Classic is the rainbow.
    '[PeaksFill]',
    'Meter=Shape',
    'DynamicVariables=1',
    'Shape=Path PeaksArea | StrokeWidth 0 | Extend PeaksFill#FillType#',
    'PeaksFillSolid=Fill Color #BarColor#',
    'PeaksFillGradient=Fill LinearGradient PeaksGradient',
    'PeaksFillPicture=Fill Color 255,255,255,255',
    'PeaksFillClassic=Fill LinearGradient PeaksClassic',
    'PeaksClassic=#ClassicGradient#',
    'PeaksGradient=90 | #GradientBottom#,255 ; #SpectrumStart# | #GradientMiddle#,255 ; #SpectrumMid# | #GradientTop#,150 ; #SpectrumEnd#',
  }
  Area(t, 'PeaksArea', bands, '(#BarHeight# * #ScaleVis#)', PointY)
  t[#t + 1] = ''
  t[#t + 1] = '[Peaks]'
  t[#t + 1] = 'Meter=Shape'
  t[#t + 1] = 'DynamicVariables=1'
  t[#t + 1] = ''

  Segments(t, bands, PointY, 'PeaksModifiers')

  t[#t + 1] = 'PeaksModifiers=StrokeWidth 3 | Stroke Color #StrokeColor#'

  t[#t + 1] = ''
  -- The settings gear goes last so the fill doesn't cover it.
  t[#t + 1] = '[Settings]'
  t[#t + 1] = 'Meter=Image'
  t[#t + 1] = 'ImageName=#@#Visualizer\\Icons\\Gears'
  t[#t + 1] = 'GrayScale=1'
  t[#t + 1] = 'ImageTint=#StrokeColor#'
  t[#t + 1] = 'H=(20 * #ScaleVis#)'
  -- Bottom-left corner of the background, like the Spectrogram's gear
  t[#t + 1] = 'X=0'
  t[#t + 1] = 'Y=(#BarHeight# - (22 * #ScaleVis#))'
  t[#t + 1] = 'LeftMouseUpAction=[!WriteKeyValue Variables Selection "Visualizer\\Settings\\Panels\\VisualizerSystem" "#@#Settings\\Selection.user.inc"][!ToggleConfig "#ROOTCONFIG#\\Settings" "Settings.ini"]'
  t[#t + 1] = ''

  -- Invisible spacers that hold the skin at a fixed size, so it doesn't grow
  -- and shrink with the line. +2 covers the line's stroke.
  t[#t + 1] = ''
  t[#t + 1] = '[SkinSizeLine]'
  t[#t + 1] = 'Meter=Image'
  t[#t + 1] = 'SolidColor=0,0,0,0'
  t[#t + 1] = 'W=#SpectrumW#'
  t[#t + 1] = 'H=(#BarHeight# * #ScaleVis# + 2)'
  t[#t + 1] = 'UpdateDivider=-1'
  t[#t + 1] = ''
  t[#t + 1] = '[SkinSizeReflection]'
  t[#t + 1] = 'Meter=Image'
  t[#t + 1] = 'SolidColor=0,0,0,0'
  t[#t + 1] = 'W=#SpectrumW#'
  t[#t + 1] = 'H=(#SpectrumH# + 2)'
  t[#t + 1] = 'Hidden=(1 - #Reflection#)'
  t[#t + 1] = 'UpdateDivider=-1'
  return t
end

local function PeaksReflection(bands)
  local t = {
    '[ReflectionBGImage]',
    'Meter=Image',
    'Container=[#PeaksFillReflectionContainer[#FillType]]',
    'ImageName=#FillImage#',
    'W=#SpectrumW#',
    'H=#SpectrumH#',
    'X=0',
    'Y=0',
    'Hidden=(Max(1 - #Reflection#, [#FillHidden[#FillType]]))',
    'UpdateDivider=-1',
    '',
    -- The reflected fill fades out downwards, like the Spectrum reflection.
    '[PeaksReflectionFill]',
    'Meter=Shape',
    'Hidden=(1 - #Reflection#)',
    'DynamicVariables=1',
    'Shape=Path ReflectionArea | StrokeWidth 0 | Fill LinearGradient ReflectionGradient#FillType#',
    -- Gradient style mirrors the line's fill: bottom color at the reflection
    -- point, fading through middle to top.
    'ReflectionGradientSolid=270 | #ReflectionColor#,#Alpha# ; #ReflectionStart# | #ReflectionColor#,0 ; #ReflectionEnd#',
    'ReflectionGradientPicture=270 | #ReflectionColor#,#Alpha# ; #ReflectionStart# | #ReflectionColor#,0 ; #ReflectionEnd#',
    'ReflectionGradientGradient=270 | #GradientBottom#,#Alpha# ; #ReflectionStart# | #GradientMiddle#,(#Alpha# / 2) ; #ReflectionMid# | #GradientTop#,0 ; #ReflectionEnd#',
    'ReflectionGradientClassic=270 | 0,90,255,#Alpha# ; #ReflectionStart# | 40,230,60,(#Alpha# / 2) ; #ReflectionMid# | 255,0,60,0 ; #ReflectionEnd#',
  }
  Area(t, 'ReflectionArea', bands, '#UnitHeight#', ReflectionY)
  t[#t + 1] = ''
  t[#t + 1] = '[Reflection]'
  t[#t + 1] = 'Meter=Shape'
  t[#t + 1] = 'Hidden=(1 - #Reflection#)'
  t[#t + 1] = 'DynamicVariables=1'
  t[#t + 1] = ''

  Segments(t, bands, ReflectionY, 'ReflectionModifiers')

  t[#t + 1] = 'ReflectionModifiers=StrokeWidth 3 | Stroke Color #StrokeColor#,#Alpha#'
  t[#t + 1] = ''
  return t
end

local STYLE_FILE = '#@#Visualizer\\Styles\\Peaks.inc'
local OUTPUT_FILES = { '#@#Visualizer\\Settings\\MeasurePeaks.inc', '#@#Visualizer\\Styles\\Peaks.inc', '#@#Visualizer\\Styles\\PeaksReflection.inc' }

-- These files are made on your PC and git ignores them, so a pull never
-- trips over them. Returns true only if every file was written.
function GenerateAll(bands)
  bands = bands or ReadBands()
  local ok = true
  ok = WriteLines(FilePath('#@#Visualizer\\Settings\\MeasurePeaks.inc'), MeasurePeaks(bands)) and ok
  ok = WriteLines(FilePath('#@#Visualizer\\Styles\\Peaks.inc'), Peaks(bands)) and ok
  ok = WriteLines(FilePath('#@#Visualizer\\Styles\\PeaksReflection.inc'), PeaksReflection(bands)) and ok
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
