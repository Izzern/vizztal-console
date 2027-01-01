#### HWiNFO Gadget index finder ####
# Reads the readings HWiNFO reports to the registry ("Report value in Gadget")
# and writes the index of each one the gauges use to VariablesHWiNFO.user.inc (your own copy, not in git).
# Readings that are not found are written as -1 and show "--" in the gauges.
# When HWiNFO reports nothing at all (it is closed, say), the saved indexes are left alone.

# HWiNFOWatch.lua passes the number it worked out for the list it saw.
param([string]$List = '')

$scriptFolder = Split-Path -Parent $MyInvocation.MyCommand.Definition
$variableFilePath = Join-Path -Path (Split-Path -Parent $scriptFolder) -ChildPath 'Settings\VariablesHWiNFO.user.inc'

$hive = 'HKEY_CURRENT_USER'
$key = Get-ItemProperty -Path 'HKCU:\SOFTWARE\HWiNFO64\VSB' -ErrorAction SilentlyContinue
if (-not $key) {
    $key = Get-ItemProperty -Path 'HKLM:\SOFTWARE\HWiNFO64\VSB' -ErrorAction SilentlyContinue
    $hive = 'HKEY_LOCAL_MACHINE'
}

# One entry per reported value: index, sensor, label, formatted value
$entries = @()
if ($key) {
    foreach ($prop in $key.PSObject.Properties) {
        if ($prop.Name -match '^Label(\d+)$') {
            $i = [int]$Matches[1]
            $entries += [PSCustomObject]@{
                Index  = $i
                Sensor = [string]$key."Sensor$i"
                Label  = [string]$prop.Value
                Value  = [string]$key."Value$i"
            }
        }
    }
}
if ($entries.Count -eq 0) { return }
$entries = $entries | Sort-Object Index

# GPU number from a sensor name such as "GPU [#1]: NVIDIA ..." or "dGPU [#0]: ..." (dGPU and iGPU since HWiNFO 8.46); 0 if none
function Get-GpuNumber($sensor) {
    if ($sensor -match '\[#(\d+)\]') { return [int]$Matches[1] }
    return 0
}

# First entry whose label matches one of the patterns, in pattern order
function Find-Index($list, [string[]]$patterns, [string]$unit = '') {
    foreach ($p in $patterns) {
        foreach ($e in $list) {
            if ($e.Label -match $p -and ($unit -eq '' -or $e.Value -match $unit)) { return $e.Index }
        }
    }
    return -1
}

$cpu = $entries | Where-Object { $_.Sensor -notmatch '^[di]?GPU' }
$vars = [ordered]@{}
$vars['HWiRegHKey']  = $hive
$rtss = $entries | Where-Object { $_.Sensor -match 'RTSS|RivaTuner' }
$notRtss = $entries | Where-Object { $_.Sensor -notmatch 'RTSS|RivaTuner' }
$vars['HWiFPSRTSS']   = Find-Index $rtss @('^Framerate$', '^Framerate')
$vars['HWiFPSHWiNFO'] = Find-Index $notRtss @('^Framerate \(Displayed\)', '^Framerate \(Presented\)', '^Framerate')
$vars['HWiCPULoad']  = Find-Index $cpu @('^Total CPU Usage$', '^Total CPU Utility$')
$vars['HWiCPUClock'] = Find-Index $cpu @('^Core Clocks( \(avg\))?$', '^Average Effective Clock$', '^Core 0 Clock')
$vars['HWiCPUPower'] = Find-Index $cpu @('^CPU Package Power$', '^CPU PPT$')
$vars['HWiCPUTemp']  = Find-Index $cpu @('^CPU \(Tctl/Tdie\)$', '^CPU Package$', '^CPU Die \(average\)$', '^Core Max$', '^CPU$')

