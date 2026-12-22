#### Get Paths ####
$parentFolderPath = Split-Path -Parent $MyInvocation.MyCommand.Definition
$scriptFolderPath = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Definition)
$greatgrandparentFolderPath = Split-Path -Parent (Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Definition)))
$variableFilePath = Join-Path -Path $greatgrandparentFolderPath -ChildPath '@Resources\Gauges\Settings\VariablesHardware.user.inc'
$settingsFilePath = Join-Path -Path $parentFolderPath -ChildPath 'settings.ini'

#### Get System Info ####
#=== CPU Info (Single CIM Query) ===#
$cpu = Get-CimInstance -ClassName Win32_Processor | Select-Object -First 1
$cpuName = $cpu.Name.Trim()
$cpuSpeed = $cpu.MaxClockSpeed

#=== GPU & VRAM Info (Up to 4 GPUs) ===#
$gpus = @(Get-CimInstance -ClassName Win32_VideoController | Where-Object {
    $_.Name -match "Nvidia|AMD|Intel" -and
    $_.PNPDeviceID -like "PCI*" -and
    $_.ConfigManagerErrorCode -eq 0
})

$gpuList = @(foreach ($gpu in $gpus) {
    $vramGB = "0"
    $vramNum = 0
    $regKeys = Get-ChildItem "HKLM:\SYSTEM\CurrentControlSet\Control\Class\{4d36e968-e325-11ce-bfc1-08002be10318}" -ErrorAction SilentlyContinue |
        Where-Object { $_.PSChildName -match '^\d{4}$' }

    foreach ($key in $regKeys) {
        $props = Get-ItemProperty -Path $key.PSPath -ErrorAction SilentlyContinue
        if ($props.MatchingDeviceId -and $gpu.PNPDeviceID -like "*$($props.MatchingDeviceId)*") {
            $qwMem = $props."HardwareInformation.qwMemorySize"
            if ($qwMem) {
                $calc = $qwMem / 1GB
                $vramNum = if ($calc -lt 1) { [math]::Round($calc, 2) } else { [math]::Round($calc, 0) }
                $vramGB = if ($calc -lt 1) { $calc.ToString("N2") } else { [math]::Round($calc, 0).ToString() }
                break
            }
        }
    }

    [PSCustomObject]@{
        Name    = $gpu.Name
        VRAM    = $vramGB
        VRAMNum = $vramNum
    }
})

$GPUCount = if ($gpuList.Count -gt 4) { 4 } elseif ($gpuList.Count -ge 1) { $gpuList.Count } else { 1 }
$TotalVRAM = ($gpuList | Select-Object -First 4 | Measure-Object -Property VRAMNum -Sum).Sum

$GPU1Name = if ($gpuList.Count -ge 1) { ($gpuList | Select-Object -Index 0).Name } else { "N/A" }
$GPU2Name = if ($gpuList.Count -ge 2) { ($gpuList | Select-Object -Index 1).Name } else { "N/A" }
$GPU3Name = if ($gpuList.Count -ge 3) { ($gpuList | Select-Object -Index 2).Name } else { "N/A" }
$GPU4Name = if ($gpuList.Count -ge 4) { ($gpuList | Select-Object -Index 3).Name } else { "N/A" }

$VRAM1 = if ($gpuList.Count -ge 1) { ($gpuList | Select-Object -Index 0).VRAM } else { "N/A" }
$VRAM2 = if ($gpuList.Count -ge 2) { ($gpuList | Select-Object -Index 1).VRAM } else { "N/A" }
$VRAM3 = if ($gpuList.Count -ge 3) { ($gpuList | Select-Object -Index 2).VRAM } else { "N/A" }
$VRAM4 = if ($gpuList.Count -ge 4) { ($gpuList | Select-Object -Index 3).VRAM } else { "N/A" }

#=== Network Info (Up to 6 Physical & Virtual Adapters) ===#
$pseudoExclude = 'Loopback|Teredo|6TO4|isatap|Kernel Debug|WAN Miniport|QoS Packet Scheduler|WFP '

