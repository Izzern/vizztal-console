#### HWiNFO Gadget index finder ####
# Reads the readings HWiNFO reports to the registry ("Report value in Gadget")
# and writes the index of each one the gauges use to VariablesHWiNFO.user.inc (your own copy, not in git).
# Readings that are not found are written as -1 and show 0 in the gauges.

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
$entries = $entries | Sort-Object Index

# GPU number from a sensor name such as "GPU [#1]: NVIDIA ..." (laptops use dGPU and iGPU); 0 if none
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

for ($n = 0; $n -le 3; $n++) {
    $gpu = $entries | Where-Object { $_.Sensor -match '^[di]?GPU' -and (Get-GpuNumber $_.Sensor) -eq $n }
    $vars["HWiGPU${n}Load"]  = Find-Index $gpu @('^GPU Core Load$', '^GPU Utilization$', '^GPU D3D Usage$')
    $vars["HWiGPU${n}Clock"] = Find-Index $gpu @('^GPU Clock$', '^GPU Core Clock$')
    $vars["HWiGPU${n}Power"] = Find-Index $gpu @('^GPU Power$', '^Total Board Power', '^GPU ASIC Power$', '^Total Graphics Power')
    $vars["HWiGPU${n}Fan"]   = Find-Index $gpu @('^GPU Fan') '%'
    $vars["HWiGPU${n}Temp"]  = Find-Index $gpu @('^GPU Temperature$', '^GPU Edge Temperature$')
    $vars["HWiGPU${n}VRAM"]  = Find-Index $gpu @('^GPU Memory Allocated$', '^GPU D3D Memory Dedicated$', '^GPU Memory Used$')
}

$lines = @(
    ';======================================',
    ';---- HWiNFO Gadget Index Numbers -----',
    ';======================================',
    ';Written by Scripts\HWiNFO.ps1 when you click Set Variables.',
    ';-1 means the reading was not found in HWiNFO''s Gadget list.',
    '',
    '[Variables]'
)
foreach ($k in $vars.Keys) { $lines += "$k=$($vars[$k])" }
$newContent = $lines -join "`r`n"
$oldContent = if (Test-Path $variableFilePath) { [string](Get-Content -Path $variableFilePath -Raw) } else { '' }
# Only write when something changed, so Rainmeter does not refresh skins for nothing.
if ($newContent.Trim() -ne $oldContent.Trim()) {
    $newContent | Out-File -FilePath $variableFilePath -Encoding UTF8 -Force
}