# HWiNFO's GPU number for each GPU in Settings. HWiNFO may count them in another order than
# Windows, so match on the name first, then hand out the ones left over in order.
$gpuEntries = @($entries | Where-Object { $_.Sensor -match '^[di]?GPU' })
$free = @($gpuEntries | ForEach-Object { Get-GpuNumber $_.Sensor } | Sort-Object -Unique)
$hardwareFile = Join-Path -Path (Split-Path -Parent $scriptFolder) -ChildPath 'Settings\VariablesHardware.user.inc'
$hardware = if (Test-Path $hardwareFile) { [string](Get-Content -Path $hardwareFile -Raw) } else { '' }
$gpuNumbers = @(-1, -1, -1, -1)
for ($n = 0; $n -le 3; $n++) {
    if ($hardware -notmatch "(?m)^GPU$($n + 1)Name=(.+?)\s*$" -or $Matches[1] -eq 'N/A') { continue }
    $name = $Matches[1]
    foreach ($number in $free) {
        # The name must end there, so "RTX 5060" does not match an "RTX 5060 Ti"
        $isThisOne = $gpuEntries | Where-Object {
            (Get-GpuNumber $_.Sensor) -eq $number -and $_.Sensor -match ([regex]::Escape($name) + '\s*(:|$)')
        }
        if ($isThisOne) {
            $gpuNumbers[$n] = $number
            $free = @($free | Where-Object { $_ -ne $number })
            break
        }
    }
}
for ($n = 0; $n -le 3; $n++) {
    if ($gpuNumbers[$n] -lt 0 -and $free.Count -gt 0) {
        $gpuNumbers[$n] = $free[0]
        $free = @($free | Select-Object -Skip 1)
    }
}

for ($n = 0; $n -le 3; $n++) {
    $gpu = $gpuEntries | Where-Object { (Get-GpuNumber $_.Sensor) -eq $gpuNumbers[$n] }
    $vars["HWiGPU${n}Load"]  = Find-Index $gpu @('^GPU Core Load$', '^GPU Utilization$', '^GPU D3D Usage$')
    $vars["HWiGPU${n}Clock"] = Find-Index $gpu @('^GPU Clock$', '^GPU Core Clock$')
    $vars["HWiGPU${n}Power"] = Find-Index $gpu @('^GPU Power$', '^Total Board Power', '^GPU ASIC Power$', '^Total Graphics Power')
    $vars["HWiGPU${n}Fan"]   = Find-Index $gpu @('^GPU Fan') '%'
    $vars["HWiGPU${n}Temp"]  = Find-Index $gpu @('^GPU Temperature$', '^GPU Edge Temperature$')
    $vars["HWiGPU${n}VRAM"]  = Find-Index $gpu @('^GPU Memory Allocated$', '^GPU D3D Memory Dedicated$', '^GPU Memory Used$')
}

# A number that stands for this list, so HWiNFOWatch.lua can tell when it changes.
# Keep this the same as ReadList in that file, including VERSION.
[long]$hash = 3
foreach ($e in $entries) {
    if ($e.Sensor -match 'RTSS|RivaTuner|\.exe\]|PresentMon') { continue }
    foreach ($char in "$($e.Index)|$($e.Sensor)|$($e.Label)`n".ToCharArray()) {
        if ([int]$char -lt 128) { $hash = ($hash * 31 + [int]$char) % 2147483647 }
    }
}
# HWiNFO was still rewriting its list. Save nothing: HWiNFOWatch.lua tries again.
if ($List -and $List -ne "$hash") { return }
# Last on purpose: a half-written file then counts as changed, and the gauge searches again.
$vars['HWiList'] = $hash

$lines = @(
    ';======================================',
    ';---- HWiNFO Gadget Index Numbers -----',
    ';======================================',
    ';Written by Scripts\HWiNFO.ps1 when you click Detect Hardware.',
    ';-1 means the reading was not found in HWiNFO''s Gadget list.',
    '',
    '[Variables]'
)
foreach ($k in $vars.Keys) { $lines += "$k=$($vars[$k])" }
$newContent = $lines -join "`r`n"
# After an update every gauge searches at the same moment, so the file can be busy: try for a few seconds.
# Only write when something changed, so Rainmeter does not refresh skins for nothing.
# "Saved" tells [HWiNFOAutoSearch] to refresh the gauges.
for ($try = 1; $try -le 20; $try++) {
    try {
        $oldContent = if (Test-Path $variableFilePath) { [string](Get-Content -Path $variableFilePath -Raw -ErrorAction Stop) } else { '' }
        if ($newContent.Trim() -eq $oldContent.Trim()) { 'Saved'; break }
        $newContent | Out-File -FilePath $variableFilePath -Encoding UTF8 -Force -ErrorAction Stop
    } catch { }
    Start-Sleep -Milliseconds 150
}