$allAdapters = @(Get-NetAdapter | Where-Object {
    $_.InterfaceDescription -notmatch $pseudoExclude
} | Sort-Object @{Expression = { $_.Status -eq 'Up' }; Descending = $true }, @{Expression = { $_.HardwareInterface }; Descending = $true }, Name)

$NetCount = if ($allAdapters.Count -gt 6) { 6 } elseif ($allAdapters.Count -ge 1) { $allAdapters.Count } else { 1 }

$netVarsOutput = @()
for ($i = 1; $i -le 6; $i++) {
    if ($i -le $allAdapters.Count) {
        $dev = $allAdapters.GetValue($i - 1)
        $nName = "$($dev.Name) ($($dev.InterfaceDescription))"
        $nIdx  = $dev.ifIndex
        $ipObj = (Get-NetIPAddress -AddressFamily IPv4 -InterfaceAlias $dev.Name -ErrorAction SilentlyContinue).IPAddress
        $nIP   = if ($ipObj) { ($ipObj -join ' | ') } else { "Disconnected" }
        $nConn = $dev.MediaConnectionState
        $dnsObj = (Get-DnsClientServerAddress -InterfaceAlias $dev.Name -ErrorAction SilentlyContinue).ServerAddresses
        $nDNS  = if ($dnsObj) { ($dnsObj -join ' | ') } else { "None" }
    } else {
        $nName = "N/A"
        $nIdx  = "Best"
        $nIP   = "N/A"
        $nConn = "Disconnected"
        $nDNS  = "None"
    }
    $netVarsOutput += "Net${i}Name=$nName"
    $netVarsOutput += "Net${i}Index=$nIdx"
    $netVarsOutput += "Net${i}IP=$nIP"
    $netVarsOutput += "Net${i}Conn=$nConn"
    $netVarsOutput += "Net${i}DNS=$nDNS"
}

# Keep legacy Wifi/Ethernet summary variables for Network Monitor tooltip
$primaryEth = $allAdapters | Where-Object { $_.HardwareInterface -eq $true -and $_.Name -notlike "*Wi-Fi*" -and $_.InterfaceDescription -notlike "*Wireless*" } | Select-Object -First 1
$primaryWifi = $allAdapters | Where-Object { $_.HardwareInterface -eq $true -and ($_.Name -like "*Wi-Fi*" -or $_.InterfaceDescription -like "*Wireless*") } | Select-Object -First 1

$ethernetName = if ($primaryEth) { $primaryEth.InterfaceDescription } else { "None" }
$ethernetIP   = if ($primaryEth) { ((Get-NetIPAddress -AddressFamily IPv4 -InterfaceAlias $primaryEth.Name -ErrorAction SilentlyContinue).IPAddress -join ' | ') } else { "Disconnected" }
if (-not $ethernetIP) { $ethernetIP = "Disconnected" }
$ethernetConn = if ($primaryEth) { $primaryEth.MediaConnectionState } else { "Disconnected" }
$ethernetDns  = if ($primaryEth) { ((Get-DnsClientServerAddress -InterfaceAlias $primaryEth.Name -ErrorAction SilentlyContinue).ServerAddresses -join ' | ') } else { "None" }

$wifiName = if ($primaryWifi) { $primaryWifi.InterfaceDescription } else { "None" }
$wifiIP   = if ($primaryWifi) { ((Get-NetIPAddress -AddressFamily IPv4 -InterfaceAlias $primaryWifi.Name -ErrorAction SilentlyContinue).IPAddress -join ' | ') } else { "Disconnected" }
if (-not $wifiIP) { $wifiIP = "Disconnected" }
$wifiConn = if ($primaryWifi) { $primaryWifi.MediaConnectionState } else { "Disconnected" }
$wifiDns  = if ($primaryWifi) { ((Get-DnsClientServerAddress -InterfaceAlias $primaryWifi.Name -ErrorAction SilentlyContinue).ServerAddresses -join ' | ') } else { "None" }

#=== RAM Info (Single CIM Query - Handles Matching & Mixed Kits) ===#
$ram = @(Get-CimInstance -ClassName Win32_PhysicalMemory)
$ramCap = ($ram | Measure-Object -Property Capacity -Sum).Sum
$totalRAM = $ramCap / 1GB

$uniqueMans = @($ram | ForEach-Object { if ($_.Manufacturer) { $_.Manufacturer.Trim() } } | Where-Object { $_ -and $_ -ne "Unknown" } | Select-Object -Unique)
$ramMan = if ($uniqueMans.Count -gt 0) { $uniqueMans -join ' / ' } else { "Unknown" }

$uniqueModels = @($ram | ForEach-Object { if ($_.PartNumber) { $_.PartNumber.Trim() } } | Where-Object { $_ -and $_ -ne "Unknown" } | Select-Object -Unique)
$ramModel = if ($uniqueModels.Count -gt 0) { $uniqueModels -join ' / ' } else { "Unknown" }

$uniqueSpeeds = @($ram | ForEach-Object { if ($_.ConfiguredClockSpeed) { $_.ConfiguredClockSpeed } elseif ($_.Speed) { $_.Speed } } | Where-Object { $_ -gt 0 } | Select-Object -Unique)
$ramSpeed = if ($uniqueSpeeds.Count -gt 0) { $uniqueSpeeds -join ' / ' } else { "0" }

#### Script Output ####
$scriptFolderName = Split-Path -Leaf $greatgrandparentFolderPath

# Your own copy of the hardware values. It is not in git, so it is created here if missing.
if (-not (Test-Path $variableFilePath)) { Set-Content -Path $variableFilePath -Value '[Variables]' -Encoding UTF8 }
if (Test-Path $variableFilePath) {
    $existingContent = Get-Content -Path $variableFilePath -Raw
    $originalContent = $existingContent

    $existingContent = $existingContent -replace '(?m)^\s*(CPUName|CPUSpeed|GPUName|GPU1Name|GPU2Name|GPU3Name|GPU4Name|GPUCount|TotalVRAM|NetCount|Net[1-6](Name|Index|IP|Conn|DNS)|WifiName|WifiIP|WifiConn|WifiIndex|EthernetName|EthernetIP|EthernetConn|EthernetIndex|RAMCap|RAMMan|RAMModel|RAMSpeed|TotalRAM|Path|DNSName|WifiDns|EthernetDns|VRAM|VRAM1|VRAM2|VRAM3|VRAM4)=.*\r?\n?', ''

    $existingContent = $existingContent.Trim()

    $variableContent = @"
$existingContent
CPUName=$cpuName
CPUSpeed=$cpuSpeed
EthernetName=$ethernetName
EthernetIP=$ethernetIP
EthernetConn=$ethernetConn
EthernetDns=$ethernetDns
GPUCount=$GPUCount
GPU1Name=$GPU1Name
GPU2Name=$GPU2Name
GPU3Name=$GPU3Name
GPU4Name=$GPU4Name
NetCount=$NetCount
$($netVarsOutput -join "`r`n")
RAMCap=$ramCap
RAMMan=$ramMan
RAMModel=$ramModel
RAMSpeed=$ramSpeed
TotalRAM=$totalRAM
TotalVRAM=$TotalVRAM
VRAM1=$VRAM1
VRAM2=$VRAM2
VRAM3=$VRAM3
VRAM4=$VRAM4
WifiName=$wifiName
WifiIP=$wifiIP
WifiConn=$wifiConn
WifiDns=$wifiDns
Path=$scriptFolderName
"@

    # Only write when something changed. Rewriting an unchanged file makes Rainmeter 5.0
    # refresh every skin that includes it, and the Welcome skin runs this script on refresh.
    if ($variableContent.Trim() -ne ([string]$originalContent).Trim()) {
        $variableContent | Out-File -FilePath $variableFilePath -Encoding UTF8 -Force
    }
}
#### HWiNFO readings (only matter when DataSource=HWiNFO) ####
& (Join-Path -Path $parentFolderPath -ChildPath 'HWiNFO.ps1')
